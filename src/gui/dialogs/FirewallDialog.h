/// @file FirewallDialog.h
#pragma once

#include "gui/AppContext.h"

#include <QDialog>

class QCheckBox;
class QVBoxLayout;

namespace netguard {

/// Chooses the services that stay reachable, then activates the firewall.
class FirewallDialog final : public QDialog
{
    Q_OBJECT

public:
    explicit FirewallDialog(AppContext& context, QWidget* parent = nullptr);

private:
    void showPorts(const QList<ListeningPort>& ports);
    void activate();

    AppContext& m_context;
    QVBoxLayout* m_ports{nullptr};
    QList<QPair<QString, QCheckBox*>> m_boxes; ///< "tcp:22" and its box.
};

} // namespace netguard
