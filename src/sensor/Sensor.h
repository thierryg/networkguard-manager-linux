/// @file Sensor.h
/// Transforms the packets into messages for the service.
#pragma once

#include "sensor/Detectors.h"
#include "sensor/Sources.h"

namespace netguard {

/// Settings that the service sends on the standard input, as one JSON line.
struct SensorSettings
{
    bool deepInspection{true};
    bool connections{true};
    QStringList knocks{};     ///< "tcp:7000": only these ports are reported.
    QList<int> signedPorts{}; ///< UDP ports of the signed packets.

    static void describe(auto&& v, auto& s)
    {
        v("deepInspection", s.deepInspection);
        v("connections", s.connections);
        v("knocks", s.knocks);
        v("signedPorts", s.signedPorts);
    }
};

/// Reads the sources and writes JSON lines. The size of the output is bounded, even
/// during an attack: similar packets are grouped and the excess is counted.
class Sensor final : public ISourceListener
{
public:
    using Output = std::function<void(const QJsonObject&)>;

    Sensor(SignatureCatalog catalog, Thresholds thresholds, Output output);

    void configure(const SensorSettings& settings);
    /// Sends the groups and the statistics. Called several times per second.
    void tick(qint64 now, quint64 lost);

    void onPacket(const Packet& packet) override;
    void onRefused(const RefusedPacket& refused) override;
    void onConnection(const Endpoints& ends) override;

    void setTime(qint64 now) { m_now = now; }

private:
    Output m_output;
    DetectionEngine m_engine;
    SensorSettings m_settings;
    QSet<QPair<int, int>> m_knocks; ///< Protocol number and port.
    QSet<int> m_signedPorts;
    qint64 m_now{0};
    qint64 m_lastStatistics{0};
    qint64 m_lastBlocked{0};
    QHash<QString, BlockedFlow> m_blocked;
    int m_connections{0}; ///< Sent during this second.
    quint64 m_received{0}, m_sent{0}, m_packets{0}, m_ignored{0};
};

/// Message about a refused packet, with its decoded layers.
[[nodiscard]] BlockedFlow toBlockedFlow(const RefusedPacket& refused);

} // namespace netguard
