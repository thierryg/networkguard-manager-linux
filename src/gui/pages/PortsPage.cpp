#include "gui/pages/PortsPage.h"

#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/widgets/Widgets.h"

#include <QCheckBox>

namespace netguard {

PortsPage::PortsPage(AppContext& context, QWidget* parent) : QWidget(parent), m_context(context)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 20, 24, 24);
    layout->setSpacing(12);
    auto* title = textLabel(tr("Ports"));
    title->setObjectName(QStringLiteral("pageTitle"));
    layout->addWidget(title);
    layout->addWidget(mutedLabel(
        tr("Programs that wait for connections, and what another computer can reach. The measure "
           "connects to each port from an isolated network "
           "of this computer, through the firewall. It cannot see what your router blocks.")));
    auto* row = new QHBoxLayout;
    m_probe = primaryButton(tr("Measure from outside"));
    connect(m_probe, &QPushButton::clicked, this, [this] {
        m_context.execute(QStringLiteral("probe"), {}, this, [this](const auto&) { load(); });
    });
    row->addWidget(m_probe);
    m_measured = mutedLabel({});
    row->addWidget(m_measured, 1);
    m_local = new QCheckBox(tr("Also show the ports of this computer only"));
    connect(m_local, &QCheckBox::toggled, this, &PortsPage::update);
    row->addWidget(m_local);
    layout->addLayout(row);
    m_table = new DataTable({{tr("Port"), 80, 0},
                             {tr("Protocol"), 90, 0},
                             {tr("Service"), 110, 0},
                             {tr("Address"), 150, 1},
                             {tr("Program"), 150, 0},
                             {tr("Account"), 100, 3},
                             {tr("Firewall"), 110, 0},
                             {tr("Seen from outside"), 150, 0},
                             {tr("Risk"), 110, 1},
                             {tr("Advice"), 340, 2}},
                            tr("No port waits for connections from the network."));
    layout->addWidget(m_table, 1);
    connect(&context, &AppContext::statusChanged, this, [this] {
        const bool busy = m_context.status().probing;
        m_probe->setEnabled(!busy);
        m_probe->setText(busy ? tr("Measuring…") : tr("Measure from outside"));
    });
    connect(&context, &AppContext::eventRecorded, this, [this] {
        if (isVisible()) {
            load(); // The rules can have changed.
        }
    });
}

void PortsPage::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    load();
}

void PortsPage::load()
{
    m_context.request(QStringLiteral("ports"), {}, this, [this](const Result<QJsonValue>& reply) {
        if (reply) {
            m_ports = listFromJson<ListeningPort>(*reply);
            update();
        }
    });
}

void PortsPage::update()
{
    const auto& colors = Theme::colors();
    const auto state = [&colors](PortState value) {
        return Cell{Texts::portState(value),
                    value == PortState::Open      ? QStringLiteral("unlock")
                    : value == PortState::Unknown ? QStringLiteral("question")
                                                  : QStringLiteral("lock"),
                    value == PortState::Open      ? colors.warning
                    : value == PortState::Unknown ? colors.muted
                                                  : colors.success};
    };
    QList<Row> rows;
    QDateTime measured;
    for (const auto& port : std::as_const(m_ports)) {
        const bool local = port.scope == PortScope::Computer;
        if (local && !m_local->isChecked()) {
            continue;
        }
        measured = port.measured.isValid() ? port.measured : measured;
        rows.append(
            {QStringLiteral("%1/%2/%3").arg(port.port).arg(enumName(port.protocol), port.address),
             {{QString::number(port.port), {}, {}, port.port},
              {Texts::protocol(port.protocol) +
               (port.family == IpFamily::V6 ? QStringLiteral("/6") : QStringLiteral("/4"))},
              {port.service},
              {port.address},
              {port.process.name, {}, {}, {}, port.process.path},
              {port.process.user},
              state(port.firewall),
              state(port.external),
              {Texts::severity(port.risk), Texts::icon(port.risk), Texts::color(port.risk),
               static_cast<int>(port.risk)},
              {Texts::portAdvice(port.advice)}}});
    }
    m_table->setRows(rows);
    m_measured->setText(measured.isValid() ? tr("Last measure: %1").arg(timeText(measured))
                                           : tr("Not measured since the service started"));
}

} // namespace netguard
