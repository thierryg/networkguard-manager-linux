#include "gui/pages/HistoryPage.h"

#include "gui/Texts.h"
#include "gui/widgets/Widgets.h"

#include <QLineEdit>

namespace netguard {

HistoryPage::HistoryPage(AppContext& context, QWidget* parent) : QWidget(parent), m_context(context)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 20, 24, 24);
    layout->setSpacing(12);
    auto* title = textLabel(tr("History"));
    title->setObjectName(QStringLiteral("pageTitle"));
    layout->addWidget(title);
    layout->addWidget(mutedLabel(tr("Every change of the protection, with its author.")));
    auto* search = new QLineEdit;
    search->setPlaceholderText(tr("Search"));
    search->setClearButtonEnabled(true);
    search->setMaximumWidth(320);
    layout->addWidget(search);
    m_table = new DataTable({{tr("Time"), 150, 0},
                             {tr("Event"), 330, 0},
                             {tr("Subject"), 330, 0},
                             {tr("Author"), 120, 1},
                             {tr("Details"), 300, 2}},
                            tr("Nothing happened yet."));
    connect(search, &QLineEdit::textChanged, m_table, &DataTable::setFilter);
    layout->addWidget(m_table, 1);
    m_more = new QPushButton(tr("Older events"));
    connect(m_more, &QPushButton::clicked, this, [this] { load(true); });
    layout->addWidget(m_more, 0, Qt::AlignLeft);
    connect(&context, &AppContext::eventRecorded, this, [this] {
        if (isVisible() && m_events.size() <= 200) {
            load(false);
        }
    });
}

void HistoryPage::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    load(false);
}

void HistoryPage::load(bool more)
{
    const QJsonObject arguments{{"limit", 200},
                                {"before", more && !m_events.isEmpty() ? m_events.last().id : 0}};
    m_context.request(
        QStringLiteral("events"), arguments, this, [this, more](const Result<QJsonValue>& reply) {
            if (!reply) {
                return;
            }
            const auto page = listFromJson<Event>(*reply);
            m_events = more ? m_events + page : page;
            m_more->setVisible(page.size() == 200);
            QList<Row> rows;
            for (const auto& e : std::as_const(m_events)) {
                QString subject = e.subject;
                if (e.kind.startsWith(QLatin1String("fix."))) {
                    subject = Texts::fixDescription(e.subject);
                } else if (e.kind.startsWith(QLatin1String("firewall."))) {
                    subject = Texts::backend(e.subject);
                }
                rows.append(
                    {e.id,
                     {{timeText(e.time), {}, {}, e.time},
                      {Texts::event(e.kind), Texts::icon(e.severity), Texts::color(e.severity)},
                      {subject},
                      {e.user.isEmpty() ? tr("Service") : e.user},
                      {QString(e.details).replace(QLatin1Char('\n'), QLatin1Char(' ')),
                       {},
                       {},
                       {},
                       e.details}}});
            }
            m_table->setRows(rows);
        });
}

} // namespace netguard
