/// @file ManagerClient.h
/// Access to the service from the user interfaces.
#pragma once

#include "core/Result.h"
#include "core/Types.h"

#include <QObject>

#include <functional>

namespace netguard {

/// Names shared by the service and its clients.
namespace bus {
inline constexpr auto kService = "io.github.thierryg.NetworkGuardManager1";
inline constexpr auto kPath = "/io/github/thierryg/NetworkGuardManager1";
inline constexpr auto kInterface = "io.github.thierryg.NetworkGuardManager1";
inline constexpr auto kErrorPrefix = "io.github.thierryg.NetworkGuardManager1.Error.";

[[nodiscard]] QString errorName(ErrorCode code);
[[nodiscard]] ErrorCode errorCode(const QString& name);
} // namespace bus

/// Port of the user interfaces toward the service. Replies are asynchronous,
/// because the user may have to type a password first.
class ManagerClient : public QObject
{
    Q_OBJECT

public:
    using Reply = std::function<void(const Result<QJsonValue>&)>;

    using QObject::QObject;

    /// Sends a request. `reply` is not called if `context` was destroyed.
    virtual void request(const QString& name, const QJsonObject& arguments, QObject* context,
                         Reply reply) = 0;

    /// True when the service is running.
    [[nodiscard]] virtual bool isAvailable() const = 0;

signals:
    void availabilityChanged(bool available);
    void stateChanged();
    /// A new flow waits for a decision.
    void flowBlocked(qint64 id);
    void attackDetected(qint64 id);
    void eventRecorded(qint64 id);
};

} // namespace netguard
