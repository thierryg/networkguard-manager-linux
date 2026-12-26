/// @file TrafficPage.h
#pragma once

#include "gui/AppContext.h"
#include "gui/widgets/DataTable.h"

class QCheckBox;
class QLineEdit;
class QPushButton;
class QTabWidget;
class QVBoxLayout;

namespace netguard {

/// Refused flows, connections in progress and access log.
class TrafficPage final : public QWidget
{
    Q_OBJECT

public:
    explicit TrafficPage(AppContext& context, QWidget* parent = nullptr);

    enum Tab { Blocked, Connections, Accesses };
    void showTab(Tab tab);

signals:
    void flowRequested(qint64 id);

protected:
    void showEvent(QShowEvent* event) override;

private:
    [[nodiscard]] QWidget* createBlocked();
    [[nodiscard]] QWidget* createConnections();
    [[nodiscard]] QWidget* createAccesses();
    void load();
    void loadAccesses(bool more);
    void exportAccesses();

    QTabWidget* m_tabs{nullptr};
    QLineEdit* m_search{nullptr};
    DataTable *m_blocked{nullptr}, *m_connections{nullptr}, *m_accesses{nullptr};
    class QComboBox *m_direction{nullptr}, *m_verdict{nullptr};
    QPushButton* m_more{nullptr};
    QList<Access> m_loaded;
    QTimer m_timer;
    AppContext& m_context;
};

} // namespace netguard
