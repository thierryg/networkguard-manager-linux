/// @file main.cpp
/// Entry point of the sensor. The service starts it: it opens the kernel interfaces,
/// abandons every right, then decodes the packets, which can be hostile.
#include "core/Firewall.h"
#include "sensor/Sensor.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QElapsedTimer>
#include <QFile>
#include <QJsonDocument>
#include <QSocketNotifier>
#include <QTimer>

#include <cerrno>
#include <csignal>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <grp.h>
#include <linux/audit.h>
#include <linux/filter.h>
#include <linux/seccomp.h>
#include <pwd.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <unistd.h>

using namespace netguard;

namespace {

void report(const QJsonObject& message)
{
    QByteArray line = QJsonDocument(message).toJson(QJsonDocument::Compact) + '\n';
    if (std::fwrite(line.constData(), 1, static_cast<std::size_t>(line.size()), stdout) !=
            static_cast<std::size_t>(line.size()) ||
        std::fflush(stdout) != 0) {
        ::_exit(EXIT_FAILURE); // The service is gone.
    }
}

/// Refuses the system calls that a decoder never needs, so an error in it cannot
/// start a program, open a connection or load something in the kernel.
bool restrictSystemCalls()
{
    std::vector<sock_filter> program;
#if defined(__x86_64__) || defined(__aarch64__)
    // The numbers below are only valid for this architecture.
#ifdef __x86_64__
    constexpr __u32 architecture = AUDIT_ARCH_X86_64;
#else
    constexpr __u32 architecture = AUDIT_ARCH_AARCH64;
#endif
    program.push_back(BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(seccomp_data, arch)));
    program.push_back(BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, architecture, 1, 0));
    program.push_back(BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_KILL_PROCESS));
#endif
    program.push_back(BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(seccomp_data, nr)));
    for (const int number : {__NR_execve,
                             __NR_execveat,
                             __NR_ptrace,
                             __NR_socket,
                             __NR_connect,
                             __NR_bind,
                             __NR_listen,
                             __NR_mount,
                             __NR_umount2,
                             __NR_init_module,
                             __NR_finit_module,
                             __NR_kexec_load,
                             __NR_setns,
                             __NR_unshare,
                             __NR_process_vm_writev,
                             __NR_process_vm_readv,
                             __NR_unlinkat,
                             __NR_mkdirat,
                             __NR_fchmodat,
                             __NR_fchownat}) {
        program.push_back(BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, static_cast<__u32>(number), 0, 1));
        program.push_back(BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | EPERM));
    }
    program.push_back(BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW));
    const sock_fprog filter{static_cast<unsigned short>(program.size()), program.data()};
    return ::prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &filter) == 0;
}

/// Abandons the rights. Returns false when something could not be removed.
bool abandonRights(const QString& user)
{
    if (::geteuid() == 0) {
        const auto* account = ::getpwnam(user.toLocal8Bit().constData());
        account = account ? account : ::getpwnam("nobody");
        if (!account || ::setgroups(0, nullptr) != 0 ||
            ::setresgid(account->pw_gid, account->pw_gid, account->pw_gid) != 0 ||
            ::setresuid(account->pw_uid, account->pw_uid, account->pw_uid) != 0) {
            return false;
        }
    }
    const rlimit nothing{0, 0};
    return ::setrlimit(RLIMIT_FSIZE, &nothing) == 0 && ::setrlimit(RLIMIT_CORE, &nothing) == 0 &&
           ::prctl(PR_SET_DUMPABLE, 0) == 0 && ::prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) == 0 &&
           restrictSystemCalls();
}

} // namespace

int main(int argc, char* argv[])
{
    ::prctl(PR_SET_PDEATHSIG, SIGTERM); // Never survives the service.
    QCoreApplication application(argc, argv);
    QCommandLineParser parser;
    parser.addHelpOption();
    const QCommandLineOption catalogFile(
        QStringLiteral("catalog"), QStringLiteral("Catalog of attacks."), QStringLiteral("path"));
    const QCommandLineOption user(QStringLiteral("user"),
                                  QStringLiteral("Account that decodes the packets."),
                                  QStringLiteral("name"), QStringLiteral("networkguard"));
    parser.addOptions({catalogFile, user});
    parser.process(application);

    QFile file(parser.value(catalogFile));
    auto catalog =
        SignatureCatalog::parse(file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray());
    if (!catalog) {
        report(
            {{"type", "problem"}, {"source", "catalog"}, {"message", catalog.error().fullText()}});
        return EXIT_FAILURE;
    }

    std::vector<std::unique_ptr<ISource>> sources;
    const auto add = [&sources](const char* name, Result<std::unique_ptr<ISource>> source) {
        if (source) {
            sources.push_back(std::move(*source));
        } else {
            report({{"type", "problem"}, {"source", name}, {"message", source.error().fullText()}});
        }
    };
    add("capture", openCapture());
    add("nflog", openNflog(kLogGroup));
    add("conntrack", openConntrack());
    add("kernel-log", openKernelLog());
    const QString events = QLatin1String(EbpfBackend::kPinDirectory) + QStringLiteral("/events");
    if (QFile::exists(events)) {
        add("ebpf", openRingBuffer(events));
    }
    (void)serviceName(1,
                      Protocol::Tcp); // Loads the modules of the resolver before the restrictions.
    if (!abandonRights(parser.value(user))) {
        report({{"type", "problem"},
                {"source", "sandbox"},
                {"message", QStringLiteral("The rights could not be abandoned: %1")
                                .arg(QString::fromLocal8Bit(std::strerror(errno)))}});
        return EXIT_FAILURE;
    }

    QElapsedTimer clock;
    clock.start();
    Sensor sensor(std::move(*catalog), {}, report);
    std::vector<std::unique_ptr<QSocketNotifier>> notifiers;
    QStringList names;
    for (const auto& source : sources) {
        names.append(source->name());
        auto notifier =
            std::make_unique<QSocketNotifier>(source->descriptor(), QSocketNotifier::Read);
        QObject::connect(notifier.get(), &QSocketNotifier::activated, &application,
                         [&sensor, &clock, item = source.get()] {
                             sensor.setTime(clock.elapsed());
                             item->read(sensor);
                         });
        notifiers.push_back(std::move(notifier));
    }
    report({{"type", "ready"}, {"sources", QJsonArray::fromStringList(names)}});

    QByteArray input;
    QSocketNotifier settings(STDIN_FILENO, QSocketNotifier::Read);
    QObject::connect(&settings, &QSocketNotifier::activated, &application, [&] {
        std::array<char, 65536> buffer{};
        const auto size = ::read(STDIN_FILENO, buffer.data(), buffer.size());
        if (size <= 0) {
            QCoreApplication::quit();
            return;
        }
        input.append(buffer.data(), static_cast<qsizetype>(size));
        while (const auto end = input.indexOf('\n') + 1) {
            sensor.configure(
                fromJson<SensorSettings>(QJsonDocument::fromJson(input.left(end)).object()));
            input.remove(0, end);
        }
    });
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, &application, [&] {
        quint64 lost = 0;
        for (const auto& source : sources) {
            lost += source->lost();
        }
        sensor.tick(clock.elapsed(), lost);
    });
    timer.start(250);
    return QCoreApplication::exec();
}
