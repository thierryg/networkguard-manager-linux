#include "gui/pages/TrafficPage.h"

#include "core/AccessLog.h"
#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/pages/FlowRows.h"
#include "gui/widgets/Widgets.h"

#include <QFileDialog>
#include <QLineEdit>
#include <QSaveFile>
#include <QTabWidget>

namespace netguard {

using namespace std::chrono_literals;

TrafficPage::TrafficPage(AppContext& context, QWidget* parent) : QWidget(parent), m_context(context)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 20, 24, 24);
    layout->setSpacing(12);
    auto* title = textLabel(tr("Traffic"));
    title->setObjectName(QStringLiteral("pageTitle"));
    layout->addWidget(title);
    layout->addWidget(mutedLabel(tr("What enters and leaves this computer, accepted or refused.")));
    m_search = new QLineEdit;
    m_search->setPlaceholderText(tr("Search an address, a port or a program"));
    m_search->setClearButtonEnabled(true);
    m_search->setMaximumWidth(420);
    layout->addWidget(m_search);
    m_tabs = new QTabWidget;
    m_tabs->addTab(createBlocked(), tr("Blocked flows"));
    m_tabs->addTab(createConnections(), tr("Connections in progress"));
    m_tabs->addTab(createAccesses(), tr("Access log"));
    layout->addWidget(m_tabs, 1);
    m_timer.setInterval(3s);
    connect(&m_timer, &QTimer::timeout, this, [this] { isVisible() ? load() : m_timer.stop(); });
    connect(m_tabs, &QTabWidget::currentChanged, this, &TrafficPage::load);
    connect(m_search, &QLineEdit::textChanged, this, [this](const QString& text) {
        m_blocked->setFilter(text);
        m_connections->setFilter(text);
        if (m_tabs->currentIndex() == Accesses) {
            loadAccesses(false); // The whole history is searched by the service.
        }
    });
}

QWidget* TrafficPage::createBlocked()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 12, 0, 0);
    m_blocked = createFlowTable();
    layout->addWidget(m_blocked, 1);
    connect(m_blocked, &DataTable::keyActivated, this,
            [this](const QVariant& key) { emit flowRequested(key.toLongLong()); });
    auto* row = new QHBoxLayout;
    auto* examine = primaryButton(tr("Decide or examine…"));
    connect(examine, &QPushButton::clicked, this, [this] {
        if (const auto key = m_blocked->currentKey(); key.isValid()) {
            emit flowRequested(key.toLongLong());
        }
    });
    auto* clear = new QPushButton(tr("Clear the list"));
    clear->setToolTip(tr("The rules that you created are kept"));
    connect(clear, &QPushButton::clicked, this, [this] {
        m_context.execute(QStringLiteral("clearBlocked"), {}, this,
                          [this](const auto&) { load(); });
    });
    row->addWidget(examine);
    row->addWidget(clear);
    row->addStretch();
    layout->addLayout(row);
    return page;
}

QWidget* TrafficPage::createConnections()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 12, 0, 0);
    m_connections = new DataTable({{tr("Direction"), 110, 0},
                                   {tr("Protocol"), 90, 1},
                                   {tr("Remote computer"), 230, 0},
                                   {tr("Service"), 130, 0},
                                   {tr("Program"), 150, 0},
                                   {tr("Account"), 110, 2},
                                   {tr("Local address"), 200, 3},
                                   {tr("State"), 100, 1}},
                                  tr("No connection."));
    layout->addWidget(m_connections, 1);
    return page;
}

QWidget* TrafficPage::createAccesses()
{
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 12, 0, 0);
    auto* filters = new QHBoxLayout;
    m_direction = new CalmComboBox;
    m_direction->addItem(tr("Both directions"), QString());
    m_direction->addItem(tr("Incoming"), QStringLiteral("in"));
    m_direction->addItem(tr("Outgoing"), QStringLiteral("out"));
    m_verdict = new CalmComboBox;
    m_verdict->addItem(tr("Accepted and blocked"), QString());
    m_verdict->addItem(tr("Accepted"), QStringLiteral("accepted"));
    m_verdict->addItem(tr("Blocked"), QStringLiteral("blocked"));
    for (auto* box : {m_direction, m_verdict}) {
        filters->addWidget(box);
        connect(box, &QComboBox::activated, this, [this] { loadAccesses(false); });
    }
    filters->addStretch();
    auto* save = iconButton(QStringLiteral("export"), tr("Export…"),
                            tr("Save the displayed lines in a text file"));
    connect(save, &QToolButton::clicked, this, &TrafficPage::exportAccesses);
    filters->addWidget(save);
    layout->addLayout(filters);
    m_accesses = new DataTable({{tr("Time"), 150, 0},
                                {tr("Direction"), 110, 0},
                                {tr("Result"), 110, 0},
                                {tr("Protocol"), 90, 1},
                                {tr("Source"), 210, 0},
                                {tr("Destination"), 210, 0},
                                {tr("Program"), 130, 2},
                                {tr("Account"), 100, 3}},
                               tr("No access recorded yet."));
    layout->addWidget(m_accesses, 1);
    m_more = new QPushButton(tr("Older accesses"));
    connect(m_more, &QPushButton::clicked, this, [this] { loadAccesses(true); });
    layout->addWidget(m_more, 0, Qt::AlignLeft);
    return page;
}

void TrafficPage::showTab(Tab tab)
{
    m_tabs->setCurrentIndex(tab);
}

void TrafficPage::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    m_timer.start();
    load();
}

void TrafficPage::load()
{
    const auto fill = [this](const char* request, auto convert) {
        m_context.request(QLatin1String(request), {{"limit", 1000}}, this,
                          [convert](const Result<QJsonValue>& reply) {
                              if (reply) {
                                  convert(*reply);
                              }
                          });
    };
    switch (m_tabs->currentIndex()) {
    case Blocked:
        fill("blocked", [this](const QJsonValue& value) {
            m_blocked->setRows(flowRows(listFromJson<BlockedFlow>(value)));
        });
        break;
    case Connections:
        fill("connections", [this](const QJsonValue& value) {
            QList<Row> rows;
            for (const auto& c : listFromJson<Connection>(value)) {
                const bool out = c.direction == Direction::Out;
                const QString remote = out ? c.ends.destination : c.ends.source;
                const QString local =
                    out ? endpointText(c.ends.source, c.ends.sourcePort)
                        : endpointText(c.ends.destination, c.ends.destinationPort);
                rows.append({local + remote +
                                 QString::number(out ? c.ends.destinationPort : c.ends.sourcePort),
                             {{Texts::direction(c.direction), Texts::directionIcon(c.direction),
                               Theme::colors().muted},
                              {Texts::protocol(c.ends.protocol)},
                              {remote},
                              {serviceText(c.ends)},
                              {c.process.name, {}, {}, {}, c.process.path},
                              {c.process.user},
                              {local},
                              {Texts::connectionState(c.state)}}});
            }
            m_connections->setRows(rows);
        });
        break;
    default:
        if (m_loaded.size() <= 200) { // Not while the user reads older lines.
            loadAccesses(false);
        }
    }
}

void TrafficPage::loadAccesses(bool more)
{
    AccessFilter filter;
    filter.direction = m_direction->currentData().toString();
    filter.verdict = m_verdict->currentData().toString();
    filter.search = m_search->text();
    filter.before = more && !m_loaded.isEmpty() ? m_loaded.last().id : 0;
    m_context.request(
        QStringLiteral("accesses"), toJson(filter), this,
        [this, more, limit = filter.limit](const Result<QJsonValue>& reply) {
            if (!reply) {
                return;
            }
            const auto page = listFromJson<Access>(*reply);
            m_loaded = more ? m_loaded + page : page;
            m_more->setVisible(page.size() == limit);
            const auto& colors = Theme::colors();
            QList<Row> rows;
            for (const auto& a : m_loaded) {
                rows.append({a.id,
                             {{timeText(a.time), {}, {}, a.time},
                              {Texts::direction(a.direction), Texts::directionIcon(a.direction),
                               colors.muted},
                              {a.accepted ? tr("Accepted") : tr("Blocked"),
                               a.accepted ? QStringLiteral("check") : QStringLiteral("blocked"),
                               a.accepted ? colors.success : colors.error},
                              {Texts::protocol(a.ends.protocol)},
                              {endpointText(a.ends.source, a.ends.sourcePort)},
                              {endpointText(a.ends.destination, a.ends.destinationPort)},
                              {a.process},
                              {a.user}}});
            }
            m_accesses->setRows(rows);
        });
}

void TrafficPage::exportAccesses()
{
    const QString path = QFileDialog::getSaveFileName(this, tr("Export the access log"),
                                                      QStringLiteral("access.log"));
    if (path.isEmpty()) {
        return;
    }
    QSaveFile file(path);
    bool written = file.open(QIODevice::WriteOnly);
    for (const auto& access : std::as_const(m_loaded)) {
        written = written && file.write(AccessLog::format(access).toUtf8()) > 0;
    }
    if (!written || !file.commit()) {
        showError(this, {ErrorCode::Io, tr("The file could not be written."), file.errorString()});
    }
}

} // namespace netguard
