#include "gui/AppContext.h"

#include "gui/widgets/Widgets.h"

#include <QPointer>

namespace netguard {

using namespace std::chrono_literals;

AppContext::AppContext(ManagerClient& client, QObject* parent) : QObject(parent), m_client(client)
{
    m_delay.setSingleShot(true);
    m_delay.setInterval(60ms);
    connect(&m_delay, &QTimer::timeout, this, &AppContext::load);
    connect(&client, &ManagerClient::availabilityChanged, this, [this](bool available) {
        emit availabilityChanged(available);
        refresh();
    });
    connect(&client, &ManagerClient::stateChanged, this, &AppContext::refresh);
    connect(&client, &ManagerClient::flowBlocked, this, &AppContext::flowBlocked);
    connect(&client, &ManagerClient::attackDetected, this, &AppContext::attackDetected);
    connect(&client, &ManagerClient::eventRecorded, this, &AppContext::eventRecorded);
    m_live.setInterval(1s);
    connect(&m_live, &QTimer::timeout, this, &AppContext::refresh);
}

void AppContext::setLive(bool live)
{
    live ? m_live.start() : m_live.stop();
}

void AppContext::request(const QString& name, const QJsonObject& arguments, QObject* context,
                         Reply reply)
{
    m_client.request(name, arguments, context, std::move(reply));
}

void AppContext::execute(const QString& name, const QJsonObject& arguments, QWidget* parent,
                         std::function<void(const QJsonValue&)> done)
{
    request(name, arguments, parent,
            [parent = QPointer(parent), done = std::move(done)](const Result<QJsonValue>& reply) {
                if (!reply) {
                    showError(parent, reply.error());
                } else if (done) {
                    done(*reply);
                }
            });
}

void AppContext::refresh()
{
    if (isAvailable() && !m_delay.isActive()) {
        m_delay.start();
    }
}

void AppContext::load()
{
    request(QStringLiteral("status"), {}, this, [this](const Result<QJsonValue>& reply) {
        if (!reply) {
            qWarning("%s", qPrintable(reply.error().fullText()));
            return;
        }
        m_status = fromJson<ServiceStatus>(reply->toObject());
        m_loaded = true;
        emit statusChanged();
    });
}

} // namespace netguard
