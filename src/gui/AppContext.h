/// @file AppContext.h
/// State shared by the windows of the application.
#pragma once

#include "client/ManagerClient.h"
#include "core/ManagerService.h"

#include <QTimer>

namespace netguard {

/// Mediator between the service and the pages. It keeps the latest state.
class AppContext final : public QObject
{
    Q_OBJECT

public:
    using Reply = ManagerClient::Reply;

    explicit AppContext(ManagerClient& client, QObject* parent = nullptr);

    [[nodiscard]] bool isAvailable() const { return m_client.isAvailable(); }
    /// False until the first answer of the service.
    [[nodiscard]] bool isLoaded() const { return m_loaded; }
    [[nodiscard]] const ServiceStatus& status() const { return m_status; }

    void request(const QString& name, const QJsonObject& arguments, QObject* context, Reply reply);
    /// Sends a request and shows its error, if any. `done` is called on success.
    void execute(const QString& name, const QJsonObject& arguments, QWidget* parent,
                 std::function<void(const QJsonValue&)> done = {});
    void refresh();
    /// A page is visible, so the state is read every second for the chart.
    void setLive(bool live);

signals:
    void statusChanged();
    void availabilityChanged(bool available);
    void flowBlocked(qint64 id);
    void attackDetected(qint64 id);
    void eventRecorded(qint64 id);

private:
    void load();

    ManagerClient& m_client;
    ServiceStatus m_status;
    bool m_loaded{false};
    QTimer m_delay; ///< Groups the notifications that arrive together.
    QTimer m_live;
};

} // namespace netguard
