/// @file Updater.h
/// Regular update of the network vulnerabilities.
#pragma once

#include "core/ProcessRunner.h"
#include "core/Store.h"

#include <QObject>
#include <QTimer>

namespace netguard {

/// State of the update.
struct UpdateStatus
{
    bool running{false};
    QDateTime lastSuccess{};
    QDateTime lastAttempt{};
    QString problem{};

    static void describe(auto&& v, auto& s)
    {
        v("running", s.running);
        v("lastSuccess", s.lastSuccess);
        v("lastAttempt", s.lastAttempt);
        v("problem", s.problem);
    }
};

struct UpdaterPaths
{
    QString program{};       ///< tools/update-vulnerabilities.py once installed.
    QString catalog{};       ///< Attacks whose vulnerabilities are followed.
    QString workDirectory{}; ///< Belongs to the unprivileged account.
    QString user{QStringLiteral("networkguard")};
};

/// Runs the update in the background, with an account without rights. A failure, such
/// as a computer without network, is retried after an hour.
class Updater final : public QObject
{
    Q_OBJECT

public:
    Updater(Store& store, UpdaterPaths paths, QObject* parent = nullptr);

    void start();
    /// Starts an update now. Fails when it is already running.
    [[nodiscard]] Status update();
    [[nodiscard]] UpdateStatus status() const;

    /// Time of the next automatic update.
    [[nodiscard]] static bool isDue(const UpdateStatus& status, std::chrono::hours interval,
                                    const QDateTime& now);
    [[nodiscard]] QString resultFile() const
    {
        return m_paths.workDirectory + QStringLiteral("/vulnerabilities.json");
    }
    /// Programs that listen on a port: their packages are examined first.
    void setExposedPrograms(const QStringList& paths) { m_exposed = paths; }

signals:
    void finished(bool success, const QString& details);
    void statusChanged();

private:
    void updateDue();
    void save(const UpdateStatus& status);
    void complete(bool success, const QString& details);

    Store& m_store;
    UpdaterPaths m_paths;
    QStringList m_exposed;
    bool m_running{false};
    QTimer m_timer;
};

} // namespace netguard
