/// @file HistoryPage.h
#pragma once

#include "gui/AppContext.h"
#include "gui/widgets/DataTable.h"

class QCheckBox;
class QLineEdit;
class QPushButton;
class QTabWidget;
class QVBoxLayout;

namespace netguard {

/// Actions of the administrators and of the service.
class HistoryPage final : public QWidget
{
    Q_OBJECT

public:
    explicit HistoryPage(AppContext& context, QWidget* parent = nullptr);

protected:
    void showEvent(QShowEvent* event) override;

private:
    void load(bool more);

    DataTable* m_table{nullptr};
    QPushButton* m_more{nullptr};
    QList<Event> m_events;
    AppContext& m_context;
};

} // namespace netguard
