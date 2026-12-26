/// @file PortsPage.h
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

/// Ports that wait for connections, as the programs, the rules and another computer see them.
class PortsPage final : public QWidget
{
    Q_OBJECT

public:
    explicit PortsPage(AppContext& context, QWidget* parent = nullptr);

protected:
    void showEvent(QShowEvent* event) override;

private:
    void load();
    void update();

    DataTable* m_table{nullptr};
    QPushButton* m_probe{nullptr};
    QLabel* m_details{nullptr};
    QLabel* m_measured{nullptr};
    QCheckBox* m_local{nullptr};
    QList<ListeningPort> m_ports;
    AppContext& m_context;
};

} // namespace netguard
