/// @file KnockPage.h
#pragma once

#include "gui/AppContext.h"
#include "gui/widgets/DataTable.h"

class QCheckBox;
class QLineEdit;
class QPushButton;
class QTabWidget;
class QVBoxLayout;

namespace netguard {

/// Sequences of packets that open a port or start a program.
class KnockPage final : public QWidget
{
    Q_OBJECT

public:
    explicit KnockPage(AppContext& context, QWidget* parent = nullptr);

protected:
    void showEvent(QShowEvent* event) override;

private:
    void load();
    void edit(const KnockSequence& sequence);

    DataTable* m_table{nullptr};
    QPushButton* m_unlock{nullptr};
    QList<KnockSequence> m_sequences;
    bool m_loaded{false};
    AppContext& m_context;
};

} // namespace netguard
