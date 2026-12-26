#include "gui/pages/KnockPage.h"

#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/dialogs/KnockDialog.h"
#include "gui/widgets/Widgets.h"

namespace netguard {

KnockPage::KnockPage(AppContext& context, QWidget* parent) : QWidget(parent), m_context(context)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 20, 24, 24);
    layout->setSpacing(12);
    auto* title = textLabel(tr("Port knocking"));
    title->setObjectName(QStringLiteral("pageTitle"));
    layout->addWidget(title);
    layout->addWidget(mutedLabel(
        tr("A secret sequence of packets opens a port for its sender, or starts a program. "
           "Somebody who observes the network can repeat a sequence. A signed packet has no such "
           "weakness. In both cases, keep the usual authentication of the service.")));
    m_table = new DataTable({{tr("Name"), 160, 0},
                             {tr("Method"), 140, 1},
                             {tr("Steps"), 260, 0},
                             {tr("Action"), 280, 0},
                             {tr("Last use"), 140, 2},
                             {tr("State"), 100, 0}},
                            tr("No sequence. Reading them needs the rights of an administrator."));
    layout->addWidget(m_table, 1);
    auto* row = new QHBoxLayout;
    m_unlock = new QPushButton(tr("Show the sequences"));
    m_unlock->setIcon(Theme::icon(QStringLiteral("lock")));
    connect(m_unlock, &QPushButton::clicked, this, [this] { load(); });
    auto* add = primaryButton(tr("Add a sequence…"));
    connect(add, &QPushButton::clicked, this, [this] { edit({}); });
    auto* change = new QPushButton(tr("Edit…"));
    auto* remove = new QPushButton(tr("Delete"));
    connect(change, &QPushButton::clicked, this, [this] {
        const auto found =
            std::ranges::find(m_sequences, m_table->currentKey().toLongLong(), &KnockSequence::id);
        if (m_table->currentKey().isValid() && found != m_sequences.end()) {
            edit(*found);
        }
    });
    connect(m_table, &DataTable::keyActivated, change, &QPushButton::click);
    connect(remove, &QPushButton::clicked, this, [this] {
        if (const auto key = m_table->currentKey(); key.isValid()) {
            m_context.execute(QStringLiteral("removeKnock"), {{"id", key.toLongLong()}}, this,
                              [this](const auto&) { load(); });
        }
    });
    row->addWidget(m_unlock);
    row->addWidget(add);
    row->addWidget(change);
    row->addWidget(remove);
    row->addStretch();
    layout->addLayout(row);
}

void KnockPage::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    if (m_loaded) {
        load(); // The password is not asked just because the page is opened.
    }
}

void KnockPage::edit(const KnockSequence& sequence)
{
    KnockDialog dialog(sequence, this);
    if (dialog.exec() == QDialog::Accepted) {
        m_context.execute(QStringLiteral("saveKnock"), toJson(dialog.sequence()), this,
                          [this](const auto&) { load(); });
    }
}

void KnockPage::load()
{
    m_context.execute(QStringLiteral("knocks"), {}, this, [this](const QJsonValue& value) {
        m_loaded = true;
        m_unlock->hide();
        m_sequences = listFromJson<KnockSequence>(value);
        const auto& colors = Theme::colors();
        QList<Row> rows;
        for (const auto& s : std::as_const(m_sequences)) {
            QStringList actions;
            if (s.openPort > 0) {
                actions.append(tr("Opens %1 %2 for %3 seconds")
                                   .arg(Texts::protocol(s.openProtocol))
                                   .arg(s.openPort)
                                   .arg(s.openSeconds));
            }
            if (!s.program.isEmpty()) {
                actions.append(tr("Starts %1").arg(s.program));
            }
            rows.append({s.id,
                         {{s.name},
                          {s.signedPacket ? tr("Signed packet") : tr("Sequence")},
                          {s.steps.join(QStringLiteral(" → "))},
                          {actions.join(QStringLiteral(", "))},
                          {timeText(s.lastUsed), {}, {}, s.lastUsed},
                          {s.enabled ? tr("Enabled") : tr("Disabled"),
                           s.enabled ? QStringLiteral("check") : QStringLiteral("dash"),
                           s.enabled ? colors.success : colors.muted}}});
        }
        m_table->setRows(rows);
    });
}

} // namespace netguard
