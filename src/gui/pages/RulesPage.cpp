#include "gui/pages/RulesPage.h"

#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/dialogs/RuleDialog.h"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QRadioButton>
#include <QTabWidget>

namespace netguard {

RulesPage::RulesPage(AppContext& context, QWidget* parent)
    : ScrollPage(tr("Rules"),
                 tr("What the firewall accepts and refuses. The blacklist has priority over the "
                    "whitelist."),
                 parent),
      m_context(context)
{
    body()->addWidget(createFirewall());
    body()->addWidget(createRules());
    body()->addWidget(createEngine());
    body()->addStretch();
    connect(&context, &AppContext::statusChanged, this, &RulesPage::update);
    connect(&context, &AppContext::eventRecorded, this, [this] {
        if (isVisible()) {
            load();
        }
    });
    if (context.isLoaded()) {
        update();
    }
}

QWidget* RulesPage::createFirewall()
{
    auto* card = new Card(tr("Firewall"));
    auto* row = new QHBoxLayout;
    m_state = textLabel({});
    row->addWidget(m_state, 1);
    m_toggle = primaryButton({});
    connect(m_toggle, &QPushButton::clicked, this, &RulesPage::firewallRequested);
    row->addWidget(m_toggle);
    card->body()->addLayout(row);
    auto* form = new QFormLayout;
    form->setRowWrapPolicy(QFormLayout::WrapLongRows);
    form->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
    form->setHorizontalSpacing(20);
    const auto addAction = [&](const QString& label, RuleAction Policy::*field) {
        auto* box = new CalmComboBox;
        for (const auto action : {RuleAction::Allow, RuleAction::Block, RuleAction::Reject}) {
            box->addItem(Texts::action(action), static_cast<int>(action));
        }
        connect(box, &QComboBox::activated, this, [this, box, field] {
            savePolicy([&](Policy& policy) {
                policy.*field = static_cast<RuleAction>(box->currentData().toInt());
            });
        });
        form->addRow(label, box);
        return box;
    };
    m_in = addAction(tr("Incoming flows without a rule"), &Policy::defaultIn);
    m_out = addAction(tr("Outgoing flows without a rule"), &Policy::defaultOut);
    m_mode = new CalmComboBox;
    m_mode->addItem(tr("Block the refused flows"), static_cast<int>(FilterMode::Enforce));
    m_mode->addItem(tr("Audit: record them without blocking"), static_cast<int>(FilterMode::Audit));
    connect(m_mode, &QComboBox::activated, this, [this] {
        savePolicy([this](Policy& policy) {
            policy.mode = static_cast<FilterMode>(m_mode->currentData().toInt());
        });
    });
    form->addRow(tr("Mode"), m_mode);
    card->body()->addLayout(form);
    m_ping = new QCheckBox(tr("Answer to ping"));
    connect(m_ping, &QCheckBox::clicked, this, [this](bool checked) {
        savePolicy([checked](Policy& policy) { policy.allowPing = checked; });
    });
    m_discovery =
        new QCheckBox(tr("Discover printers and devices of the local network (mDNS, SSDP)"));
    connect(m_discovery, &QCheckBox::clicked, this, [this](bool checked) {
        savePolicy([checked](Policy& policy) { policy.allowDiscovery = checked; });
    });
    card->body()->addWidget(m_ping);
    card->body()->addWidget(m_discovery);
    return card;
}

QWidget* RulesPage::createEngine()
{
    auto* card = new Card(tr("Filtering engine"),
                          tr("Technique that applies the rules. A missing engine is installed when "
                             "you choose it. The rules move to the new engine without any "
                             "unprotected moment."));
    m_engines = new QVBoxLayout;
    m_engines->setSpacing(10);
    card->body()->addLayout(m_engines);
    auto* preview = new QPushButton(tr("Show the generated configuration"));
    connect(preview, &QPushButton::clicked, this, [this] {
        m_context.execute(QStringLiteral("preview"), {}, this, [this](const QJsonValue& value) {
            QDialog dialog(this);
            dialog.setWindowTitle(tr("Generated configuration"));
            dialog.resize(820, 620);
            auto* layout = new QVBoxLayout(&dialog);
            auto* text = new QPlainTextEdit(value.toString());
            text->setObjectName(QStringLiteral("introspection"));
            text->setReadOnly(true);
            text->setLineWrapMode(QPlainTextEdit::NoWrap);
            layout->addWidget(text);
            auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close);
            connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
            layout->addWidget(buttons);
            dialog.exec();
        });
    });
    card->body()->addWidget(preview, 0, Qt::AlignLeft);
    return card;
}

QWidget* RulesPage::createRules()
{
    auto* card = new Card;
    m_lists = new QTabWidget;
    m_lists->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Maximum);
    const auto addTable = [this](const QString& title, const QString& empty) {
        auto* table = new DataTable({{tr("Direction"), 110, 0},
                                     {tr("Remote computer"), 190, 0},
                                     {tr("Protocol"), 90, 0},
                                     {tr("Port"), 110, 0},
                                     {tr("Validity"), 170, 2},
                                     {tr("Origin"), 170, 3},
                                     {tr("State"), 100, 1},
                                     {tr("Comment"), 180, 2}},
                                    empty);
        table->setFitContent(10);
        m_lists->addTab(table, title);
        return table;
    };
    m_allowed = addTable(tr("Whitelist"),
                         tr("No rule. The connections that you start yourself always work."));
    m_refused = addTable(tr("Blacklist"), tr("Nothing is explicitly refused."));
    card->body()->addWidget(m_lists);
    auto* row = new QHBoxLayout;
    auto* add = primaryButton(tr("Add a rule…"));
    add->setObjectName(QStringLiteral("addRule"));
    connect(add, &QPushButton::clicked, this, &RulesPage::addRule);
    auto* toggle = new QPushButton(tr("Enable or disable"));
    auto* remove = new QPushButton(tr("Delete"));
    const auto selected = [this]() -> const FirewallRule* {
        const auto key = static_cast<DataTable*>(m_lists->currentWidget())->currentKey();
        const auto it = std::ranges::find(m_rules, key.toLongLong(), &FirewallRule::id);
        return key.isValid() && it != m_rules.end() ? &*it : nullptr;
    };
    connect(toggle, &QPushButton::clicked, this, [this, selected] {
        if (const auto* rule = selected()) {
            m_context.execute(QStringLiteral("setRuleEnabled"),
                              {{"id", rule->id}, {"enabled", !rule->enabled}}, this,
                              [this](const auto&) { load(); });
        }
    });
    connect(remove, &QPushButton::clicked, this, [this, selected] {
        if (const auto* rule = selected()) {
            m_context.execute(QStringLiteral("removeRule"), {{"id", rule->id}}, this,
                              [this](const auto&) { load(); });
        }
    });
    row->addWidget(add);
    row->addWidget(toggle);
    row->addWidget(remove);
    row->addStretch();
    card->body()->addLayout(row);
    return card;
}

void RulesPage::showEvent(QShowEvent* event)
{
    ScrollPage::showEvent(event);
    load();
}

void RulesPage::savePolicy(const std::function<void(Policy&)>& change)
{
    auto policy = m_context.status().policy;
    change(policy);
    m_context.request(QStringLiteral("setPolicy"), {{"policy", toJson(policy)}}, this,
                      [this](const Result<QJsonValue>& reply) {
                          if (!reply) {
                              showError(this, reply.error());
                              update(); // The previous values.
                          }
                      });
}

void RulesPage::update()
{
    const auto& status = m_context.status();
    const auto& policy = status.policy;
    m_state->setText(
        policy.firewallEnabled
            ? tr("The firewall is active.")
            : tr("The firewall is not active. The rules are ready, but they have no effect."));
    m_toggle->setText(policy.firewallEnabled ? tr("Disable") : tr("Activate"));
    setPrimary(m_toggle, !policy.firewallEnabled);
    m_in->setCurrentIndex(m_in->findData(static_cast<int>(policy.defaultIn)));
    m_out->setCurrentIndex(m_out->findData(static_cast<int>(policy.defaultOut)));
    m_mode->setCurrentIndex(m_mode->findData(static_cast<int>(policy.mode)));
    m_ping->setChecked(policy.allowPing);
    m_discovery->setChecked(policy.allowDiscovery);

    const QString shown =
        QString::fromUtf8(QJsonDocument(toJsonArray(status.backends)).toJson()) + status.installing;
    if (shown == m_enginesShown) {
        return;
    }
    m_enginesShown = shown;
    clearLayout(m_engines);
    for (const auto& engine : status.backends) {
        auto* row = new QWidget;
        auto* layout = new QHBoxLayout(row);
        layout->setContentsMargins(0, 0, 0, 0);
        auto* choice = new QRadioButton;
        choice->setObjectName(QStringLiteral("engine-") + engine.id);
        choice->setAccessibleName(Texts::backend(engine.id));
        choice->setAutoExclusive(false);
        choice->setChecked(engine.selected);
        choice->setEnabled((engine.available || engine.installable) && status.installing.isEmpty());
        connect(choice, &QRadioButton::clicked, this,
                [this, choice, id = engine.id, selected = engine.selected] {
                    choice->setChecked(selected); // Until the service confirms.
                    if (!selected) {
                        selectEngine(id);
                    }
                });
        layout->addWidget(choice, 0, Qt::AlignTop);
        auto* texts = new QVBoxLayout;
        texts->setSpacing(2);
        QStringList marks;
        if (engine.recommended) {
            marks.append(tr("recommended here"));
        }
        if (engine.activeElsewhere) {
            marks.append(tr("already active"));
        }
        marks.append(status.installing == engine.id ? tr("installing…")
                     : engine.available             ? tr("installed")
                     : engine.installable           ? tr("installed when you choose it")
                                                    : tr("not available"));
        texts->addWidget(textLabel(QStringLiteral("%1 (%2)").arg(
            Texts::backend(engine.id), marks.join(QStringLiteral(", ")))));
        texts->addWidget(mutedLabel(
            Texts::backendDescription(engine.id) +
            (engine.problem == QLatin1String("not-built")
                 ? QLatin1Char('\n') +
                       Texts::error(QStringLiteral("The eBPF engine was not built. Install clang "
                                                   "and libbpf, then install the program again."))
                 : QString())));
        layout->addLayout(texts, 1);
        m_engines->addWidget(row);
    }
}

void RulesPage::selectEngine(const QString& id)
{
    const auto& engines = m_context.status().backends;
    const auto engine = std::ranges::find(engines, id, &BackendInfo::id);
    if (engine != engines.end() && !engine->available &&
        QMessageBox::question(this, tr("Install %1").arg(Texts::backend(id)),
                              tr("%1 is not installed. Install its package now with the package "
                                 "manager of the system?")
                                  .arg(Texts::backend(id))) != QMessageBox::Yes) {
        return;
    }
    m_context.execute(QStringLiteral("selectBackend"), {{"backend", id}}, this);
}

void RulesPage::addRule()
{
    RuleDialog dialog(m_lists->currentWidget() == m_refused ? RuleAction::Block : RuleAction::Allow,
                      this);
    while (dialog.exec() == QDialog::Accepted) {
        const auto rule = normalizeRule(dialog.rule());
        if (!rule) {
            showError(this, rule.error());
            continue; // The entries are kept.
        }
        m_context.execute(QStringLiteral("addRule"), toJson(*rule), this,
                          [this](const auto&) { load(); });
        return;
    }
}

void RulesPage::load()
{
    m_context.request(QStringLiteral("rules"), {}, this, [this](const Result<QJsonValue>& reply) {
        if (!reply) {
            return;
        }
        m_rules = listFromJson<FirewallRule>(*reply);
        const auto& colors = Theme::colors();
        QList<Row> allowed, refused;
        for (const auto& rule : std::as_const(m_rules)) {
            const bool in = rule.direction == Direction::In;
            const QString remote = in ? rule.source : rule.destination;
            const QString validity = rule.expires.isValid()
                                         ? tr("Until %1").arg(timeText(rule.expires))
                                         : Texts::lifetime(rule.lifetime);
            (rule.action == RuleAction::Allow ? allowed : refused)
                .append({rule.id,
                         {{Texts::direction(rule.direction), Texts::directionIcon(rule.direction),
                           colors.muted},
                          {remote.isEmpty() ? tr("Any") : remote},
                          {Texts::protocol(rule.protocol)},
                          {rule.destinationPort.isEmpty() ? tr("Any") : rule.destinationPort},
                          {validity, {}, {}, rule.expires},
                          {Texts::origin(rule.origin)},
                          {rule.enabled ? tr("Enabled") : tr("Disabled"),
                           rule.enabled ? QStringLiteral("check") : QStringLiteral("dash"),
                           rule.enabled ? colors.success : colors.muted},
                          {rule.comment}}});
        }
        m_allowed->setRows(allowed);
        m_refused->setRows(refused);
    });
}

} // namespace netguard
