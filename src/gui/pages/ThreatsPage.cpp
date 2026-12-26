#include "gui/pages/ThreatsPage.h"

#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/widgets/Widgets.h"

#include <QLineEdit>
#include <QLocale>
#include <QTabWidget>

namespace netguard {

ThreatsPage::ThreatsPage(AppContext& context, QWidget* parent) : QWidget(parent), m_context(context)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 20, 24, 24);
    layout->setSpacing(12);
    auto* title = textLabel(tr("Threats"));
    title->setObjectName(QStringLiteral("pageTitle"));
    layout->addWidget(title);
    layout->addWidget(
        mutedLabel(tr("Attacks seen on the network, and known vulnerabilities of the programs that "
                      "use it. The content of encrypted connections cannot be examined.")));
    m_tabs = new QTabWidget;
    m_tabs->addTab(createAttacks(), tr("Attacks"));
    m_tabs->addTab(createVulnerabilities(), tr("Vulnerabilities"));
    layout->addWidget(m_tabs, 1);
    connect(m_tabs, &QTabWidget::currentChanged, this, &ThreatsPage::load);
    connect(&context, &AppContext::statusChanged, this, &ThreatsPage::update);
    const auto reload = [this] {
        if (isVisible()) {
            load();
        }
    };
    connect(&context, &AppContext::attackDetected, this, reload);
    connect(&context, &AppContext::eventRecorded, this, reload);
}

QWidget* ThreatsPage::createAttacks()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 12, 0, 0);
    m_attacks = new DataTable({{tr("Severity"), 110, 0},
                               {tr("Attack"), 260, 0},
                               {tr("Source"), 180, 0},
                               {tr("Target"), 180, 3},
                               {tr("Count"), 70, 1},
                               {tr("Last time"), 140, 1},
                               {tr("CVE"), 150, 2}},
                              tr("No attack detected."));
    m_attacks->setObjectName(QStringLiteral("attacks"));
    layout->addWidget(m_attacks, 1);
    auto* card = new Card;
    m_details = textLabel(tr("Select an attack to read its details."));
    m_details->setTextInteractionFlags(Qt::TextSelectableByMouse);
    card->body()->addWidget(m_details);
    m_block = new QPushButton(tr("Block this source for 24 hours"));
    m_block->hide();
    card->body()->addWidget(m_block, 0, Qt::AlignLeft);
    layout->addWidget(card);
    connect(m_attacks->selectionModel(), &QItemSelectionModel::selectionChanged, this,
            &ThreatsPage::showAttack);
    connect(m_block, &QPushButton::clicked, this, [this] {
        const auto attack =
            std::ranges::find(m_list, m_attacks->currentKey().toLongLong(), &Attack::id);
        if (attack == m_list.end()) {
            return;
        }
        FirewallRule rule;
        rule.action = RuleAction::Block;
        rule.source = attack->ends.source;
        rule.lifetime = Lifetime::Temporary;
        rule.expires = QDateTime::currentDateTime().addDays(1);
        rule.comment = attack->name;
        m_context.execute(QStringLiteral("addRule"), toJson(rule), this,
                          [this](const auto&) { m_block->setEnabled(false); });
    });
    return page;
}

QWidget* ThreatsPage::createVulnerabilities()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 12, 0, 0);
    auto* row = new QHBoxLayout;
    m_search = new QLineEdit;
    m_search->setPlaceholderText(tr("Search a CVE or a package"));
    m_search->setClearButtonEnabled(true);
    m_search->setMinimumWidth(180);
    m_search->setMaximumWidth(320);
    row->addWidget(m_search);
    m_updated = mutedLabel({});
    row->addWidget(m_updated, 1);
    m_update = primaryButton(tr("Update now"));
    connect(m_update, &QPushButton::clicked, this,
            [this] { m_context.execute(QStringLiteral("update"), {}, this); });
    row->addWidget(m_update);
    layout->addLayout(row);
    m_vulnerabilities = new DataTable({{tr("Identifier"), 150, 0},
                                       {tr("Severity"), 110, 0},
                                       {tr("Package"), 150, 0},
                                       {tr("Attackers use it"), 130, 1},
                                       {tr("Listens on a port"), 130, 2},
                                       {tr("Correction"), 210, 0},
                                       {tr("Probability"), 100, 3},
                                       {tr("Summary"), 320, 2}},
                                      tr("No known vulnerability, or no update yet."));
    connect(m_search, &QLineEdit::textChanged, m_vulnerabilities, &DataTable::setFilter);
    layout->addWidget(m_vulnerabilities, 1);
    return page;
}

void ThreatsPage::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    load();
}

void ThreatsPage::update()
{
    const auto& status = m_context.status();
    m_update->setEnabled(!status.update.running);
    m_update->setText(status.update.running ? tr("Updating…") : tr("Update now"));
    m_updated->setText(!status.update.problem.isEmpty()
                           ? tr("The last update failed: %1").arg(status.update.problem)
                           : tr("Last update: %1").arg(timeText(status.update.lastSuccess)));
}

void ThreatsPage::showAttack()
{
    const auto attack =
        std::ranges::find(m_list, m_attacks->currentKey().toLongLong(), &Attack::id);
    const bool found = m_attacks->currentKey().isValid() && attack != m_list.end();
    m_block->setVisible(found && !attack->blockedSource);
    m_block->setEnabled(true);
    if (!found) {
        m_details->setText(tr("Select an attack to read its details."));
        return;
    }
    QStringList lines{Texts::attackName(attack->detector, attack->name) + QStringLiteral(" – ") +
                      Texts::osiLayer(attack->osi)};
    if (const QString explanation = Texts::attackExplanation(attack->detector);
        !explanation.isEmpty()) {
        lines.append(explanation);
    }
    if (!attack->evidence.isEmpty()) {
        lines.append(tr("Observed: %1").arg(attack->evidence));
    }
    if (!attack->cves.isEmpty()) {
        lines.append(tr("Vulnerabilities: %1").arg(attack->cves.join(QStringLiteral(", "))) +
                     (attack->exploited ? QStringLiteral(" – ") + tr("attackers use them today")
                                        : QString()));
    }
    lines.append(
        attack->verified
            ? tr("The source completed a connection, so its address is real.")
            : tr("The address of the source can be forged. Blocking it can block somebody else."));
    if (attack->blockedSource) {
        lines.append(tr("The source was blocked automatically."));
    }
    m_details->setText(lines.join(QLatin1Char('\n')));
}

void ThreatsPage::load()
{
    if (m_tabs->currentIndex() == 0) {
        m_context.request(QStringLiteral("attacks"), {{"limit", 1000}}, this,
                          [this](const Result<QJsonValue>& reply) {
                              if (!reply) {
                                  return;
                              }
                              m_list = listFromJson<Attack>(*reply);
                              QList<Row> rows;
                              for (const auto& a : std::as_const(m_list)) {
                                  rows.append(
                                      {a.id,
                                       {{Texts::severity(a.severity), Texts::icon(a.severity),
                                         Texts::color(a.severity), static_cast<int>(a.severity)},
                                        {Texts::attackName(a.detector, a.name)},
                                        {a.ends.source},
                                        {endpointText(a.ends.destination, a.ends.destinationPort)},
                                        {QString::number(a.count), {}, {}, a.count},
                                        {timeText(a.last), {}, {}, a.last},
                                        {a.cves.join(QStringLiteral(", "))}}});
                              }
                              m_attacks->setRows(rows);
                          });
        return;
    }
    m_context.request(
        QStringLiteral("vulnerabilities"), {}, this, [this](const Result<QJsonValue>& reply) {
            if (!reply) {
                return;
            }
            const auto& colors = Theme::colors();
            QList<Row> rows;
            for (const auto& v : listFromJson<Vulnerability>(*reply)) {
                rows.append(
                    {v.id + v.package,
                     {{v.id},
                      {Texts::severity(v.severity), Texts::icon(v.severity),
                       Texts::color(v.severity),
                       v.score > 0 ? v.score : static_cast<int>(v.severity) * 2.0},
                      {v.package, {}, {}, {}, v.installed},
                      v.exploited ? Cell{tr("Yes"), QStringLiteral("warning"), colors.error, 1}
                                  : Cell{tr("No"), {}, {}, 0},
                      v.exposed ? Cell{tr("Yes"), {}, {}, 1} : Cell{tr("No"), {}, {}, 0},
                      {v.fixed.isEmpty() ? tr("None yet") : tr("Version %1").arg(v.fixed)},
                      {QLocale().toString(v.epss * 100, 'f', 1) + QStringLiteral(" %"),
                       {},
                       {},
                       v.epss},
                      {v.summary}}});
            }
            m_vulnerabilities->setRows(rows);
        });
}

} // namespace netguard
