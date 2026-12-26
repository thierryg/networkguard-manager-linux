/// @file PolkitAuthorizer.h
/// Authorization of the clients with polkit.
#pragma once

#include "core/Requests.h"

#include <QDBusConnection>
#include <QObject>

namespace netguard {

/// Asks polkit, which can ask the user for a password. Requests of root are
/// always accepted, so the service also works where polkit is not installed.
class PolkitAuthorizer final : public QObject, public IAuthorizer
{
    Q_OBJECT

public:
    explicit PolkitAuthorizer(const QDBusConnection& connection, QObject* parent = nullptr);

    void authorize(const Caller& caller, Permission permission, Callback callback) override;

    /// Name of the action in data/integration/io.github.thierryg.networkguardmanager.policy.
    [[nodiscard]] static QString actionName(Permission permission);

private:
    QDBusConnection m_connection;
};

/// Accepts only the user who runs the service. Used on a private bus.
class SameUserAuthorizer final : public IAuthorizer
{
public:
    void authorize(const Caller& caller, Permission permission, Callback callback) override;
};

} // namespace netguard
