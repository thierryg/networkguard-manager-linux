/// @file Requests.h
/// Requests that the clients send to the service, with their authorization.
#pragma once

#include "core/ManagerService.h"

#include <functional>
#include <map>

namespace netguard {

/// Rights that a request needs, by increasing sensitivity.
enum class Permission {
    View,      ///< Flows, ports, attacks and state of the computer.
    Decide,    ///< Answer about a flow, start a measure or an update.
    Configure, ///< Rules, settings, port knocking and corrections of the system.
    Disable,   ///< Stop the firewall. The password is asked each time.
};

/// Origin of a request.
struct Caller
{
    QString busName{};
    qint64 pid{0};
    uint uid{0};
};

/// Decides whether a caller has a permission. The answer can come later, for
/// example after the user typed a password.
class IAuthorizer
{
public:
    using Callback = std::function<void(const Status&)>;

    virtual ~IAuthorizer() = default;
    virtual void authorize(const Caller& caller, Permission permission, Callback callback) = 0;
};

/// Grants everything. Used by the tests and the screenshots.
class OpenAuthorizer final : public IAuthorizer
{
public:
    void authorize(const Caller&, Permission, Callback callback) override { callback({}); }
};

/// Executes the requests by name, after the authorization (Command).
class RequestDispatcher
{
public:
    using Reply = std::function<void(const Result<QJsonValue>&)>;

    RequestDispatcher(ManagerService& service, IAuthorizer& authorizer);

    void dispatch(const QString& name, const QJsonObject& arguments, const Caller& caller,
                  Reply reply);
    [[nodiscard]] QStringList names() const;
    [[nodiscard]] Permission permission(const QString& name) const;

private:
    using Handler = std::function<void(const QJsonObject&, const Caller&, const Reply&)>;
    struct Request
    {
        Permission permission;
        Handler handler;
    };
    void add(const char* name, Permission permission, Handler handler);
    void addReaders();
    void addActions();

    ManagerService& m_service;
    IAuthorizer& m_authorizer;
    std::map<QString, Request> m_requests;
};

} // namespace netguard
