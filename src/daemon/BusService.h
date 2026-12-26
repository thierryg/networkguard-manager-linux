/// @file BusService.h
/// D-Bus adapter of the service.
#pragma once

#include "client/ManagerClient.h"
#include "core/Requests.h"

#include <QDBusConnection>
#include <QDBusContext>
#include <QObject>

namespace netguard {

/// Object published on the bus. docs/dbus-api.md describes the requests.
class BusService final : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "io.github.thierryg.NetworkGuardManager1")

public:
    BusService(ManagerService& service, IAuthorizer& authorizer, QObject* parent = nullptr);

    /// Publishes the object, then takes the name of the service.
    [[nodiscard]] Status publish(QDBusConnection connection);

public slots:
    /// Executes a request. The arguments and the result are JSON objects.
    QString Execute(const QString& request, const QString& arguments);

signals:
    /// Something changed: "state", "flow", "attack" or "event", with its number. The
    /// signals reach every user of the computer, so the content needs a request.
    void Changed(const QString& topic, qlonglong id);

private:
    RequestDispatcher m_dispatcher;
};

} // namespace netguard
