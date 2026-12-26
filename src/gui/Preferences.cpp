#include "gui/Preferences.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QSettings>
#include <QStandardPaths>

namespace netguard {

Preferences Preferences::load()
{
    const QSettings settings;
    Preferences preferences;
    preferences.closeToTray =
        settings.value(QStringLiteral("closeToTray"), preferences.closeToTray).toBool();
    preferences.notifications =
        settings.value(QStringLiteral("notifications"), preferences.notifications).toBool();
    preferences.language =
        settings.value(QStringLiteral("language"), preferences.language).toString();
    preferences.askAboutFlows = settings.value(QStringLiteral("askAboutFlows"), true).toBool();
    return preferences;
}

void Preferences::save() const
{
    QSettings settings;
    settings.setValue(QStringLiteral("closeToTray"), closeToTray);
    settings.setValue(QStringLiteral("notifications"), notifications);
    settings.setValue(QStringLiteral("language"), language);
    settings.setValue(QStringLiteral("askAboutFlows"), askAboutFlows);
}

QString Autostart::filePath()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) +
           QStringLiteral("/autostart/networkguard-manager.desktop");
}

bool Autostart::isEnabled()
{
    return QFile::exists(filePath());
}

Status Autostart::setEnabled(bool enabled, const QString& program)
{
    if (!enabled) {
        QFile file(filePath());
        if (file.exists() && !file.remove()) {
            return fail(ErrorCode::Io, QStringLiteral("Cannot delete the autostart entry."),
                        file.errorString());
        }
        return {};
    }
    // Quoting rules of the Desktop Entry specification for the Exec key.
    QString quoted = program;
    for (const char special : {'\\', '"', '`', '$'}) {
        quoted.replace(QLatin1Char(special), QStringLiteral("\\\\") + QLatin1Char(special));
    }
    quoted.replace(QLatin1Char('%'), QStringLiteral("%%"));
    const QByteArray content =
        QStringLiteral("[Desktop Entry]\n"
                       "Type=Application\n"
                       "Name=NetworkGuard Manager\n"
                       "Comment=Firewall and network monitoring (tray icon)\n"
                       "Exec=\"%1\" --tray\n"
                       "Icon=networkguard-manager\n"
                       "Terminal=false\n"
                       "X-GNOME-Autostart-enabled=true\n")
            .arg(quoted)
            .toUtf8();
    QSaveFile file(filePath());
    if (!QDir().mkpath(QFileInfo(filePath()).absolutePath()) || !file.open(QIODevice::WriteOnly) ||
        file.write(content) != content.size() || !file.commit()) {
        return fail(ErrorCode::Io, QStringLiteral("Cannot write the autostart entry."),
                    file.errorString());
    }
    return {};
}

} // namespace netguard
