#include "core/SshNotice.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSaveFile>

namespace netguard {
namespace {

constexpr auto kBanner = "/etc/networkguard-manager/issue.net";
constexpr auto kConfiguration = "/etc/ssh/sshd_config";
constexpr auto kDropIn = "/etc/ssh/sshd_config.d/10-networkguard-manager.conf";
constexpr auto kMotd = "/etc/motd";
constexpr auto kMotdDropIn = "/etc/motd.d/networkguard-manager";
constexpr auto kBegin = "# BEGIN NetworkGuard Manager";
constexpr auto kEnd = "# END NetworkGuard Manager";
constexpr auto kOption =
    "# Installed by NetworkGuard Manager\nBanner /etc/networkguard-manager/issue.net\n";

} // namespace

QString SshNotice::text(const QString& path) const
{
    QFile file(m_root + path);
    return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()) : QString();
}

Status SshNotice::write(const QString& path, const QString& content) const
{
    const QString target = m_root + path;
    const auto permissions = QFile::exists(target)
                                 ? QFile::permissions(target)
                                 : QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                       QFileDevice::ReadGroup | QFileDevice::ReadOther;
    const QByteArray data = content.toUtf8();
    QSaveFile file(target);
    // The service has a private umask, so a new directory is opened explicitly.
    const QString directory = QFileInfo(target).absolutePath();
    const bool created = !QFileInfo::exists(directory);
    if (!QDir().mkpath(directory) ||
        (created &&
         !QFile::setPermissions(directory, QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                               QFileDevice::ExeOwner | QFileDevice::ReadGroup |
                                               QFileDevice::ExeGroup | QFileDevice::ReadOther |
                                               QFileDevice::ExeOther)) ||
        !file.open(QIODevice::WriteOnly) || file.write(data) != data.size() ||
        !file.setPermissions(permissions) || !file.commit()) {
        return fail(ErrorCode::Io, QStringLiteral("Cannot write %1.").arg(path),
                    file.errorString());
    }
    return {};
}

Status SshNotice::setBlock(const QString& path, const QString& content, bool atTop) const
{
    QString current = text(path);
    static const QRegularExpression block(
        QStringLiteral("%1\\n.*?%2\\n").arg(QLatin1String(kBegin), QLatin1String(kEnd)),
        QRegularExpression::DotMatchesEverythingOption);
    const QString cleaned = QString(current).remove(block);
    QString result = cleaned;
    if (!content.isEmpty()) {
        const QString added =
            QStringLiteral("%1\n%2%3\n")
                .arg(QLatin1String(kBegin),
                     content.endsWith(QLatin1Char('\n')) ? content : content + QLatin1Char('\n'),
                     QLatin1String(kEnd));
        result = atTop ? added + cleaned
                       : cleaned +
                             (cleaned.isEmpty() || cleaned.endsWith(QLatin1Char('\n'))
                                  ? QString()
                                  : QStringLiteral("\n")) +
                             added;
    }
    if (result == current) {
        return {};
    }
    // A file that contained nothing else was created here.
    if (result.isEmpty() && path == QLatin1String(kMotd)) {
        return QFile::remove(m_root + path)
                   ? Status{}
                   : fail(ErrorCode::Io, QStringLiteral("Cannot delete %1.").arg(path));
    }
    return write(path, result);
}

bool SshNotice::readsMotdDirectory() const
{
    // pam_motd reads the directory only when its options do not name another file.
    QStringList files{QStringLiteral("sshd")};
    for (qsizetype i = 0; i < files.size() && i < 16; ++i) {
        for (const auto& raw :
             text(QStringLiteral("/etc/pam.d/") + files.at(i)).split(QLatin1Char('\n'))) {
            const QString line = raw.section(QLatin1Char('#'), 0, 0).simplified();
            if (line.contains(QLatin1String("pam_motd.so")) &&
                !line.contains(QLatin1String("motd="))) {
                return true;
            }
            const auto words = line.split(QLatin1Char(' '));
            if ((words.size() == 2 && words.first() == QLatin1String("@include")) ||
                (words.size() == 3 && (words.at(1) == QLatin1String("include") ||
                                       words.at(1) == QLatin1String("substack")))) {
                if (!files.contains(words.last())) {
                    files.append(words.last());
                }
            }
        }
    }
    return false;
}

Status SshNotice::reload() const
{
    const bool systemd = QFileInfo::exists(m_root + QStringLiteral("/run/systemd/system"));
    for (const char* unit : {"ssh", "sshd"}) {
        const auto output =
            systemd ? m_runner->run({.program = QStringLiteral("systemctl"),
                                     .arguments = {QStringLiteral("reload"), QLatin1String(unit)}})
                    : m_runner->run({.program = QStringLiteral("rc-service"),
                                     .arguments = {QStringLiteral("--ifstarted"),
                                                   QLatin1String(unit), QStringLiteral("reload")}});
        if (output && output->succeeded()) {
            break;
        }
    }
    return {}; // A stopped server reads its configuration when it starts.
}

bool SshNotice::isApplied() const
{
    return QFile::exists(m_root + QLatin1String(kBanner));
}

Status SshNotice::apply(const QString& before, const QString& after) const
{
    const QString sshd = m_runner->findExecutable(QStringLiteral("sshd"));
    if (sshd.isEmpty() || !QFile::exists(m_root + QLatin1String(kConfiguration))) {
        return fail(ErrorCode::Unavailable,
                    QStringLiteral("The OpenSSH server is not installed on this computer."));
    }
    static const QRegularExpression include(
        QStringLiteral("^\\s*Include\\s+\"?/etc/ssh/sshd_config\\.d/"),
        QRegularExpression::MultilineOption | QRegularExpression::CaseInsensitiveOption);
    const bool directory = include.match(text(QLatin1String(kConfiguration))).hasMatch();
    const QString previousDropIn = text(QLatin1String(kDropIn));
    const QString previousConfiguration = text(QLatin1String(kConfiguration));
    if (const auto status = write(QLatin1String(kBanner), before.trimmed() + QLatin1Char('\n'));
        !status) {
        return status;
    }
    // At the top: sshd keeps the first value, and an option after "Match" is conditional.
    if (const auto status =
            directory ? write(QLatin1String(kDropIn), QLatin1String(kOption))
                      : setBlock(QLatin1String(kConfiguration), QLatin1String(kOption), true);
        !status) {
        return status;
    }
    const auto verified = runSshd(*m_runner, sshd, {QStringLiteral("-t")}, m_root);
    // The host keys are often created by the first start of the server. They are read after
    // the configuration, which is therefore correct.
    const bool accepted =
        verified && (verified->succeeded() ||
                     verified->errorText().contains(QLatin1String("no hostkeys available")));
    if (!accepted) {
        // An invalid configuration would prevent every future login.
        if (previousDropIn.isEmpty()) {
            QFile::remove(m_root + QLatin1String(kDropIn));
        }
        (void)write(QLatin1String(kConfiguration), previousConfiguration);
        QFile::remove(m_root + QLatin1String(kBanner));
        return fail(ErrorCode::Process,
                    QStringLiteral("sshd refused its new configuration, which was removed."),
                    verified ? verified->errorText() : verified.error().fullText());
    }
    const QString message = after.trimmed() + QLatin1Char('\n');
    if (const auto status = readsMotdDirectory() ? write(QLatin1String(kMotdDropIn), message)
                                                 : setBlock(QLatin1String(kMotd), message, false);
        !status) {
        return status;
    }
    return reload();
}

Status SshNotice::remove() const
{
    if (!isApplied()) {
        return {};
    }
    QFile::remove(m_root + QLatin1String(kDropIn));
    if (const auto status = setBlock(QLatin1String(kConfiguration), {}, true); !status) {
        return status;
    }
    QFile::remove(m_root + QLatin1String(kMotdDropIn));
    if (const auto status = setBlock(QLatin1String(kMotd), {}, false); !status) {
        return status;
    }
    // Last: without this file, sshd still accepts the connections.
    QFile::remove(m_root + QLatin1String(kBanner));
    QDir().rmdir(QFileInfo(m_root + QLatin1String(kBanner)).absolutePath());
    return reload();
}

Result<ProcessOutput> runSshd(const IProcessRunner& runner, const QString& program,
                              const QStringList& arguments, const QString& root)
{
    const ProcessRequest request{.program = program, .arguments = arguments};
    auto output = runner.run(request);
    const QString directory = QStringLiteral("/run/sshd");
    if (output && !output->succeeded() &&
        output->errorText().contains(QStringLiteral("Missing privilege separation directory: ") +
                                     directory) &&
        QDir().mkpath(root + directory)) {
        QFile::setPermissions(root + directory, QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                                    QFileDevice::ExeOwner | QFileDevice::ReadGroup |
                                                    QFileDevice::ExeGroup | QFileDevice::ReadOther |
                                                    QFileDevice::ExeOther);
        output = runner.run(request);
    }
    return output;
}

} // namespace netguard
