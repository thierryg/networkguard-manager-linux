#include "gui/Theme.h"

#include <QApplication>
#include <QStandardPaths>

#include <gmock/gmock.h>

int main(int argc, char* argv[])
{
    qputenv("XDG_CURRENT_DESKTOP", "test");   // The settings of the real desktop are not read.
    QStandardPaths::setTestModeEnabled(true); // Private QSettings files.
    QApplication application(argc, argv);
    QApplication::setOrganizationName(QStringLiteral("networkguard-manager-linux-test"));
    QApplication::setApplicationName(
        QStringLiteral("test-%1").arg(QCoreApplication::applicationPid()));
    QApplication::setQuitOnLastWindowClosed(false);
    netguard::Theme::apply(application, netguard::ThemeMode::Light);
    testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
