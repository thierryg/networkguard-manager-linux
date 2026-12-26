/// @file DataTable.h
/// Sortable and searchable table, used by every list of the interface.
#pragma once

#include <QAbstractTableModel>
#include <QColor>
#include <QTableView>

class QSortFilterProxyModel;
class QLabel;

namespace netguard {

struct Cell
{
    QString text{};
    QString icon{};
    QColor color{};  ///< Of the icon. The text keeps the usual color.
    QVariant sort{}; ///< Value for the order, when the text is not suitable.
    QString toolTip{};
};
struct Row
{
    QVariant key{}; ///< Identifies the row after a refresh.
    QList<Cell> cells{};
};

struct Column
{
    QString title{};
    int width{120};
    int priority{0}; ///< The columns with the highest numbers disappear first in a narrow window.
};

class DataTable final : public QTableView
{
    Q_OBJECT

public:
    explicit DataTable(const QList<Column>& columns, const QString& emptyText,
                       QWidget* parent = nullptr);

    /// Replaces the content. The selection, the order and the scroll position are kept.
    void setRows(QList<Row> rows);
    [[nodiscard]] int rowCount() const;
    [[nodiscard]] int visibleRowCount() const;
    [[nodiscard]] QVariant currentKey() const;
    void selectKey(const QVariant& key);
    void setFilter(const QString& text);
    /// Height that shows every row, for a table inside a page that scrolls.
    void setFitContent(int maximumRows);

signals:
    void keyActivated(const QVariant& key);
    void selectionChangedByUser();

protected:
    void resizeEvent(QResizeEvent* event) override;
    void changeEvent(QEvent* event) override;

private:
    class Model;
    void adapt();

    QList<Column> m_columns;
    Model* m_model;
    QSortFilterProxyModel* m_proxy;
    QLabel* m_empty;
    QList<int> m_widths; ///< Computed for the current size.
    int m_maximumRows{0};
};

} // namespace netguard
