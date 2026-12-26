/// @file Preferences.h
/// Options of the interface, private to each user.
#pragma once

#include "core/Result.h"

#include <QString>

namespace netguard {

struct Preferences
{
    bool closeToTray{true};
    bool notifications{true};
    QString language{QStringLiteral("en")}; ///< One of Languages.
    bool askAboutFlows{true};               ///< Opens a window for each new blocked flow.

    [[nodiscard]] static Preferences load();
    void save() const;
};

/// Start of the tray icon when the user logs in (XDG autostart).
class Autostart
{
public:
    [[nodiscard]] static QString filePath();
    [[nodiscard]] static bool isEnabled();
    [[nodiscard]] static Status setEnabled(bool enabled, const QString& program);
};

} // namespace netguard
