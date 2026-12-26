/// @file RuleDialog.h
#pragma once

#include "core/Types.h"

#include <QDialog>

class QComboBox;
class QLineEdit;

namespace netguard {

/// Entry of a rule of the whitelist or of the blacklist.
class RuleDialog final : public QDialog
{
    Q_OBJECT

public:
    explicit RuleDialog(RuleAction action, QWidget* parent = nullptr);
    /// Rule as it was entered. normalizeRule() has to verify it.
    [[nodiscard]] FirewallRule rule() const;

private:
    void update();
    QComboBox *m_action, *m_direction, *m_protocol, *m_lifetime;
    QLineEdit *m_remote, *m_port, *m_interface, *m_user, *m_comment;
};

} // namespace netguard
