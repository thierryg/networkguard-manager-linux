/// @file SensorLink.h
/// Connection of the service with the process that decodes the packets.
#pragma once

#include "core/Types.h"

#include <QObject>
#include <QProcess>
#include <QTimer>

namespace netguard {

/// Source of the messages described in docs/architecture.md (Port).
class ISensorLink : public QObject
{
    Q_OBJECT

public:
    using QObject::QObject;
    virtual void start(const QJsonObject& settings) = 0;
    virtual void configure(const QJsonObject& settings) = 0;
    /// Starts again, for example to read the events of another engine.
    virtual void restart() = 0;
    virtual void stop() = 0;
    [[nodiscard]] virtual bool isReady() const = 0;

signals:
    void messageReceived(const QJsonObject& message);
    void stateChanged();
};

/// Child process. It starts again after a failure, with an increasing delay.
class ProcessSensorLink final : public ISensorLink
{
    Q_OBJECT

public:
    ProcessSensorLink(QString program, QString catalog, QObject* parent = nullptr);
    ~ProcessSensorLink() override;
    void start(const QJsonObject& settings) override;
    void configure(const QJsonObject& settings) override;
    void restart() override;
    void stop() override;
    [[nodiscard]] bool isReady() const override { return m_ready; }

private:
    void launch();
    void read();

    QString m_program;
    QString m_catalog;
    QJsonObject m_settings;
    std::unique_ptr<QProcess> m_process;
    QTimer m_retry;
    int m_failures{0};
    bool m_ready{false};
    bool m_wanted{false};
};

} // namespace netguard
