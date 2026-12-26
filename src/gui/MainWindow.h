/// @file MainWindow.h
#pragma once

#include "gui/AppContext.h"

#include <QMainWindow>
#include <QPointer>

class QLabel;
class QListWidget;
class QPushButton;
class QStackedWidget;
class QToolButton;

namespace netguard {

class FlowDialog;

/// Main window: navigation, pages and notices.
class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(AppContext& context, QWidget* parent = nullptr);
    ~MainWindow() override;

    /// Shows a page: dashboard, traffic, ports, rules, threats, knocking,
    /// computer, history or settings.
    void showPage(const QString& id);
    [[nodiscard]] QString currentPage() const;
    [[nodiscard]] QStringList pageIds() const { return m_ids; }
    [[nodiscard]] QWidget* page(const QString& id) const;

    void present();
    /// Set to false to quit when the window closes.
    void setHideOnClose(bool hide) { m_hideOnClose = hide; }

public slots:
    void openAbout();
    /// Opens the question about a refused flow, or its details.
    void openFlow(qint64 id);
    /// Activates the firewall after a dialog, or disables it after a warning.
    void toggleFirewall();
    void showMessage(const QString& text);

signals:
    void themeChanged();
    void languageChanged();
    void preferencesChanged();

protected:
    void resizeEvent(QResizeEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;

private:
    [[nodiscard]] QWidget* createSidebar();
    [[nodiscard]] QWidget* createBanner();
    void addPage(const QString& id, const QString& title, QWidget* page);
    [[nodiscard]] QWidget* createConfirmation();
    void updateBanner();
    void startService();
    void setCompact(bool compact);

    AppContext& m_context;
    QStringList m_ids;
    QStringList m_titles;
    QWidget* m_sidebar{nullptr};
    QLabel* m_brand{nullptr};
    QListWidget* m_navigation{nullptr};
    QToolButton* m_about{nullptr};
    QWidget* m_banner{nullptr};
    QStackedWidget* m_stack{nullptr};
    QPushButton* m_bannerAction{nullptr};
    QLabel* m_message{nullptr};
    QHash<qint64, QPointer<FlowDialog>> m_dialogs;
    QWidget* m_confirmation{nullptr};
    QLabel* m_confirmationText{nullptr};
    bool m_hideOnClose{false};
};

} // namespace netguard
