#include "client/DbusClient.h"

#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QJsonDocument>

namespace netguard {
namespace {

using namespace std::chrono_literals;

/// Long enough to type a password and to install the package of an engine.
constexpr std::chrono::milliseconds kTimeout = 35min;

} // namespace

DbusClient::DbusClient(const QDBusConnection& connection, QObject* parent)
    : ManagerClient(parent), m_connection(connection),
      m_watcher(QLatin1String(bus::kService), connection, QDBusServiceWatcher::WatchForOwnerChange)
{
    connect(&m_watcher, &QDBusServiceWatcher::serviceRegistered, this,
            [this] { setAvailable(true); });
    connect(&m_watcher, &QDBusServiceWatcher::serviceUnregistered, this,
            [this] { setAvailable(false); });
    const QString service = QLatin1String(bus::kService);
    const QString path = QLatin1String(bus::kPath);
    const QString interface = QLatin1String(bus::kInterface);
    m_connection.connect(service, path, interface, QStringLiteral("Changed"), this,
                         SLOT(onChanged(QString, qlonglong)));
    m_available = m_connection.isConnected() &&
                  m_connection.interface()->isServiceRegistered(service).value();
}

void DbusClient::setAvailable(bool available)
{
    if (m_available != available) {
        m_available = available;
        emit availabilityChanged(available);
    }
}

void DbusClient::onChanged(const QString& topic, qlonglong id)
{
    if (topic == QLatin1String("flow")) {
        emit flowBlocked(id);
    } else if (topic == QLatin1String("attack")) {
        emit attackDetected(id);
    } else if (topic == QLatin1String("event")) {
        emit eventRecorded(id);
    } else {
        emit stateChanged();
    }
}

void DbusClient::request(const QString& name, const QJsonObject& arguments, QObject* context,
                         Reply reply)
{
    auto message =
        QDBusMessage::createMethodCall(QLatin1String(bus::kService), QLatin1String(bus::kPath),
                                       QLatin1String(bus::kInterface), QStringLiteral("Execute"));
    message << name << QString::fromUtf8(QJsonDocument(arguments).toJson(QJsonDocument::Compact));
    message.setInteractiveAuthorizationAllowed(true);
    auto* watcher = new QDBusPendingCallWatcher(
        m_connection.asyncCall(message, static_cast<int>(kTimeout.count())), context);
    connect(
        watcher, &QDBusPendingCallWatcher::finished, context, [watcher, reply = std::move(reply)] {
            watcher->deleteLater();
            const QDBusPendingReply<QString> answer = *watcher;
            if (answer.isError()) {
                const auto error = answer.error();
                if (error.name().startsWith(QLatin1String(bus::kErrorPrefix))) {
                    reply(fail(bus::errorCode(error.name()),
                               error.message().section(QStringLiteral("\n\n"), 0, 0),
                               error.message().section(QStringLiteral("\n\n"), 1)));
                } else {
                    reply(fail(ErrorCode::Unavailable,
                               QStringLiteral("The NetworkGuard Manager service does not answer."),
                               error.message()));
                }
                return;
            }
            // The value is wrapped, because a JSON document needs an object.
            reply(
                QJsonDocument::fromJson(answer.value().toUtf8()).object()[QLatin1String("result")]);
        });
}

} // namespace netguard
