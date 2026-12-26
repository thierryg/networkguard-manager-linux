#include "core/Updater.h"

#include <QJsonDocument>
#include <QProcess>

#include <grp.h>
#include <pwd.h>
#include <sys/prctl.h>
#include <unistd.h>

namespace netguard {

using namespace std::chrono_literals;

Updater::Updater(Store& store, UpdaterPaths paths, QObject* parent)
    : QObject(parent), m_store(store), m_paths(std::move(paths))
{
    m_timer.setInterval(10min);
    connect(&m_timer, &QTimer::timeout, this, &Updater::updateDue);
}

void Updater::start()
{
    m_timer.start();
    // The network is often not ready when the computer has just started.
    QTimer::singleShot(1min, this, &Updater::updateDue);
}

bool Updater::isDue(const UpdateStatus& status, std::chrono::hours interval, const QDateTime& now)
{
    if (status.running || (status.lastAttempt.isValid() && status.lastAttempt.secsTo(now) < 3600 &&
                           status.lastAttempt <= now)) {
        return false;
    }
    return !status.lastSuccess.isValid() || status.lastSuccess > now ||
           status.lastSuccess.secsTo(now) >= std::chrono::seconds(interval).count();
}

UpdateStatus Updater::status() const
{
    auto status = fromJson<UpdateStatus>(
        QJsonDocument::fromJson(m_store.value(QStringLiteral("update")).toUtf8()).object());
    status.running = m_running;
    return status;
}

void Updater::save(const UpdateStatus& status)
{
    (void)m_store.setValue(
        QStringLiteral("update"),
        QString::fromUtf8(QJsonDocument(toJson(status)).toJson(QJsonDocument::Compact)));
}

void Updater::updateDue()
{
    const int hours = m_store.policy().cveUpdateHours;
    if (hours > 0 && isDue(status(), std::chrono::hours(hours), QDateTime::currentDateTime())) {
        (void)update();
    }
}

Status Updater::update()
{
    if (m_running) {
        return fail(ErrorCode::Conflict, QStringLiteral("The update is already running."));
    }
    auto* process = new QProcess(this);
    process->setProcessChannelMode(QProcess::MergedChannels);
    if (::geteuid() == 0) {
        const auto* account = ::getpwnam(m_paths.user.toLocal8Bit().constData());
        if (!account) {
            process->deleteLater();
            return fail(ErrorCode::NotFound,
                        QStringLiteral("The account %1 does not exist.").arg(m_paths.user));
        }
        const uid_t uid = account->pw_uid;
        const gid_t gid = account->pw_gid;
        process->setChildProcessModifier([uid, gid] {
            // Only functions that are safe between fork() and exec().
            if (::setgroups(0, nullptr) != 0 || ::setresgid(gid, gid, gid) != 0 ||
                ::setresuid(uid, uid, uid) != 0 || ::prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) != 0) {
                ::_exit(126);
            }
        });
    }
    auto environment = QProcessEnvironment::systemEnvironment();
    environment.insert(QStringLiteral("HOME"), m_paths.workDirectory);
    environment.insert(QStringLiteral("LC_ALL"), QStringLiteral("C.UTF-8"));
    process->setProcessEnvironment(environment);

    // -I: the directories of the user are not searched for modules.
    QStringList arguments{QStringLiteral("-I"),        m_paths.program,
                          QStringLiteral("--catalog"), m_paths.catalog,
                          QStringLiteral("--output"),  resultFile()};
    if (!m_store.policy().onlineVulnerabilities) {
        arguments.append(QStringLiteral("--no-packages"));
    }
    for (const auto& path : m_exposed) {
        arguments << QStringLiteral("--exposed") << path;
    }
    auto state = status();
    state.lastAttempt = QDateTime::currentDateTime();
    save(state);
    m_running = true;
    connect(process, &QProcess::finished, this,
            [this, process](int code, QProcess::ExitStatus exitStatus) {
                process->deleteLater();
                complete(code == 0 && exitStatus == QProcess::NormalExit,
                         QString::fromUtf8(process->readAll()).trimmed().right(2000));
            });
    connect(process, &QProcess::errorOccurred, this, [this, process](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            process->deleteLater();
            complete(false, process->errorString());
        }
    });
    QTimer::singleShot(15min, process, [process] { process->kill(); });
    process->start(QStringLiteral("python3"), arguments);
    emit statusChanged();
    return {};
}

void Updater::complete(bool success, const QString& details)
{
    if (!m_running) {
        return;
    }
    m_running = false;
    auto state = status();
    state.problem = success ? QString() : details.right(500);
    if (success) {
        state.lastSuccess = QDateTime::currentDateTime();
    }
    save(state);
    emit finished(success, details);
    emit statusChanged();
}

} // namespace netguard
