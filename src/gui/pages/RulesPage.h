/// @file RulesPage.h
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

/// Firewall, filtering engine, whitelist and blacklist.
class RulesPage final : public ScrollPage
{
    Q_OBJECT

public:
    explicit RulesPage(AppContext& context, QWidget* parent = nullptr);

signals:
    void firewallRequested();

protected:
    void showEvent(QShowEvent* event) override;

private:
    [[nodiscard]] QWidget* createFirewall();
    [[nodiscard]] QWidget* createEngine();
    [[nodiscard]] QWidget* createRules();
    void update();
    void load();
    void selectEngine(const QString& id);
    void savePolicy(const std::function<void(Policy&)>& change);
    void addRule();

    QLabel* m_state{nullptr};
    QPushButton* m_toggle{nullptr};
    QComboBox *m_in{nullptr}, *m_out{nullptr}, *m_mode{nullptr};
    QCheckBox *m_ping{nullptr}, *m_discovery{nullptr};
    QVBoxLayout* m_engines{nullptr};
    QString m_enginesShown;
    DataTable *m_allowed{nullptr}, *m_refused{nullptr};
    QTabWidget* m_lists{nullptr};
    QList<FirewallRule> m_rules;
    AppContext& m_context;
};

} // namespace netguard
