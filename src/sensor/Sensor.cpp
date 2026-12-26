#include "sensor/Sensor.h"

namespace netguard {
namespace {

constexpr int kMaximumConnections = 500; ///< Messages per second.
constexpr int kMaximumBlocked = 256;     ///< Different flows in one group.
constexpr qint64 kBlockedPeriod = 500;

int protocolNumber(const QString& name)
{
    return name == QLatin1String("udp") ? 17 : 6;
}

} // namespace

BlockedFlow toBlockedFlow(const RefusedPacket& refused)
{
    const auto& packet = refused.packet;
    BlockedFlow flow;
    flow.direction = packet.outgoing ? Direction::Out : Direction::In;
    flow.ends = packet.endpoints();
    flow.interface = packet.interface;
    flow.dropped = refused.dropped;
    flow.uid = refused.uid;
    flow.ttl = packet.ttl;
    flow.length = packet.wireLength;
    flow.first = flow.last = QDateTime::currentDateTime();
    if (refused.hasHardware) {
        flow.hardware = macText(refused.hardware);
    }
    const auto application = identify(packet);
    flow.application = application.name.isEmpty()
                           ? serviceName(flow.ends.destinationPort, flow.ends.protocol)
                           : application.name;
    flow.osi = packet.arp                    ? 2
               : !application.name.isEmpty() ? application.osi
               : packet.sourcePort > 0       ? 4
                                             : 3;
    if (!packet.outgoing) {
        const auto system = guessSystem(packet);
        flow.system = system.name;
        flow.systemConfidence = system.confidence;
    }
    flow.layers = layersToJson(describe(packet));
    const auto sample = packet.data.first(std::min<std::size_t>(packet.data.size(), 256));
    flow.payload = QString::fromLatin1(QByteArray(reinterpret_cast<const char*>(sample.data()),
                                                  static_cast<qsizetype>(sample.size()))
                                           .toBase64());
    return flow;
}

Sensor::Sensor(SignatureCatalog catalog, Thresholds thresholds, Output output)
    : m_output(std::move(output)),
      m_engine(std::move(catalog), thresholds, [this](const Attack& attack) {
          m_output({{"type", "attack"}, {"attack", toJson(attack)}});
      })
{
}

void Sensor::configure(const SensorSettings& settings)
{
    m_settings = settings;
    m_knocks.clear();
    for (const auto& knock : settings.knocks) {
        m_knocks.insert({protocolNumber(knock.section(QLatin1Char(':'), 0, 0)),
                         knock.section(QLatin1Char(':'), 1).toInt()});
    }
    m_signedPorts = QSet<int>(settings.signedPorts.cbegin(), settings.signedPorts.cend());
}

void Sensor::onPacket(const Packet& packet)
{
    ++m_packets;
    (packet.outgoing ? m_sent : m_received) += static_cast<quint64>(std::max(packet.wireLength, 0));
    if (!packet.outgoing && packet.ip && !packet.isFragment()) {
        const bool first =
            packet.isUdp() || (packet.hasFlags(tcp::Syn) && !packet.hasFlags(tcp::Ack));
        if (first && m_knocks.contains({packet.ipProtocol, packet.destinationPort})) {
            m_output(
                {{"type", "knock"},
                 {"source", packet.source.toString()},
                 {"step", QStringLiteral("%1:%2")
                              .arg(packet.isUdp() ? QStringLiteral("udp") : QStringLiteral("tcp"))
                              .arg(packet.destinationPort)}});
        }
        if (packet.isUdp() && m_signedPorts.contains(packet.destinationPort) &&
            packet.payload.size() <= 256) {
            m_output({{"type", "signed"},
                      {"source", packet.source.toString()},
                      {"port", packet.destinationPort},
                      {"data", QString::fromLatin1(
                                   QByteArray(reinterpret_cast<const char*>(packet.payload.data()),
                                              static_cast<qsizetype>(packet.payload.size()))
                                       .toHex())}});
        }
    }
    if (m_settings.deepInspection || !packet.isTcp() || packet.payload.empty()) {
        m_engine.inspect(packet, m_now);
    }
}

void Sensor::onRefused(const RefusedPacket& refused)
{
    const auto& packet = refused.packet;
    if (!packet.ip) {
        return;
    }
    // The source port changes at each attempt, so it does not separate the flows.
    const QString key = QStringLiteral("%1|%2|%3|%4|%5")
                            .arg(packet.outgoing)
                            .arg(packet.ipProtocol)
                            .arg(packet.source.toString(), packet.destination.toString())
                            .arg(packet.destinationPort);
    if (const auto it = m_blocked.find(key); it != m_blocked.end()) {
        ++it->count;
        it->last = QDateTime::currentDateTime();
    } else if (m_blocked.size() < kMaximumBlocked) {
        m_blocked.insert(key, toBlockedFlow(refused));
    } else {
        ++m_ignored;
    }
}

void Sensor::onConnection(const Endpoints& ends)
{
    const QHostAddress source(ends.source);
    if (!m_settings.connections || source.isLoopback()) {
        return;
    }
    if (++m_connections > kMaximumConnections) {
        ++m_ignored;
        return;
    }
    m_output({{"type", "connection"}, {"ends", toJson(ends)}});
}

void Sensor::tick(qint64 now, quint64 lost)
{
    m_now = now;
    if (now - m_lastBlocked >= kBlockedPeriod) {
        m_lastBlocked = now;
        for (const auto& flow : std::as_const(m_blocked)) {
            m_output({{"type", "blocked"}, {"flow", toJson(flow)}});
        }
        m_blocked.clear();
    }
    m_engine.flush(now);
    if (now - m_lastStatistics >= 1000) {
        m_lastStatistics = now;
        m_connections = 0;
        m_output({{"type", "statistics"},
                  {"received", static_cast<double>(m_received)},
                  {"sent", static_cast<double>(m_sent)},
                  {"packets", static_cast<double>(m_packets)},
                  {"lost", static_cast<double>(lost + m_ignored)}});
    }
}

} // namespace netguard
