/// @file KnockDialog.h
#pragma once

#include "core/Types.h"

#include <QDialog>

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QSpinBox;
class QWidget;

namespace netguard {

/// Entry of a port knocking sequence and of its action.
class KnockDialog final : public QDialog
{
    Q_OBJECT

public:
    explicit KnockDialog(const KnockSequence& sequence, QWidget* parent = nullptr);
    [[nodiscard]] KnockSequence sequence() const;

private:
    void update();
    KnockSequence m_original;
    QLineEdit *m_name, *m_steps, *m_secret, *m_program, *m_arguments, *m_account;
    QComboBox *m_method, *m_protocol;
    QSpinBox *m_window, *m_port, *m_duration;
    QCheckBox* m_enabled;
    QLabel* m_help;
};

} // namespace netguard
