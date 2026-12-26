/// @file DashboardPage.h
#pragma once

#include "gui/AppContext.h"
#include "gui/widgets/DataTable.h"
#include "gui/widgets/Widgets.h"

class QCheckBox;
class QLineEdit;
class QPushButton;
class QTabWidget;
class QVBoxLayout;

namespace netguard {

/// Overall state, traffic and the flows that wait for a decision.
class DashboardPage final : public ScrollPage
{
    Q_OBJECT

public:
    explicit DashboardPage(AppContext& context, QWidget* parent = nullptr);

signals:
    void flowRequested(qint64 id);
    void pageRequested(const QString& id);
    void firewallRequested();

protected:
    void showEvent(QShowEvent* event) override;

private:
    [[nodiscard]] QWidget* createTile(const QString& title, const QString& page, QLabel*& number,
                                      QLabel*& details);
    void update();
    void loadFlows();

    QLabel* m_icon{nullptr};
    QLabel* m_title{nullptr};
    QLabel* m_details{nullptr};
    QPushButton* m_firewall{nullptr};
    class TrafficChart* m_chart{nullptr};
    QLabel *m_ports{nullptr}, *m_portsText{nullptr}, *m_attacks{nullptr}, *m_attacksText{nullptr};
    QLabel *m_blocked{nullptr}, *m_blockedText{nullptr}, *m_cves{nullptr}, *m_cvesText{nullptr};
    DataTable* m_flows{nullptr};
    int m_pending{-1};
    AppContext& m_context;
};

/// Summary of the state, also used by the tray icon.
struct Posture
{
    Severity level{Severity::Info};
    QString title{};
    QString details{};
};
[[nodiscard]] Posture posture(const AppContext& context);

} // namespace netguard
