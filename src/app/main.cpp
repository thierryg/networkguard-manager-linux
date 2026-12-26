/// @file main.cpp
/// Entry point of the graphical application.
#include "client/DbusClient.h"
#include "gui/AppContext.h"
#include "gui/Languages.h"
#include "gui/MainWindow.h"
#include "gui/Preferences.h"
#include "gui/SingleInstance.h"
#include "gui/Theme.h"
#include "gui/TrayController.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QTimer>

#include <functional>
#include <memory>

#include <unistd.h>

using namespace netguard;

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    QApplication::setApplicationName(QStringLiteral("networkguard-manager"));
    QApplication::setApplicationDisplayName(QStringLiteral("NetworkGuard Manager"));
    QApplication::setOrganizationName(QStringLiteral("networkguard-manager-linux"));
    QApplication::setApplicationVersion(QStringLiteral(NETGUARD_VERSION));
    QApplication::setDesktopFileName(QStringLiteral("networkguard-manager"));
    QApplication::setQuitOnLastWindowClosed(false);

    QCommandLineParser parser;
    parser.setApplicationDescription(
        QStringLiteral("Filters and observes the network traffic of the computer."));
    parser.addHelpOption();
    parser.addVersionOption();
    const QCommandLineOption tray(QStringLiteral("tray"),
                                  QStringLiteral("Start hidden, with an icon in the tray."));
    const QCommandLineOption page(
        QStringLiteral("page"),
        QStringLiteral("Open a page: dashboard, traffic, ports, rules, threats, knocking, "
                       "computer, history or settings."),
        QStringLiteral("name"));
    const QCommandLineOption session(QStringLiteral("session-bus"),
                                     QStringLiteral("Use the session bus (for tests)."));
    parser.addOptions({tray, page, session});
    parser.process(application);

    if (::geteuid() == 0) {
        qWarning("The interface does not need to run as root: the service asks for a password "
                 "when necessary.");
    }
    SingleInstance instance(QStringLiteral("networkguard-manager-linux-%1").arg(::getuid()));
    if (!instance.acquire(!parser.isSet(tray))) {
        return 0;
    }

    Theme::apply(application, Theme::savedMode());
    Languages::apply(Preferences::load().language);
    QApplication::setWindowIcon(
        QIcon(QStringLiteral(":/networkguard-manager/icons/networkguard-manager.svg")));
    DbusClient client(parser.isSet(session) ? QDBusConnection::sessionBus()
                                            : QDBusConnection::systemBus());
    AppContext context(client);
    std::unique_ptr<MainWindow> window;
    std::unique_ptr<TrayController> trayController;

    const auto updateTray = [&] {
        const bool available = QSystemTrayIcon::isSystemTrayAvailable();
        if (available) {
            trayController->showIcon();
        }
        window->setHideOnClose(available && Preferences::load().closeToTray);
        return available;
    };
    // The texts are chosen when a window is created, so another language needs new windows.
    const std::function<void()> createWindows = [&] {
        trayController.reset();
        window = std::make_unique<MainWindow>(context);
        trayController = std::make_unique<TrayController>(context, *window);
        QObject::connect(window.get(), &MainWindow::themeChanged, &application, [&] {
            Theme::apply(application, Theme::savedMode());
            emit context.statusChanged(); // Draws the tinted icons again.
        });
        QObject::connect(window.get(), &MainWindow::preferencesChanged, &application, updateTray);
        QObject::connect(
            window.get(), &MainWindow::languageChanged, &application,
            [&] {
                Languages::apply(Preferences::load().language);
                createWindows();
                updateTray();
                window->showPage(QStringLiteral("settings"));
                window->present();
            },
            Qt::QueuedConnection); // The previous window must not be on the stack.
    };
    createWindows();
    context.refresh();
    QObject::connect(&application, &QGuiApplication::applicationStateChanged, &application,
                     updateTray);
    QObject::connect(&instance, &SingleInstance::activationRequested, &application,
                     [&] { window->present(); });

    if (parser.isSet(page)) {
        window->showPage(parser.value(page));
    }
    if (!parser.isSet(tray)) {
        updateTray();
        window->present();
    } else if (!updateTray()) {
        // At login the tray can appear after this program: wait, then fall back
        // to the window rather than running invisibly.
        auto* retry = new QTimer(&application);
        QObject::connect(retry, &QTimer::timeout, &application, [&, retry, attempts = 0]() mutable {
            if (updateTray()) {
                retry->deleteLater();
            } else if (++attempts >= 30) {
                retry->deleteLater();
                window->showMinimized();
            }
        });
        retry->start(std::chrono::seconds{2});
    }
    return QApplication::exec();
}
