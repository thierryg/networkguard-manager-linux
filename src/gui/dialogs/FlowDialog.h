/// @file FlowDialog.h
#pragma once

#include "gui/AppContext.h"

#include <QDialog>

class QButtonGroup;
class QCheckBox;
class QComboBox;
class QPushButton;

namespace netguard {

/// Question about a refused flow: accept, refuse, or examine its content.
class FlowDialog final : public QDialog
{
    Q_OBJECT

public:
    FlowDialog(AppContext& context, const BlockedFlow& flow, QWidget* parent = nullptr);

    /// Shows or hides the decoded layers and the bytes.
    void setIntrospection(bool visible);
    /// Bytes in hexadecimal and in text, 16 on each line.
    [[nodiscard]] static QString hexDump(const QByteArray& bytes);

private:
    [[nodiscard]] QWidget* createSummary() const;
    [[nodiscard]] QWidget* createIntrospection() const;
    void decide(bool allow);
    void updateScope();

    AppContext& m_context;
    BlockedFlow m_flow;
    QCheckBox *m_address{nullptr}, *m_port{nullptr};
    QComboBox* m_lifetime{nullptr};
    QPushButton *m_allow{nullptr}, *m_block{nullptr}, *m_more{nullptr};
    QWidget* m_introspection{nullptr};
};

} // namespace netguard
