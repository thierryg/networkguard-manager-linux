#include "daemon/BusService.h"

#include <QDBusConnectionInterface>
#include <QDBusError>
#include <QDBusMessage>
#include <QDBusReply>
#include <QJsonDocument>

namespace netguard {
namespace {

QString compact(const QJsonObject& json)
{
    return QString::fromUtf8(QJsonDocument(json).toJson(QJsonDocument::Compact));
}

/// Protects the service against an oversized request.
constexpr qsizetype kMaximumArguments = 4 * 1024 * 1024;

} // namespace

BusService::BusService(ManagerService& service, IAuthorizer& authorizer, QObject* parent)
    : QObject(parent), m_dispatcher(service, authorizer)
{
    // Qt sends this signal on the bus, because the object exports it.
    connect(&service, &ManagerService::stateChanged, this,
            [this] { emit Changed(QStringLiteral("state"), 0); });
    connect(&service, &ManagerService::flowBlocked, this,
            [this](qint64 id) { emit Changed(QStringLiteral("flow"), id); });
    connect(&service, &ManagerService::attackDetected, this,
            [this](qint64 id) { emit Changed(QStringLiteral("attack"), id); });
    connect(&service, &ManagerService::eventRecorded, this,
            [this](qint64 id) { emit Changed(QStringLiteral("event"), id); });
}

Status BusService::publish(QDBusConnection connection)
{
    if (!connection.registerObject(QLatin1String(bus::kPath), this,
                                   QDBusConnection::ExportAllSlots |
                                       QDBusConnection::ExportAllSignals) ||
        !connection.registerService(QLatin1String(bus::kService))) {
        return fail(ErrorCode::Unavailable,
                    QStringLiteral("Cannot use the D-Bus name %1. Another instance may be running.")
                        .arg(QLatin1String(bus::kService)),
                    connection.lastError().message());
    }
    return {};
}

QString BusService::Execute(const QString& request, const QString& arguments)
{
    setDelayedReply(true);
    const auto bus = connection();
    const auto call = message();
    const auto reply = [bus, call](const Result<QJsonValue>& result) {
        if (result) {
            bus.send(call.createReply(compact({{"result", *result}})));
        } else {
            bus.send(call.createErrorReply(bus::errorName(result.error().code),
                                           result.error().fullText()));
        }
    };
    const auto document = QJsonDocument::fromJson(arguments.toUtf8());
    if (arguments.size() > kMaximumArguments || !document.isObject()) {
        reply(fail(ErrorCode::InvalidArgument,
                   QStringLiteral("The arguments must be a JSON object.")));
        return {};
    }
    const QDBusReply<uint> pid = bus.interface()->servicePid(call.service());
    const QDBusReply<uint> uid = bus.interface()->serviceUid(call.service());
    if (!pid.isValid() || !uid.isValid()) {
        // Without this check an unknown caller would look like root.
        reply(fail(ErrorCode::Denied, QStringLiteral("The caller cannot be identified.")));
        return {};
    }
    m_dispatcher.dispatch(request, document.object(), {call.service(), pid.value(), uid.value()},
                          reply);
    return {};
}

} // namespace netguard
