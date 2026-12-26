/// @file ComputerPage.h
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

/// Controls of the computer against attacks by the network and by USB.
class ComputerPage final : public ScrollPage
{
    Q_OBJECT

public:
    explicit ComputerPage(AppContext& context, QWidget* parent = nullptr);

protected:
    void showEvent(QShowEvent* event) override;

private:
    void load();
    void show(const QList<HostCheck>& checks);

    QVBoxLayout* m_content{nullptr};
    QPushButton* m_refresh{nullptr};
    AppContext& m_context;
};

} // namespace netguard
