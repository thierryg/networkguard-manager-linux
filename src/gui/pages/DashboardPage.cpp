#include "gui/pages/DashboardPage.h"

#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/pages/FlowRows.h"
#include "gui/widgets/TrafficChart.h"

#include <QLocale>

namespace netguard {

Posture posture(const AppContext& context)
{
    const auto say = [](const char* text) {
        return QCoreApplication::translate("netguard::DashboardPage", text);
    };
    if (!context.isAvailable()) {
        return {Severity::High, say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "Not protected")),
                say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "The service is not running."))};
    }
    const auto& s = context.status();
    if (!context.isLoaded()) {
        return {Severity::Info,
                say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "Reading the state…")),
                {}};
    }
    if (!s.sensorReady) {
        return {Severity::High,
                say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "The traffic is not observed")),
                s.sensorProblems.join(QLatin1Char('\n'))};
    }
    if (!s.policy.firewallEnabled && s.otherFirewall.isEmpty()) {
        return {Severity::High,
                say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "The firewall is not active")),
                say(QT_TRANSLATE_NOOP("netguard::DashboardPage",
                                      "The traffic is observed, but nothing is blocked."))};
    }
    if (s.attacksToday > 0) {
        return {Severity::Medium,
                say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "Attacks were detected today")),
                say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "Read the page \"Threats\"."))};
    }
    if (s.pendingFlows > 0) {
        return {Severity::Medium,
                say(QT_TRANSLATE_NOOP("netguard::DashboardPage",
                                      "Blocked flows wait for your decision")),
                {}};
    }
    if (!s.policy.firewallEnabled) {
        return {
            Severity::Low,
            say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "Protected by another configuration")),
            say(QT_TRANSLATE_NOOP("netguard::DashboardPage",
                                  "%1 already filters on this computer. Its own rules apply."))
                .arg(Texts::backend(s.otherFirewall))};
    }
    if (s.policy.mode == FilterMode::Audit) {
        return {Severity::Low, say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "Audit mode")),
                say(QT_TRANSLATE_NOOP("netguard::DashboardPage",
                                      "The refused flows are recorded, but accepted."))};
    }
    return {Severity::Info,
            say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "The network is protected")),
            say(QT_TRANSLATE_NOOP("netguard::DashboardPage", "The firewall is active, with %1."))
                .arg(Texts::backend(s.policy.backend))};
}

DashboardPage::DashboardPage(AppContext& context, QWidget* parent)
    : ScrollPage(tr("Dashboard"), tr("Protection and traffic of this computer in real time."),
                 parent),
      m_context(context)
{
    auto* state = new Card;
    auto* row = new QHBoxLayout;
    row->setSpacing(14);
    m_icon = new QLabel;
    row->addWidget(m_icon);
    auto* texts = new QVBoxLayout;
    m_title = textLabel({});
    m_title->setObjectName(QStringLiteral("cardTitle"));
    m_details = mutedLabel({});
    texts->addWidget(m_title);
    texts->addWidget(m_details);
    row->addLayout(texts, 1);
    m_firewall = primaryButton({});
    m_firewall->setObjectName(QStringLiteral("toggleFirewall"));
    connect(m_firewall, &QPushButton::clicked, this, &DashboardPage::firewallRequested);
    row->addWidget(m_firewall);
    state->body()->addLayout(row);
    body()->addWidget(state);

    auto* tiles = new ResponsiveGrid(210);
    tiles->addWidget(
        createTile(tr("Reachable ports"), QStringLiteral("ports"), m_ports, m_portsText));
    tiles->addWidget(
        createTile(tr("Blocked flows"), QStringLiteral("traffic"), m_blocked, m_blockedText));
    tiles->addWidget(
        createTile(tr("Attacks in 24 hours"), QStringLiteral("threats"), m_attacks, m_attacksText));
    tiles->addWidget(
        createTile(tr("Vulnerabilities"), QStringLiteral("threats"), m_cves, m_cvesText));
    body()->addWidget(tiles);

    auto* traffic = new Card(tr("Traffic"));
    m_chart = new TrafficChart;
    traffic->body()->addWidget(m_chart);
    body()->addWidget(traffic);

    auto* flows = new Card(tr("Latest blocked flows"),
                           tr("Open a flow to accept it, to refuse it or to examine it."));
    m_flows = createFlowTable();
    m_flows->setFitContent(8);
    connect(m_flows, &DataTable::keyActivated, this,
            [this](const QVariant& key) { emit flowRequested(key.toLongLong()); });
    connect(m_flows, &QTableView::clicked, this,
            [this] { emit flowRequested(m_flows->currentKey().toLongLong()); });
    flows->body()->addWidget(m_flows);
    body()->addWidget(flows);
    body()->addStretch();
    connect(&context, &AppContext::statusChanged, this, &DashboardPage::update);
    connect(&context, &AppContext::availabilityChanged, this, &DashboardPage::update);
    update();
}

QWidget* DashboardPage::createTile(const QString& title, const QString& page, QLabel*& number,
                                   QLabel*& details)
{
    auto* card = new Card;
    card->body()->addWidget(mutedLabel(title));
    number = new QLabel(QStringLiteral("–"));
    number->setObjectName(QStringLiteral("bigNumber"));
    card->body()->addWidget(number);
    details = mutedLabel({});
    card->body()->addWidget(details);
    card->body()->addStretch();
    auto* open = iconButton(QStringLiteral("search"), tr("Details"), title);
    connect(open, &QToolButton::clicked, this, [this, page] { emit pageRequested(page); });
    card->body()->addWidget(open, 0, Qt::AlignLeft);
    return card;
}

void DashboardPage::showEvent(QShowEvent* event)
{
    ScrollPage::showEvent(event);
    loadFlows();
}

void DashboardPage::update()
{
    const auto& s = m_context.status();
    const auto state = posture(m_context);
    m_icon->setPixmap(tintedIcon(QStringLiteral("shield"),
                                 state.level == Severity::Info || state.level == Severity::Low
                                     ? Theme::colors().success
                                     : Texts::color(state.level),
                                 44, devicePixelRatioF()));
    m_title->setText(state.title);
    // A source that fails reduces the observation, even when the rest works.
    QStringList details{state.details};
    if (s.sensorReady) {
        details += s.sensorProblems;
    }
    details.removeAll(QString());
    m_details->setText(details.join(QLatin1Char('\n')));
    m_details->setVisible(!details.isEmpty());
    m_firewall->setText(s.policy.firewallEnabled ? tr("Disable the firewall")
                                                 : tr("Activate the firewall"));
    setPrimary(m_firewall, !s.policy.firewallEnabled);
    m_firewall->setEnabled(m_context.isAvailable());
    const QLocale locale;
    m_ports->setText(locale.toString(s.exposedPorts));
    m_portsText->setText(s.riskyPorts > 0 ? tr("%1 deserve your attention").arg(s.riskyPorts)
                                          : tr("No sensitive service"));
    m_blocked->setText(locale.toString(s.blockedIn + s.blockedOut));
    m_blockedText->setText(tr("%1 incoming, %2 outgoing")
                               .arg(locale.toString(s.blockedIn), locale.toString(s.blockedOut)));
    m_attacks->setText(locale.toString(s.attacksToday));
    m_attacksText->setText(s.attacksToday > 0 ? tr("See the details") : tr("Nothing suspicious"));
    m_cves->setText(s.vulnerabilityDate.isEmpty() ? QStringLiteral("–")
                                                  : locale.toString(s.vulnerabilities));
    m_cvesText->setText(s.vulnerabilityDate.isEmpty() ? tr("Not updated yet")
                        : s.exploitedVulnerabilities > 0
                            ? tr("%1 used by attackers").arg(s.exploitedVulnerabilities)
                            : tr("%1 can be corrected now").arg(s.correctableVulnerabilities));
    m_chart->setSamples(s.traffic);
    if (isVisible() && (s.pendingFlows != m_pending ||
                        s.blockedIn + s.blockedOut != m_flows->property("total").toInt())) {
        loadFlows();
    }
}

void DashboardPage::loadFlows()
{
    m_pending = m_context.status().pendingFlows;
    m_flows->setProperty("total", m_context.status().blockedIn + m_context.status().blockedOut);
    m_context.request(QStringLiteral("blocked"), {{"limit", 8}}, this,
                      [this](const Result<QJsonValue>& reply) {
                          if (reply) {
                              m_flows->setRows(flowRows(listFromJson<BlockedFlow>(*reply)));
                          }
                      });
}

} // namespace netguard
