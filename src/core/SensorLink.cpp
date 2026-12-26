#include "core/SensorLink.h"

#include <QJsonDocument>

namespace netguard {

namespace {
/// A longer line does not come from a correct sensor.
constexpr qint64 kMaximumLine = 1024 * 1024;

QByteArray line(const QJsonObject& json)
{
    return QJsonDocument(json).toJson(QJsonDocument::Compact) + '\n';
}
} // namespace

ProcessSensorLink::ProcessSensorLink(QString program, QString catalog, QObject* parent)
    : ISensorLink(parent), m_program(std::move(program)), m_catalog(std::move(catalog))
{
    m_retry.setSingleShot(true);
    connect(&m_retry, &QTimer::timeout, this, &ProcessSensorLink::launch);
}

ProcessSensorLink::~ProcessSensorLink()
{
    ProcessSensorLink::stop();
}

void ProcessSensorLink::start(const QJsonObject& settings)
{
    m_settings = settings;
    m_wanted = true;
    launch();
}

void ProcessSensorLink::configure(const QJsonObject& settings)
{
    m_settings = settings;
    if (m_process) {
        m_process->write(line(settings));
    }
}

void ProcessSensorLink::restart()
{
    if (m_wanted) {
        stop();
        m_wanted = true;
        m_failures = 0;
        launch();
    }
}

void ProcessSensorLink::stop()
{
    m_wanted = false;
    m_retry.stop();
    m_ready = false;
    if (m_process) {
        m_process->disconnect(this);
        m_process->closeWriteChannel(); // The sensor stops at the end of its input.
        if (!m_process->waitForFinished(1000)) {
            m_process->kill();
            m_process->waitForFinished(1000);
        }
        m_process.reset();
    }
}

void ProcessSensorLink::launch()
{
    m_process = std::make_unique<QProcess>();
    m_process->setProcessChannelMode(QProcess::ForwardedErrorChannel);
    connect(m_process.get(), &QProcess::readyReadStandardOutput, this, &ProcessSensorLink::read);
    const auto failed = [this] {
        m_ready = false;
        emit stateChanged();
        if (m_wanted && !m_retry.isActive()) {
            m_retry.start(std::min(1000 << std::min(m_failures, 6), 60000));
            ++m_failures;
        }
    };
    connect(m_process.get(), &QProcess::finished, this, failed);
    connect(m_process.get(), &QProcess::errorOccurred, this,
            [failed](QProcess::ProcessError error) {
                if (error == QProcess::FailedToStart) {
                    failed();
                }
            });
    m_process->start(m_program, {QStringLiteral("--catalog"), m_catalog});
    m_process->write(line(m_settings));
}

void ProcessSensorLink::read()
{
    while (m_process && m_process->canReadLine()) {
        const auto message = QJsonDocument::fromJson(m_process->readLine(kMaximumLine)).object();
        if (message[QLatin1String("type")] == QLatin1String("ready")) {
            m_ready = true;
            m_failures = 0;
            emit stateChanged();
        }
        if (!message.isEmpty()) {
            emit messageReceived(message);
        }
    }
    if (m_process && m_process->bytesAvailable() > kMaximumLine) {
        m_process->kill();
    }
}

} // namespace netguard
