/// @file TrayController.h
/// Icon in the system tray.
#pragma once

#include "gui/AppContext.h"

#include <QMenu>
#include <QSystemTrayIcon>

namespace netguard {

class MainWindow;

/// Shows the state of the protection and asks for the decisions.
class TrayController final : public QObject
{
    Q_OBJECT

public:
    TrayController(AppContext& context, MainWindow& window, QObject* parent = nullptr);

    void showIcon() { m_icon.show(); }

    /// Icon of the application with a mark for the state.
    [[nodiscard]] static QIcon stateIcon(Severity level);
    /// Events that deserve a notification.
    [[nodiscard]] static bool isNotable(const Event& event);

private:
    void updateState();
    void show(const QString& title, const QString& text, Severity severity, const QString& page);
    void notifyEvent(qint64 id);
    void notifyAttack(qint64 id);
    void askDecision(qint64 id);

    AppContext& m_context;
    MainWindow& m_window;
    QMenu m_menu;
    QAction* m_state{nullptr};
    QAction* m_firewall{nullptr};
    QSystemTrayIcon m_icon;
    QString m_page;         ///< Page of the latest notification.
    qint64 m_flow{0};       ///< Flow of the latest notification.
    QDateTime m_lastWindow; ///< A storm of flows must not cover the screen.
};

} // namespace netguard
