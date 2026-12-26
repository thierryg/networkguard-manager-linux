#include "gui/dialogs/RuleDialog.h"

#include "gui/Texts.h"
#include "gui/widgets/Widgets.h"

#include <QFormLayout>
#include <QLineEdit>

namespace netguard {

RuleDialog::RuleDialog(RuleAction action, QWidget* parent)
    : QDialog(parent), m_action(new CalmComboBox), m_direction(new CalmComboBox),
      m_protocol(new CalmComboBox), m_lifetime(new CalmComboBox), m_remote(new QLineEdit),
      m_port(new QLineEdit), m_interface(new QLineEdit), m_user(new QLineEdit),
      m_comment(new QLineEdit)
{
    setWindowTitle(tr("Add a rule"));
    setMinimumWidth(480);
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    auto* form = new QFormLayout;
    form->setHorizontalSpacing(20);
    form->setRowWrapPolicy(QFormLayout::WrapLongRows);
    for (const auto item : {RuleAction::Allow, RuleAction::Block, RuleAction::Reject}) {
        m_action->addItem(Texts::action(item), static_cast<int>(item));
    }
    m_action->setCurrentIndex(m_action->findData(static_cast<int>(action)));
    for (const auto item : {Direction::In, Direction::Out}) {
        m_direction->addItem(Texts::direction(item), static_cast<int>(item));
    }
    for (const auto item : {Protocol::Tcp, Protocol::Udp, Protocol::Quic, Protocol::Icmp,
                            Protocol::Icmpv6, Protocol::Sctp, Protocol::Igmp, Protocol::Gre,
                            Protocol::Esp, Protocol::Ah, Protocol::Any}) {
        m_protocol->addItem(Texts::protocol(item), static_cast<int>(item));
    }
    m_lifetime->addItem(tr("Always"), 0);
    m_lifetime->addItem(tr("Until the service restarts"), -1);
    m_lifetime->addItem(tr("For one hour"), 60);
    m_lifetime->addItem(tr("For one day"), 1440);
    m_remote->setPlaceholderText(tr("Any. For example 192.0.2.0/24 or 2001:db8::1"));
    m_port->setPlaceholderText(tr("Any. For example 443 or 8000-8010"));
    m_interface->setPlaceholderText(tr("Any. For example eth0"));
    m_user->setPlaceholderText(tr("Any"));
    m_comment->setMaxLength(120);
    form->addRow(tr("Action"), m_action);
    form->addRow(tr("Direction"), m_direction);
    form->addRow(tr("Protocol"), m_protocol);
    form->addRow(tr("Remote computer"), m_remote);
    form->addRow(tr("Destination port"), m_port);
    form->addRow(tr("Interface"), m_interface);
    form->addRow(tr("Local account"), m_user);
    form->addRow(tr("Validity"), m_lifetime);
    form->addRow(tr("Comment"), m_comment);
    layout->addLayout(form);
    auto* row = new QHBoxLayout;
    auto* cancel = new QPushButton(tr("Cancel"));
    auto* add = primaryButton(tr("Add"));
    add->setDefault(true);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(add, &QPushButton::clicked, this, &QDialog::accept);
    row->addStretch();
    row->addWidget(cancel);
    row->addWidget(add);
    layout->addLayout(row);
    connect(m_direction, &QComboBox::activated, this, &RuleDialog::update);
    connect(m_protocol, &QComboBox::activated, this, &RuleDialog::update);
    update();
}

void RuleDialog::update()
{
    const auto protocol = static_cast<Protocol>(m_protocol->currentData().toInt());
    m_port->setEnabled(protocol == Protocol::Tcp || protocol == Protocol::Udp ||
                       protocol == Protocol::Sctp);
    m_user->setEnabled(m_direction->currentData().toInt() == static_cast<int>(Direction::Out));
}

FirewallRule RuleDialog::rule() const
{
    FirewallRule rule;
    rule.action = static_cast<RuleAction>(m_action->currentData().toInt());
    rule.direction = static_cast<Direction>(m_direction->currentData().toInt());
    rule.protocol = static_cast<Protocol>(m_protocol->currentData().toInt());
    (rule.direction == Direction::In ? rule.source : rule.destination) = m_remote->text();
    if (m_port->isEnabled()) {
        rule.destinationPort = m_port->text();
    }
    rule.interface = m_interface->text().trimmed();
    if (m_user->isEnabled()) {
        rule.user = m_user->text().trimmed();
    }
    rule.comment = m_comment->text().trimmed();
    const int minutes = m_lifetime->currentData().toInt();
    if (minutes > 0) {
        rule.lifetime = Lifetime::Temporary;
        rule.expires = QDateTime::currentDateTime().addSecs(minutes * 60LL);
    } else if (minutes < 0) {
        rule.lifetime = Lifetime::Session;
    }
    return rule;
}

} // namespace netguard
