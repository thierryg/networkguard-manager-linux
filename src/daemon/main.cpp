/// @file main.cpp
/// Entry point of the service.
#include "core/ManagerService.h"
#include "daemon/BusService.h"
#include "daemon/PolkitAuthorizer.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QDir>
#include <QSocketNotifier>
#include <QTextStream>
#include <QThreadPool>

#include <csignal>

#include <cerrno>
#include <cstring>
#include <pwd.h>
#include <sys/signalfd.h>
#include <sys/stat.h>
#include <unistd.h>

using namespace netguard;

namespace {

/// Stops the event loop when a service manager or a terminal asks for it.
class SignalHandler
{
public:
    SignalHandler()
    {
        sigset_t mask;
        ::sigemptyset(&mask);
        for (const int signal : {SIGTERM, SIGINT, SIGHUP}) {
            ::sigaddset(&mask, signal);
        }
        // Threads inherit the mask, so this happens before their creation.
        ::pthread_sigmask(SIG_BLOCK, &mask, nullptr);
        m_descriptor = ::signalfd(-1, &mask, SFD_CLOEXEC | SFD_NONBLOCK);
    }
    ~SignalHandler() { ::close(m_descriptor); }
    SignalHandler(const SignalHandler&) = delete;
    SignalHandler& operator=(const SignalHandler&) = delete;

    void connectTo(QCoreApplication& application)
    {
        m_notifier = std::make_unique<QSocketNotifier>(m_descriptor, QSocketNotifier::Read);
        QObject::connect(m_notifier.get(), &QSocketNotifier::activated, &application,
                         &QCoreApplication::quit);
    }

private:
    int m_descriptor;
    std::unique_ptr<QSocketNotifier> m_notifier;
};

int reportError(const Error& error)
{
    QTextStream(stderr) << "networkguard-managerd: " << error.fullText() << Qt::endl;
    return EXIT_FAILURE;
}

struct Paths
{
    QString state{QStringLiteral("/var/lib/networkguard-manager")};
    QString data{QStringLiteral(NETGUARD_DATA_PATH)};
    QString sensor{QStringLiteral(NETGUARD_SENSOR_PATH)};
    QString client{QStringLiteral(NETGUARD_CLIENT_PATH)};
    QString log{QStringLiteral("/var/log/networkguard-manager")};
};

/// Creates a directory with exact rights, whatever the umask.
void prepareDirectory(const QString& path, mode_t mode, const char* owner = nullptr)
{
    const auto encoded = QFile::encodeName(path);
    const auto* account = owner ? ::getpwnam(owner) : nullptr;
    if (!QDir().mkpath(path) || ::chmod(encoded.constData(), mode) != 0 ||
        (account && ::chown(encoded.constData(), account->pw_uid, account->pw_gid) != 0)) {
        qWarning("The directory %s could not be prepared: %s", encoded.constData(),
                 std::strerror(errno));
    }
}

/// Creates the adapters of the real system.
Result<ServiceParts> makeParts(const Paths& paths, bool privateBus)
{
    if (!QDir().mkpath(paths.state)) {
        return fail(ErrorCode::Io, QStringLiteral("Cannot create %1.").arg(paths.state));
    }
    auto store = Store::open(paths.state + QStringLiteral("/manager.db"));
    if (!store) {
        return std::unexpected(store.error());
    }
    ServiceParts parts;
    parts.store = std::move(*store);
    parts.runner = std::make_shared<SystemProcessRunner>();
    parts.firewalls = std::make_unique<FirewallCatalog>(
        FirewallCatalog::create(parts.runner, paths.state,
                                paths.data + QStringLiteral("/networkguard.bpf.o")),
        SystemInfo::detect(), parts.runner);
    parts.sensor = std::make_unique<ProcessSensorLink>(
        paths.sensor, paths.data + QStringLiteral("/attacks.json"));
    parts.processes = std::make_unique<ProcTable>();
    parts.probe = std::make_shared<NamespaceProbe>(parts.runner, paths.client);
    parts.accessLog =
        AccessLog((privateBus ? paths.state : paths.log) + QStringLiteral("/access.log"));
    parts.stateDirectory = paths.state;
    parts.updater.program = paths.data + QStringLiteral("/update-vulnerabilities.py");
    parts.updater.catalog = paths.data + QStringLiteral("/attacks.json");
    parts.updater.workDirectory =
        privateBus ? paths.state : QStringLiteral("/var/lib/networkguard-manager-feeds");
    if (::geteuid() == 0) {
        prepareDirectory(paths.log, 0750);
        prepareDirectory(parts.updater.workDirectory, 0755, "networkguard");
    }
    return parts;
}

/// Used by the uninstallation: the firewall, the corrections and the SSH notice return
/// to their initial state. Every step is tried, even when an earlier one failed.
int releaseSystem(const Paths& paths)
{
    int code = EXIT_SUCCESS;
    const auto verify = [&code](const Status& status) {
        if (!status) {
            code = reportError(status.error());
        }
    };
    const auto runner = std::make_shared<SystemProcessRunner>();
    for (const auto& backend : FirewallCatalog::create(runner, paths.state, {})) {
        verify(backend->clear());
    }
    if (NftablesBackend nftables(runner); nftables.isAvailable()) {
        verify(nftables.enableTracking(false));
    }
    NamespaceProbe(runner, {}).cleanUp();
    const HardeningActions hardening(runner, paths.state);
    for (const auto& id : HardeningActions::ids()) {
        if (hardening.isApplied(id)) {
            verify(hardening.revert(id));
        }
    }
    verify(SshNotice(runner).remove());
    return code;
}

} // namespace

int main(int argc, char* argv[])
{
    // Every file created by the service is private unless stated otherwise.
    ::umask(0077);
    // Only system directories. The bus can start the service without /usr/sbin, where nft is.
    qputenv("PATH", "/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin");
    SignalHandler signalHandler;
    QCoreApplication application(argc, argv);
    QCoreApplication::setApplicationName(QStringLiteral("networkguard-managerd"));
    QCoreApplication::setApplicationVersion(QStringLiteral(NETGUARD_VERSION));

    Paths paths;
    QCommandLineParser parser;
    parser.setApplicationDescription(
        QStringLiteral("Filters and observes the network traffic of the computer."));
    parser.addHelpOption();
    parser.addVersionOption();
    const QCommandLineOption session(
        QStringLiteral("session-bus"),
        QStringLiteral("Use the session bus and accept only the current user (for tests)."));
    const QCommandLineOption state(QStringLiteral("state"), QStringLiteral("Data directory."),
                                   QStringLiteral("path"), paths.state);
    const QCommandLineOption data(QStringLiteral("data"),
                                  QStringLiteral("Catalog, eBPF program and update script."),
                                  QStringLiteral("path"), paths.data);
    const QCommandLineOption sensor(QStringLiteral("sensor"),
                                    QStringLiteral("Program that decodes the packets."),
                                    QStringLiteral("path"), paths.sensor);
    const QCommandLineOption client(
        QStringLiteral("client"),
        QStringLiteral("Command line client, for the measure of the ports."),
        QStringLiteral("path"), paths.client);
    const QCommandLineOption release(
        QStringLiteral("release"),
        QStringLiteral("Undo every change made to the system, then exit."));
    parser.addOptions({session, state, data, sensor, client, release});
    parser.process(application);
    paths.state = parser.value(state);
    paths.data = parser.value(data);
    paths.sensor = parser.value(sensor);
    paths.client = parser.value(client);
    if (parser.isSet(release)) {
        return releaseSystem(paths);
    }
    const bool privateBus = parser.isSet(session);
    if (::geteuid() != 0 && !privateBus) {
        return reportError({ErrorCode::Denied, QStringLiteral("The service must run as root.")});
    }

    auto connection = privateBus ? QDBusConnection::sessionBus() : QDBusConnection::systemBus();
    std::unique_ptr<IAuthorizer> authorizer;
    if (privateBus) {
        authorizer = std::make_unique<SameUserAuthorizer>();
    } else {
        authorizer = std::make_unique<PolkitAuthorizer>(connection);
    }
    auto parts = makeParts(paths, privateBus);
    if (!parts) {
        return reportError(parts.error());
    }
    ManagerService service(std::move(*parts));
    BusService busService(service, *authorizer);

    // The name is taken first: it guarantees that a single instance controls the
    // firewall. Requests wait until the event loop starts.
    if (const auto status = busService.publish(connection); !status) {
        return reportError(status.error());
    }
    if (const auto status = service.start(); !status) {
        return reportError(status.error());
    }
    signalHandler.connectTo(application);
    const int code = QCoreApplication::exec();
    QThreadPool::globalInstance()->waitForDone();
    service.stop();
    return code;
}
