#include "gui/TrayController.h"

#include "gui/MainWindow.h"
#include "gui/Preferences.h"
#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/pages/DashboardPage.h"
#include "gui/pages/FlowRows.h"

#include <QApplication>
#include <QPainter>

namespace netguard {

TrayController::TrayController(AppContext& context, MainWindow& window, QObject* parent)
    : QObject(parent), m_context(context), m_window(window)
{
    const auto addPage = [this](const QString& text, const QString& page) {
        connect(m_menu.addAction(text), &QAction::triggered, this, [this, page] {
            m_window.showPage(page);
            m_window.present();
        });
    };
    addPage(tr("Open NetworkGuard Manager"), QStringLiteral("dashboard"));
    m_state = m_menu.addAction(QString());
    m_state->setEnabled(false);
    m_menu.addSeparator();
    m_firewall = m_menu.addAction(QString());
    connect(m_firewall, &QAction::triggered, this, [this] {
        m_window.present();
        m_window.toggleFirewall();
    });
    m_menu.addSeparator();
    addPage(tr("Traffic and access log"), QStringLiteral("traffic"));
    addPage(tr("Whitelist and blacklist"), QStringLiteral("rules"));
    addPage(tr("Threats"), QStringLiteral("threats"));
    addPage(tr("Settings"), QStringLiteral("settings"));
    m_menu.addSeparator();
    connect(m_menu.addAction(tr("About")), &QAction::triggered, this, [this] {
        m_window.present();
        m_window.openAbout();
    });
    connect(m_menu.addAction(tr("Quit")), &QAction::triggered, qApp, &QCoreApplication::quit);

    m_icon.setContextMenu(&m_menu);
    connect(&m_icon, &QSystemTrayIcon::activated, this,
            [this](QSystemTrayIcon::ActivationReason reason) {
                if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick) {
                    m_window.present();
                }
            });
    connect(&m_icon, &QSystemTrayIcon::messageClicked, this, [this] {
        if (m_flow > 0) {
            m_window.openFlow(m_flow);
        } else {
            m_window.showPage(m_page);
            m_window.present();
        }
    });
    connect(&context, &AppContext::statusChanged, this, &TrayController::updateState);
    connect(&context, &AppContext::availabilityChanged, this, &TrayController::updateState);
    connect(&context, &AppContext::eventRecorded, this, &TrayController::notifyEvent);
    connect(&context, &AppContext::attackDetected, this, &TrayController::notifyAttack);
    connect(&context, &AppContext::flowBlocked, this, &TrayController::askDecision);
    updateState();
}

QIcon TrayController::stateIcon(Severity level)
{
    QPixmap pixmap = QApplication::windowIcon().pixmap(64);
    if (pixmap.isNull()) {
        pixmap = QPixmap(64, 64);
        pixmap.fill(Qt::transparent);
    }
    if (level >= Severity::Medium) {
        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.scale(pixmap.width() / 64.0 / pixmap.devicePixelRatio(),
                      pixmap.height() / 64.0 / pixmap.devicePixelRatio());
        painter.setPen(QPen(Qt::white, 4));
        painter.setBrush(Texts::color(level));
        painter.drawEllipse(QRectF(34, 34, 27, 27));
        // The shape differs too, for those who do not see the color.
        painter.setPen(QPen(Qt::white, 5, Qt::SolidLine, Qt::RoundCap));
        if (level >= Severity::High) {
            painter.drawLine(QPointF(42, 42), QPointF(53, 53));
            painter.drawLine(QPointF(53, 42), QPointF(42, 53));
        } else {
            painter.drawLine(QPointF(47.5, 41), QPointF(47.5, 48));
            painter.drawPoint(QPointF(47.5, 54.5));
        }
    }
    return QIcon(pixmap);
}

void TrayController::updateState()
{
    const auto state = posture(m_context);
    m_icon.setIcon(stateIcon(state.level));
    m_icon.setToolTip(QStringLiteral("NetworkGuard Manager\n") + state.title);
    m_state->setText(state.title);
    m_firewall->setText(m_context.status().policy.firewallEnabled ? tr("Disable the firewall…")
                                                                  : tr("Activate the firewall…"));
    m_firewall->setEnabled(m_context.isAvailable());
}

bool TrayController::isNotable(const Event& event)
{
    return event.severity >= Severity::Medium;
}

void TrayController::show(const QString& title, const QString& text, Severity severity,
                          const QString& page)
{
    if (m_icon.isVisible() && Preferences::load().notifications) {
        m_page = page;
        m_icon.showMessage(title, text,
                           severity >= Severity::High     ? QSystemTrayIcon::Critical
                           : severity == Severity::Medium ? QSystemTrayIcon::Warning
                                                          : QSystemTrayIcon::Information,
                           8000);
    }
}

void TrayController::notifyEvent(qint64 id)
{
    // The signal reaches every account of the computer, so the content is requested.
    m_context.request(QStringLiteral("events"), {{"limit", 20}}, this,
                      [this, id](const Result<QJsonValue>& reply) {
                          for (const auto& event :
                               reply ? listFromJson<Event>(*reply) : QList<Event>()) {
                              if (event.id == id && isNotable(event)) {
                                  m_flow = 0;
                                  show(Texts::event(event.kind), event.subject, event.severity,
                                       QStringLiteral("history"));
                              }
                          }
                      });
}

void TrayController::notifyAttack(qint64 id)
{
    m_context.request(QStringLiteral("attacks"), {{"limit", 20}}, this,
                      [this, id](const Result<QJsonValue>& reply) {
                          for (const auto& attack :
                               reply ? listFromJson<Attack>(*reply) : QList<Attack>()) {
                              if (attack.id == id && attack.severity >= Severity::Medium) {
                                  m_flow = 0;
                                  show(tr("Attack detected: %1")
                                           .arg(Texts::attackName(attack.detector, attack.name)),
                                       tr("Source: %1").arg(attack.ends.source), attack.severity,
                                       QStringLiteral("threats"));
                              }
                          }
                      });
}

void TrayController::askDecision(qint64 id)
{
    m_context.request(QStringLiteral("flow"), {{"id", id}}, this,
                      [this, id](const Result<QJsonValue>& reply) {
                          if (!reply) {
                              return;
                          }
                          const auto flow = fromJson<BlockedFlow>(reply->toObject());
                          m_flow = id;
                          const QString remote =
                              flow.hostname.isEmpty()
                                  ? flow.remote()
                                  : QStringLiteral("%1 (%2)").arg(flow.hostname, flow.remote());
                          show(flow.direction == Direction::In ? tr("Incoming flow blocked")
                                                               : tr("Outgoing flow blocked"),
                               QStringLiteral("%1, %2, %3")
                                   .arg(remote, Texts::protocol(flow.ends.protocol),
                                        serviceText(flow.ends, flow.application)),
                               flow.risk, QStringLiteral("traffic"));
                          // One window at a time: a scan of the ports would open hundreds of them.
                          // The others wait on the page of the traffic.
                          const auto now = QDateTime::currentDateTime();
                          if (Preferences::load().askAboutFlows &&
                              (!m_lastWindow.isValid() || m_lastWindow.secsTo(now) >= 20)) {
                              m_lastWindow = now;
                              m_window.openFlow(id);
                          }
                      });
}

} // namespace netguard
