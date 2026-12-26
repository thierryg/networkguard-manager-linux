#include "gui/MainWindow.h"

#include "gui/Theme.h"
#include "gui/dialogs/AboutDialog.h"
#include "gui/dialogs/FirewallDialog.h"
#include "gui/dialogs/FlowDialog.h"
#include "gui/pages/ComputerPage.h"
#include "gui/pages/DashboardPage.h"
#include "gui/pages/HistoryPage.h"
#include "gui/pages/KnockPage.h"
#include "gui/pages/PortsPage.h"
#include "gui/pages/RulesPage.h"
#include "gui/pages/SettingsPage.h"
#include "gui/pages/ThreatsPage.h"
#include "gui/pages/TrafficPage.h"
#include "gui/widgets/Widgets.h"

#include <QCloseEvent>
#include <QCoreApplication>
#include <QFile>
#include <QListWidget>
#include <QMessageBox>
#include <QProcess>
#include <QSettings>
#include <QShortcut>
#include <QStackedWidget>
#include <QTimer>

namespace netguard {

using namespace std::chrono_literals;

MainWindow::MainWindow(AppContext& context, QWidget* parent)
    : QMainWindow(parent), m_context(context)
{
    setWindowTitle(tr("NetworkGuard Manager"));
    setMinimumSize(460, 420);
    auto* central = new QWidget;
    central->setObjectName(QStringLiteral("page"));
    auto* columns = new QHBoxLayout(central);
    columns->setContentsMargins(0, 0, 0, 0);
    columns->setSpacing(0);
    m_sidebar = createSidebar();
    columns->addWidget(m_sidebar);
    auto* main = new QVBoxLayout;
    main->setSpacing(0);
    main->addWidget(createBanner());
    main->addWidget(createConfirmation());
    m_stack = new QStackedWidget;
    main->addWidget(m_stack, 1);
    m_message = mutedLabel({});
    m_message->setContentsMargins(18, 8, 18, 8);
    m_message->hide();
    main->addWidget(m_message);
    columns->addLayout(main, 1);
    setCentralWidget(central);

    auto* dashboard = new DashboardPage(context);
    auto* traffic = new TrafficPage(context);
    auto* rules = new RulesPage(context);
    auto* settings = new SettingsPage(context);
    addPage(QStringLiteral("dashboard"), tr("Dashboard"), dashboard);
    addPage(QStringLiteral("traffic"), tr("Traffic"), traffic);
    addPage(QStringLiteral("ports"), tr("Ports"), new PortsPage(context));
    addPage(QStringLiteral("rules"), tr("Rules"), rules);
    addPage(QStringLiteral("threats"), tr("Threats"), new ThreatsPage(context));
    addPage(QStringLiteral("knocking"), tr("Port knocking"), new KnockPage(context));
    addPage(QStringLiteral("computer"), tr("Computer"), new ComputerPage(context));
    addPage(QStringLiteral("history"), tr("History"), new HistoryPage(context));
    addPage(QStringLiteral("settings"), tr("Settings"), settings);
    connect(m_navigation, &QListWidget::currentRowChanged, m_stack,
            &QStackedWidget::setCurrentIndex);
    connect(dashboard, &DashboardPage::flowRequested, this, &MainWindow::openFlow);
    connect(dashboard, &DashboardPage::pageRequested, this, &MainWindow::showPage);
    connect(dashboard, &DashboardPage::firewallRequested, this, &MainWindow::toggleFirewall);
    connect(traffic, &TrafficPage::flowRequested, this, &MainWindow::openFlow);
    connect(rules, &RulesPage::firewallRequested, this, &MainWindow::toggleFirewall);
    connect(settings, &SettingsPage::messageRequested, this, &MainWindow::showMessage);
    connect(settings, &SettingsPage::themeChanged, this, &MainWindow::themeChanged);
    connect(settings, &SettingsPage::languageChanged, this, &MainWindow::languageChanged);
    connect(settings, &SettingsPage::preferencesChanged, this, &MainWindow::preferencesChanged);
    connect(&context, &AppContext::availabilityChanged, this, &MainWindow::updateBanner);
    connect(&context, &AppContext::statusChanged, this, &MainWindow::updateBanner);
    connect(new QShortcut(QKeySequence::Quit, this), &QShortcut::activated, qApp,
            &QCoreApplication::quit);

    m_navigation->setCurrentRow(0);
    updateBanner();
    if (!restoreGeometry(QSettings().value(QStringLiteral("geometry")).toByteArray())) {
        resize(1240, 820);
    }
}

MainWindow::~MainWindow() = default;

QWidget* MainWindow::createSidebar()
{
    auto* sidebar = new QFrame;
    sidebar->setObjectName(QStringLiteral("sidebar"));
    auto* layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(0, 16, 0, 12);
    layout->setSpacing(12);
    m_brand = new QLabel(QStringLiteral("NetworkGuard Manager"));
    m_brand->setObjectName(QStringLiteral("cardTitle"));
    m_brand->setContentsMargins(20, 0, 0, 0);
    layout->addWidget(m_brand);
    m_navigation = new QListWidget;
    m_navigation->setIconSize({20, 20});
    m_navigation->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_navigation->setAccessibleName(tr("Navigation"));
    layout->addWidget(m_navigation, 1);
    m_about =
        iconButton(QStringLiteral("about"), tr("About"), tr("Version, license and project page"));
    m_about->setObjectName(QStringLiteral("aboutButton"));
    m_about->setIconSize({20, 20});
    connect(m_about, &QToolButton::clicked, this, &MainWindow::openAbout);
    auto* row = new QHBoxLayout;
    row->setContentsMargins(12, 0, 8, 0);
    row->addWidget(m_about);
    row->addStretch();
    layout->addLayout(row);
    return sidebar;
}

QWidget* MainWindow::createBanner()
{
    m_banner = new QWidget;
    auto* outer = new QVBoxLayout(m_banner);
    outer->setContentsMargins(18, 12, 18, 12);
    auto* frame = new QFrame;
    frame->setObjectName(QStringLiteral("banner"));
    auto* layout = new QHBoxLayout(frame);
    layout->setContentsMargins(14, 8, 8, 8);
    layout->addWidget(textLabel(tr("The service is not running: the traffic is not observed, and "
                                   "nothing can be changed.")),
                      1);
    m_bannerAction = primaryButton(tr("Start the service"));
    connect(m_bannerAction, &QPushButton::clicked, this, &MainWindow::startService);
    layout->addWidget(m_bannerAction);
    outer->addWidget(frame);
    return m_banner;
}

void MainWindow::addPage(const QString& id, const QString& title, QWidget* page)
{
    m_ids.append(id);
    m_titles.append(title);
    auto* item = new QListWidgetItem(Theme::icon(id), title, m_navigation);
    item->setToolTip(title);
    m_stack->addWidget(page);
}

void MainWindow::showPage(const QString& id)
{
    if (const auto index = m_ids.indexOf(id); index >= 0) {
        m_navigation->setCurrentRow(static_cast<int>(index));
    }
}

QString MainWindow::currentPage() const
{
    return m_ids.value(m_stack->currentIndex());
}

QWidget* MainWindow::page(const QString& id) const
{
    return m_stack->widget(static_cast<int>(m_ids.indexOf(id)));
}

QWidget* MainWindow::createConfirmation()
{
    m_confirmation = new QWidget;
    auto* outer = new QVBoxLayout(m_confirmation);
    outer->setContentsMargins(18, 12, 18, 12);
    auto* frame = new QFrame;
    frame->setObjectName(QStringLiteral("banner"));
    auto* layout = new QHBoxLayout(frame);
    layout->setContentsMargins(14, 8, 8, 8);
    m_confirmationText = textLabel({});
    layout->addWidget(m_confirmationText, 1);
    auto* keep = primaryButton(tr("Keep the firewall"));
    keep->setObjectName(QStringLiteral("confirmFirewall"));
    connect(keep, &QPushButton::clicked, this,
            [this] { m_context.execute(QStringLiteral("confirmFirewall"), {}, this); });
    layout->addWidget(keep);
    outer->addWidget(frame);
    return m_confirmation;
}

void MainWindow::openFlow(qint64 id)
{
    if (const auto dialog = m_dialogs.value(id)) {
        dialog->raise();
        dialog->activateWindow();
        return;
    }
    m_context.request(
        QStringLiteral("flow"), {{"id", id}}, this, [this, id](const Result<QJsonValue>& reply) {
            if (!reply) {
                showError(this, reply.error());
                return;
            }
            // Without parent, so that it appears even when the main window is hidden.
            auto* dialog = new FlowDialog(m_context, fromJson<BlockedFlow>(reply->toObject()));
            dialog->setAttribute(Qt::WA_DeleteOnClose);
            dialog->setWindowIcon(windowIcon());
            connect(this, &QObject::destroyed, dialog, &QDialog::close);
            m_dialogs.removeIf([](const auto& item) { return item.value().isNull(); });
            m_dialogs.insert(id, dialog);
            dialog->show();
            dialog->raise();
        });
}

void MainWindow::toggleFirewall()
{
    if (!m_context.status().policy.firewallEnabled) {
        FirewallDialog(m_context, this).exec();
        return;
    }
    QMessageBox box(QMessageBox::Warning, tr("Disable the firewall"),
                    tr("Every service of this computer will be reachable from the network, and the "
                       "blacklist will have no effect. Disable the firewall?"),
                    QMessageBox::Cancel, this);
    auto* disable = box.addButton(tr("Disable the firewall"), QMessageBox::DestructiveRole);
    box.setDefaultButton(QMessageBox::Cancel);
    box.exec();
    if (box.clickedButton() == disable) {
        m_context.execute(QStringLiteral("disableFirewall"), {}, this);
    }
}

void MainWindow::updateBanner()
{
    m_banner->setVisible(!m_context.isAvailable());
    const int seconds = m_context.status().confirmationSeconds;
    m_confirmation->setVisible(m_context.isAvailable() && seconds > 0);
    m_confirmationText->setText(tr("The firewall is active. Verify that your connections still "
                                   "work. Without a confirmation, it is undone in %1 seconds.")
                                    .arg(seconds));
}

void MainWindow::showEvent(QShowEvent* event)
{
    QMainWindow::showEvent(event);
    m_context.setLive(true);
}

void MainWindow::hideEvent(QHideEvent* event)
{
    QMainWindow::hideEvent(event);
    m_context.setLive(false);
}

void MainWindow::startService()
{
    // Both service managers ask for the password through polkit.
    const bool systemd = QFile::exists(QStringLiteral("/run/systemd/system"));
    const QString program = systemd ? QStringLiteral("systemctl") : QStringLiteral("pkexec");
    const QStringList arguments =
        systemd
            ? QStringList{QStringLiteral("start"), QStringLiteral("networkguard-managerd.service")}
            : QStringList{QStringLiteral("rc-service"), QStringLiteral("networkguard-managerd"),
                          QStringLiteral("start")};
    auto* process = new QProcess(this);
    m_bannerAction->setEnabled(false);
    const auto finish = [this, process](const QString& problem) {
        process->deleteLater();
        m_bannerAction->setEnabled(true);
        if (!problem.isEmpty() && !m_context.isAvailable()) {
            showError(this, {ErrorCode::Process, tr("The service could not be started."), problem});
        }
    };
    connect(process, &QProcess::finished, this, [process, finish](int code) {
        finish(code == 0 ? QString()
                         : QString::fromLocal8Bit(process->readAllStandardError()).trimmed());
    });
    connect(process, &QProcess::errorOccurred, this,
            [process, finish](QProcess::ProcessError error) {
                if (error == QProcess::FailedToStart) {
                    finish(process->errorString());
                }
            });
    process->start(program, arguments);
}

void MainWindow::present()
{
    show();
    setWindowState(windowState() & ~Qt::WindowMinimized);
    raise();
    activateWindow();
}

void MainWindow::openAbout()
{
    AboutDialog(this).exec();
}

void MainWindow::showMessage(const QString& text)
{
    m_message->setText(text);
    m_message->show();
    QTimer::singleShot(8s, m_message, [this, text] {
        if (m_message->text() == text) {
            m_message->hide();
        }
    });
}

void MainWindow::setCompact(bool compact)
{
    m_sidebar->setFixedWidth(compact ? 60 : 210);
    m_brand->setVisible(!compact);
    m_about->setToolButtonStyle(compact ? Qt::ToolButtonIconOnly : Qt::ToolButtonTextBesideIcon);
    for (int i = 0; i < m_navigation->count(); ++i) {
        m_navigation->item(i)->setText(compact ? QString() : m_titles.at(i));
    }
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    setCompact(event->size().width() < 900);
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    QSettings().setValue(QStringLiteral("geometry"), saveGeometry());
    if (m_hideOnClose) {
        hide();
        event->ignore();
        return;
    }
    event->accept();
    QCoreApplication::quit();
}

} // namespace netguard
