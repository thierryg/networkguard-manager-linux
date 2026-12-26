/// @file ThreatsPage.h
#pragma once

#include "gui/AppContext.h"
#include "gui/widgets/DataTable.h"

class QCheckBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QTabWidget;
class QVBoxLayout;

namespace netguard {

/// Attacks that were detected, and vulnerabilities of the installed programs.
class ThreatsPage final : public QWidget
{
    Q_OBJECT

public:
    explicit ThreatsPage(AppContext& context, QWidget* parent = nullptr);

protected:
    void showEvent(QShowEvent* event) override;

private:
    [[nodiscard]] QWidget* createAttacks();
    [[nodiscard]] QWidget* createVulnerabilities();
    void load();
    void showAttack();
    void update();

    QTabWidget* m_tabs{nullptr};
    DataTable *m_attacks{nullptr}, *m_vulnerabilities{nullptr};
    QLabel* m_details{nullptr};
    QLabel* m_updated{nullptr};
    QPushButton *m_block{nullptr}, *m_update{nullptr};
    QLineEdit* m_search{nullptr};
    QList<Attack> m_list;
    AppContext& m_context;
};

} // namespace netguard
