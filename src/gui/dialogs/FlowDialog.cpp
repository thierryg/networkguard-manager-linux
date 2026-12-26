#include "gui/dialogs/FlowDialog.h"

#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/pages/FlowRows.h"
#include "gui/widgets/Widgets.h"

#include <QCheckBox>
#include <QFormLayout>
#include <QPlainTextEdit>
#include <QScrollArea>

namespace netguard {

FlowDialog::FlowDialog(AppContext& context, const BlockedFlow& flow, QWidget* parent)
    : QDialog(parent), m_context(context), m_flow(flow)
{
    setWindowTitle(tr("Blocked flow"));
    setMinimumWidth(460);
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    auto* header = new QHBoxLayout;
    header->setSpacing(14);
    auto* icon = new QLabel;
    icon->setPixmap(tintedIcon(Texts::directionIcon(flow.direction), Texts::color(flow.risk), 40,
                               devicePixelRatioF()));
    header->addWidget(icon, 0, Qt::AlignTop);
    auto* texts = new QVBoxLayout;
    const QString remote = flow.hostname.isEmpty() ? flow.remote() : flow.hostname;
    const QString service = serviceText(flow.ends, flow.application);
    auto* title =
        textLabel(flow.direction == Direction::In
                      ? tr("%1 wants to reach %2 on this computer").arg(remote, service)
                  : flow.process.name.isEmpty()
                      ? tr("This computer wants to reach %2 on %1").arg(remote, service)
                      : tr("%3 wants to reach %2 on %1").arg(remote, service, flow.process.name));
    title->setObjectName(QStringLiteral("cardTitle"));
    texts->addWidget(title);
    texts->addWidget(new Badge(Texts::icon(flow.risk),
                               tr("Risk: %1").arg(Texts::severity(flow.risk)),
                               Texts::color(flow.risk)));
    header->addLayout(texts, 1);
    layout->addLayout(header);
    for (const auto& reason : flow.reasons) {
        layout->addWidget(mutedLabel(QStringLiteral("• ") + Texts::flowReason(reason)));
    }
    layout->addWidget(createSummary());

    auto* scope = new Card(tr("Your decision applies to"));
    m_address = new QCheckBox(tr("only this remote computer (%1)").arg(flow.remote()));
    m_address->setChecked(true);
    m_port = new QCheckBox(tr("only this service (%1)").arg(service));
    m_port->setChecked(true);
    m_port->setVisible(flow.ends.destinationPort > 0);
    scope->body()->addWidget(m_address);
    scope->body()->addWidget(m_port);
    m_lifetime = new CalmComboBox;
    m_lifetime->addItem(tr("Always"), 0);
    m_lifetime->addItem(tr("Until the service restarts"), -1);
    m_lifetime->addItem(tr("For 10 minutes"), 10);
    m_lifetime->addItem(tr("For one hour"), 60);
    m_lifetime->addItem(tr("For one day"), 1440);
    scope->body()->addWidget(m_lifetime, 0, Qt::AlignLeft);
    layout->addWidget(scope);
    connect(m_address, &QCheckBox::toggled, this, &FlowDialog::updateScope);
    connect(m_port, &QCheckBox::toggled, this, &FlowDialog::updateScope);

    m_introspection = createIntrospection();
    m_introspection->hide();
    layout->addWidget(m_introspection, 1);

    auto* buttons = new QHBoxLayout;
    m_more = new QPushButton;
    m_more->setObjectName(QStringLiteral("moreInformation"));
    connect(m_more, &QPushButton::clicked, this,
            [this] { setIntrospection(!m_introspection->isVisibleTo(this)); });
    m_block = new QPushButton(tr("Refuse and block"));
    m_block->setObjectName(QStringLiteral("block"));
    m_block->setIcon(Theme::icon(QStringLiteral("blocked"), &Theme::Colors::error));
    connect(m_block, &QPushButton::clicked, this, [this] { decide(false); });
    // A dangerous flow is never the default answer.
    m_allow = flow.risk >= Severity::High ? new QPushButton(tr("OK, I accept it"))
                                          : primaryButton(tr("OK, I accept it"));
    m_allow->setObjectName(QStringLiteral("allow"));
    connect(m_allow, &QPushButton::clicked, this, [this] { decide(true); });
    for (auto* button : {m_more, m_block, m_allow}) {
        button->setAutoDefault(false);
    }
    buttons->addWidget(m_more);
    buttons->addStretch();
    buttons->addWidget(m_block);
    buttons->addWidget(m_allow);
    layout->addLayout(buttons);
    setIntrospection(false);
}

QWidget* FlowDialog::createSummary() const
{
    auto* card = new Card;
    auto* form = new QFormLayout;
    form->setHorizontalSpacing(20);
    form->setRowWrapPolicy(QFormLayout::WrapLongRows);
    const auto add = [form](const QString& label, const QString& value) {
        if (!value.isEmpty()) {
            auto* text = textLabel(value);
            text->setTextInteractionFlags(Qt::TextSelectableByMouse);
            auto* name = mutedLabel(label);
            name->setWordWrap(false); // The form would cut the second line.
            form->addRow(name, text);
        }
    };
    add(tr("Protocol"), QStringLiteral("%1, %2").arg(Texts::protocol(m_flow.ends.protocol),
                                                     Texts::family(m_flow.ends.family)));
    add(tr("Highest layer"), Texts::osiLayer(m_flow.osi));
    add(tr("Source"), endpointText(m_flow.ends.source, m_flow.ends.sourcePort));
    add(tr("Destination"), endpointText(m_flow.ends.destination, m_flow.ends.destinationPort));
    add(tr("Name of the remote computer"),
        m_flow.hostname.isEmpty() ? tr("unknown") : m_flow.hostname);
    if (m_flow.direction == Direction::In) {
        add(tr("System of the remote computer"),
            m_flow.system.isEmpty()
                ? tr("unknown")
                : tr("probably %1 (%2)")
                      .arg(m_flow.system, Texts::confidence(m_flow.systemConfidence)));
    }
    if (m_flow.direction == Direction::Out) {
        add(tr("Program"),
            m_flow.process.path.isEmpty() ? tr("unknown, it already ended") : m_flow.process.path);
        add(tr("Account"), m_flow.process.user);
    }
    add(tr("Interface"), m_flow.interface);
    add(tr("Attempts"), tr("%1, the last one at %2").arg(m_flow.count).arg(timeText(m_flow.last)));
    if (!m_flow.dropped) {
        add(tr("Audit mode"), tr("this flow was recorded, but not blocked"));
    }
    card->body()->addLayout(form);
    return card;
}

QString FlowDialog::hexDump(const QByteArray& bytes)
{
    QString text;
    for (qsizetype i = 0; i < bytes.size(); i += 16) {
        const auto part = bytes.mid(i, 16);
        QString readable;
        for (const char c : part) {
            readable += c >= 32 && c < 127 ? QLatin1Char(c) : QLatin1Char('.');
        }
        text += QStringLiteral("%1  %2  %3\n")
                    .arg(i, 4, 16, QLatin1Char('0'))
                    .arg(QString::fromLatin1(part.toHex(' ')), -47)
                    .arg(readable);
    }
    return text;
}

QWidget* FlowDialog::createIntrospection() const
{
    auto* widget = new QWidget;
    auto* layout = new QVBoxLayout(widget);
    layout->setContentsMargins(0, 0, 0, 0);
    QString text;
    for (const auto& layer : m_flow.layers) {
        text += QStringLiteral("%1: %2\n")
                    .arg(Texts::osiLayer(layer[QLatin1String("osi")].toInt()),
                         layer[QLatin1String("name")].toString());
        for (const auto& field : layer[QLatin1String("fields")].toArray()) {
            text += QStringLiteral("    %1 %2\n")
                        .arg(field.toArray().at(0).toString(), -20)
                        .arg(field.toArray().at(1).toString());
        }
    }
    if (text.isEmpty()) {
        text = tr("This engine only gives the header of the packet.") + QLatin1Char('\n');
    }
    text += QLatin1Char('\n') + hexDump(QByteArray::fromBase64(m_flow.payload.toLatin1()));
    // Plain text: the content of the packet is chosen by its sender.
    auto* view = new QPlainTextEdit(text);
    view->setObjectName(QStringLiteral("introspection"));
    view->setReadOnly(true);
    view->setLineWrapMode(QPlainTextEdit::NoWrap);
    view->setMinimumHeight(260);
    layout->addWidget(view);
    return widget;
}

void FlowDialog::setIntrospection(bool visible)
{
    m_introspection->setVisible(visible);
    m_more->setText(visible ? tr("Less information") : tr("More information"));
    adjustSize();
    resize(std::max(width(), visible ? 720 : 520), height());
}

void FlowDialog::updateScope()
{
    const bool precise = m_address->isChecked() || (m_port->isChecked() && !m_port->isHidden());
    m_allow->setEnabled(precise);
    m_block->setEnabled(precise);
}

void FlowDialog::decide(bool allow)
{
    DecisionScope scope;
    scope.address = m_address->isChecked();
    scope.port = m_port->isChecked() && m_flow.ends.destinationPort > 0;
    const int minutes = m_lifetime->currentData().toInt();
    scope.lifetime = minutes == 0  ? Lifetime::Permanent
                     : minutes < 0 ? Lifetime::Session
                                   : Lifetime::Temporary;
    scope.minutes = std::max(minutes, 1);
    m_context.execute(QStringLiteral("decide"),
                      {{"id", m_flow.id}, {"allow", allow}, {"scope", toJson(scope)}}, this,
                      [this](const auto&) { accept(); });
}

} // namespace netguard
