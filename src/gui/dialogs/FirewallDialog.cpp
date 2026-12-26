#include "gui/dialogs/FirewallDialog.h"

#include "gui/Texts.h"
#include "gui/widgets/Widgets.h"

#include <QCheckBox>

namespace netguard {

FirewallDialog::FirewallDialog(AppContext& context, QWidget* parent)
    : QDialog(parent), m_context(context)
{
    setWindowTitle(tr("Activate the firewall"));
    resize(560, 460);
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    layout->addWidget(textLabel(
        tr("The connections that other computers start will be refused, except those of the "
           "services that you keep below. What you start yourself continues to work.")));
    auto* card = new Card(tr("Services that stay reachable"));
    m_ports = new QVBoxLayout;
    m_ports->addWidget(mutedLabel(tr("Reading the ports…")));
    card->body()->addLayout(m_ports);
    card->body()->addStretch();
    layout->addWidget(card, 1);
    layout->addWidget(mutedLabel(tr("Engine: %1. You will have %2 seconds to confirm that "
                                    "everything works. Without an answer, the firewall is undone.")
                                     .arg(Texts::backend(context.status().policy.backend))
                                     .arg(ManagerService::kConfirmationSeconds)));
    auto* row = new QHBoxLayout;
    auto* cancel = new QPushButton(tr("Cancel"));
    auto* activate = primaryButton(tr("Activate"));
    activate->setObjectName(QStringLiteral("activate"));
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(activate, &QPushButton::clicked, this, &FirewallDialog::activate);
    row->addStretch();
    row->addWidget(cancel);
    row->addWidget(activate);
    layout->addLayout(row);
    context.request(QStringLiteral("ports"), {}, this, [this](const Result<QJsonValue>& reply) {
        showPorts(reply ? listFromJson<ListeningPort>(*reply) : QList<ListeningPort>());
    });
}

void FirewallDialog::showPorts(const QList<ListeningPort>& ports)
{
    clearLayout(m_ports);
    for (const auto& port : ports) {
        const QString key = QStringLiteral("%1:%2").arg(enumName(port.protocol)).arg(port.port);
        const bool known =
            std::ranges::any_of(m_boxes, [&key](const auto& item) { return item.first == key; });
        // A UDP port above this limit belongs to a client, and changes each time.
        if (port.scope == PortScope::Computer || known ||
            (port.protocol == Protocol::Udp && port.port >= 32768)) {
            continue;
        }
        QStringList names{
            QStringLiteral("%1 %2").arg(Texts::protocol(port.protocol)).arg(port.port),
            port.service, port.process.name};
        names.removeAll(QString());
        names.removeDuplicates();
        auto* box = new QCheckBox(names.join(QStringLiteral(" – ")));
        box->setObjectName(QStringLiteral("keep-") + key);
        box->setToolTip(Texts::portAdvice(port.advice));
        // Losing the remote access is the most frequent accident.
        box->setChecked(port.port == 22 || port.process.name.startsWith(QLatin1String("sshd")));
        m_boxes.append({key, box});
        m_ports->addWidget(box);
    }
    if (m_boxes.isEmpty()) {
        m_ports->addWidget(mutedLabel(tr("No program waits for connections from the network.")));
    }
}

void FirewallDialog::activate()
{
    QStringList keep;
    for (const auto& [key, box] : std::as_const(m_boxes)) {
        if (box->isChecked()) {
            keep.append(key);
        }
    }
    m_context.execute(QStringLiteral("enableFirewall"),
                      {{"keep", QJsonArray::fromStringList(keep)}}, this,
                      [this](const auto&) { accept(); });
}

} // namespace netguard
