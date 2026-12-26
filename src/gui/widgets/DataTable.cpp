#include "gui/widgets/DataTable.h"

#include "gui/widgets/Widgets.h"

#include <QEvent>
#include <QHeaderView>
#include <QScrollBar>
#include <QSortFilterProxyModel>

namespace netguard {

namespace {
constexpr int kSortRole = Qt::UserRole;
constexpr int kKeyRole = Qt::UserRole + 1;
constexpr int kSearchRole = Qt::UserRole + 2;
} // namespace

class DataTable::Model final : public QAbstractTableModel
{
public:
    Model(const QList<Column>& columns, QObject* parent)
        : QAbstractTableModel(parent), m_columns(columns)
    {
    }

    void replace(QList<Row> rows)
    {
        beginResetModel();
        m_rows = std::move(rows);
        m_icons.clear();
        endResetModel();
    }
    [[nodiscard]] int rowCount(const QModelIndex& parent = {}) const override
    {
        return parent.isValid() ? 0 : static_cast<int>(m_rows.size());
    }
    [[nodiscard]] int columnCount(const QModelIndex& parent = {}) const override
    {
        return parent.isValid() ? 0 : static_cast<int>(m_columns.size());
    }
    [[nodiscard]] QVariant headerData(int section, Qt::Orientation orientation,
                                      int role) const override
    {
        return orientation == Qt::Horizontal && role == Qt::DisplayRole
                   ? m_columns.at(section).title
                   : QVariant();
    }
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override
    {
        const auto& row = m_rows.at(index.row());
        const Cell cell = row.cells.value(index.column());
        switch (role) {
        case Qt::DisplayRole:
            return cell.text;
        case Qt::ToolTipRole:
            return (cell.toolTip.isEmpty() ? cell.text : cell.toolTip).toHtmlEscaped();
        case Qt::DecorationRole:
            if (!cell.icon.isEmpty()) {
                const QString key = cell.icon + cell.color.name();
                auto it = m_icons.find(key);
                if (it == m_icons.end()) {
                    it = m_icons.insert(key, tintedIcon(cell.icon, cell.color, 16, 2));
                }
                return *it;
            }
            return {};
        case kSortRole:
            return cell.sort.isValid() ? cell.sort : cell.text.toLower();
        case kKeyRole:
            return row.key;
        case kSearchRole: {
            QStringList texts;
            for (const auto& item : row.cells) {
                texts.append(item.text);
            }
            return texts.join(QLatin1Char('\n'));
        }
        default:
            return {};
        }
    }

private:
    QList<Column> m_columns;
    QList<Row> m_rows;
    mutable QHash<QString, QPixmap> m_icons;
};

DataTable::DataTable(const QList<Column>& columns, const QString& emptyText, QWidget* parent)
    : QTableView(parent), m_columns(columns), m_model(new Model(columns, this)),
      m_proxy(new QSortFilterProxyModel(this)), m_empty(mutedLabel(emptyText, this))
{
    m_proxy->setSourceModel(m_model);
    m_proxy->setSortRole(kSortRole);
    m_proxy->setFilterRole(kSearchRole);
    m_proxy->setFilterKeyColumn(0);
    m_proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    setModel(m_proxy);
    setSortingEnabled(true);
    m_proxy->sort(-1); // The order of the service, until the user chooses another one.
    horizontalHeader()->setSortIndicator(-1, Qt::AscendingOrder);
    horizontalHeader()->setHighlightSections(false);
    horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    horizontalHeader()->setStretchLastSection(true);
    verticalHeader()->hide();
    verticalHeader()->setDefaultSectionSize(34);
    setSelectionBehavior(SelectRows);
    setSelectionMode(SingleSelection);
    setEditTriggers(NoEditTriggers);
    setShowGrid(false);
    setWordWrap(false);
    setTabKeyNavigation(false);
    setHorizontalScrollMode(ScrollPerPixel);
    m_empty->setAlignment(Qt::AlignCenter);
    m_empty->setAttribute(Qt::WA_TransparentForMouseEvents);
    for (int i = 0; i < columns.size(); ++i) {
        setColumnWidth(i, columns.at(i).width);
    }
    connect(this, &QTableView::activated, this,
            [this](const QModelIndex& index) { emit keyActivated(index.data(kKeyRole)); });
    connect(this, &QTableView::clicked, this, &DataTable::selectionChangedByUser);
    connect(horizontalHeader(), &QHeaderView::sectionResized, this, [this](int, int, int) {
        m_empty->setGeometry(viewport()->rect().translated(viewport()->pos()));
    });
}

void DataTable::setRows(QList<Row> rows)
{
    const auto key = currentKey();
    const int position = verticalScrollBar()->value();
    m_model->replace(std::move(rows));
    if (key.isValid()) {
        const QSignalBlocker blocker(this);
        selectKey(key);
    }
    verticalScrollBar()->setValue(position);
    adapt();
}

int DataTable::rowCount() const
{
    return m_model->rowCount();
}
int DataTable::visibleRowCount() const
{
    return m_proxy->rowCount();
}

QVariant DataTable::currentKey() const
{
    const auto selected = selectionModel()->selectedRows();
    return selected.isEmpty() ? QVariant() : selected.first().data(kKeyRole);
}

void DataTable::selectKey(const QVariant& key)
{
    for (int row = 0; row < m_proxy->rowCount(); ++row) {
        if (m_proxy->index(row, 0).data(kKeyRole) == key) {
            selectRow(row);
            return;
        }
    }
}

void DataTable::setFilter(const QString& text)
{
    m_proxy->setFilterFixedString(text.trimmed());
    adapt();
}

void DataTable::setFitContent(int maximumRows)
{
    m_maximumRows = maximumRows;
    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    adapt();
}

void DataTable::adapt()
{
    // Each column has a comfortable width and the one that its content needs. A
    // translation can be longer than the English text.
    const auto count = m_columns.size();
    QList<int> needed(count), widths(count);
    const int sample = std::min(m_model->rowCount(), 50);
    int limit = 0;
    for (int i = 0; i < count; ++i) {
        needed[i] = horizontalHeader()->sectionSizeHint(i) + 8;
        for (int row = 0; row < sample; ++row) {
            const auto index = m_model->index(row, i);
            const int icon = index.data(Qt::DecorationRole).isNull() ? 0 : 24;
            needed[i] = std::max(
                needed[i],
                std::min(fontMetrics().horizontalAdvance(index.data().toString()) + icon + 22,
                         m_columns.at(i).width * 13 / 10));
        }
        widths[i] = std::max(needed[i], m_columns.at(i).width);
        limit = std::max(limit, m_columns.at(i).priority);
    }
    // The columns that matter least leave their place when the window is narrow.
    const auto sum = [this, &limit](const QList<int>& values) {
        int total = 0;
        for (int i = 0; i < values.size(); ++i) {
            total += m_columns.at(i).priority <= limit ? values.at(i) : 0;
        }
        return total;
    };
    const int available = viewport()->width();
    while (limit > 0 && sum(needed) > available) {
        --limit;
    }
    if (const int comfort = sum(widths), minimum = sum(needed);
        comfort > available && comfort > minimum) {
        const double share =
            std::max(0.0, static_cast<double>(available - minimum) / (comfort - minimum));
        for (int i = 0; i < count; ++i) {
            widths[i] = needed.at(i) + static_cast<int>((widths.at(i) - needed.at(i)) * share);
        }
    }
    for (int i = 0; i < count; ++i) {
        setColumnHidden(i, m_columns.at(i).priority > limit);
        if (m_widths.value(i) != widths.at(i)) { // Otherwise the choice of the user stays.
            setColumnWidth(i, widths.at(i));
        }
    }
    m_widths = widths;
    if (m_maximumRows > 0) {
        const int shown = std::clamp(visibleRowCount(), 2, m_maximumRows);
        // The other tables of the same tabs have to follow, even when they are hidden.
        setFixedHeight(shown * verticalHeader()->defaultSectionSize() +
                       horizontalHeader()->sizeHint().height() + 6);
    }
    m_empty->setVisible(visibleRowCount() == 0);
    m_empty->setGeometry(viewport()->geometry());
}

void DataTable::resizeEvent(QResizeEvent* event)
{
    QTableView::resizeEvent(event);
    adapt();
}

void DataTable::changeEvent(QEvent* event)
{
    QTableView::changeEvent(event);
    if (event->type() == QEvent::StyleChange) {
        viewport()->update();
    }
}

} // namespace netguard
