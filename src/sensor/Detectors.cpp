#include "sensor/Detectors.h"

#include <QJsonDocument>

#include <cctype>

namespace netguard {
namespace {

/// Table with a maximum size: an attacker cannot exhaust the memory with forged addresses.
template <typename Key, typename Value> class BoundedTable
{
public:
    explicit BoundedTable(qsizetype limit = 4096) : m_limit(limit) {}
    Value& operator[](const Key& key)
    {
        if (!m_values.contains(key) && m_values.size() >= m_limit) {
            m_values.clear();
        }
        return m_values[key];
    }
    [[nodiscard]] bool contains(const Key& key) const { return m_values.contains(key); }

private:
    QHash<Key, Value> m_values;
    qsizetype m_limit;
};

/// Counts the occurrences of the current period.
struct Counter
{
    qint64 start{0};
    int count{0};
    int add(qint64 now, qint64 period)
    {
        if (now - start >= period) {
            start = now;
            count = 0;
        }
        return ++count;
    }
};

/// Different values seen during a period.
template <typename Value> struct Distinct
{
    qint64 start{0};
    QSet<Value> values{};
    qsizetype add(const Value& value, qint64 now, qint64 period)
    {
        if (now - start >= period) {
            start = now;
            values.clear();
        }
        if (values.size() < 4096) {
            values.insert(value);
        }
        return values.size();
    }
};

/// Remote computers to which this one wrote, to recognize an answer.
class Peers
{
public:
    void inspect(const Packet& packet)
    {
        if (packet.outgoing && packet.isUdp()) {
            m_known[{packet.destination, packet.destinationPort}] = true;
        }
    }
    [[nodiscard]] bool isAnswer(const Packet& packet) const
    {
        return m_known.contains({packet.source, packet.sourcePort});
    }

private:
    BoundedTable<QPair<IpAddress, int>, bool> m_known{16384};
};

/// Forged headers, which no normal program sends.
class HeaderDetector final : public IDetector
{
public:
    void inspect(const Packet& p, qint64, const Report& report) override
    {
        if (p.outgoing) {
            return;
        }
        if (!p.malformed.isEmpty()) {
            report(QStringLiteral("packet.malformed"), p.malformed);
        }
        if (!p.ip) {
            return;
        }
        if (p.source == p.destination && !p.source.isLoopback() && (p.isTcp() || p.isUdp()) &&
            p.sourcePort == p.destinationPort) {
            report(QStringLiteral("ip.land"), p.source.toString());
        }
        if (p.source.isLoopback() || p.source.isMulticast()) {
            report(QStringLiteral("ip.spoofed-source"), p.source.toString());
        }
        if (p.sourceRouting) {
            report(p.source.v6 ? QStringLiteral("ipv6.routing-header")
                               : QStringLiteral("ip.source-routing"),
                   {});
        }
        if (p.icmpType == 5 && p.ipProtocol == 1) {
            report(QStringLiteral("icmp.redirect"), p.source.toString());
        }
        const bool toEveryone = p.destination.isBroadcast();
        if (p.ipProtocol == 1 && p.icmpType == 8 && toEveryone) {
            report(QStringLiteral("icmp.smurf"), p.destination.toString());
        }
        if (p.isUdp() && (p.destinationPort == 7 || p.destinationPort == 19)) {
            if (toEveryone || p.sourcePort == 7 || p.sourcePort == 19) {
                report(QStringLiteral("udp.fraggle"),
                       QStringLiteral("%1 -> %2").arg(p.sourcePort).arg(p.destinationPort));
            }
        }
        if (p.isTcp() && !p.isFragment()) {
            if (p.hasFlags(tcp::Syn | tcp::Fin) || p.hasFlags(tcp::Syn | tcp::Rst)) {
                report(QStringLiteral("tcp.illegal-flags"),
                       QStringLiteral("0x%1").arg(p.tcpFlags, 2, 16, QLatin1Char('0')));
            }
            if (p.hasFlags(tcp::Urg) && p.destinationPort == 139) {
                report(QStringLiteral("tcp.winnuke"), {});
            }
            if (p.hasFlags(tcp::Syn) && p.tcpSack && p.tcpMss > 0 && p.tcpMss <= 100) {
                report(QStringLiteral("tcp.sack-panic"), QStringLiteral("MSS %1").arg(p.tcpMss));
            }
        }
        if (p.ipProtocol == 58 && p.icmpType == 134) {
            inspectOptions(p, report);
        }
    }

private:
    /// Options of a router advertisement: 12 bytes of fields, of which 4 were removed
    /// with the ICMP header.
    static void inspectOptions(const Packet& p, const Report& report)
    {
        for (std::size_t at = 8; at + 2 <= p.payload.size();) {
            const int type = p.payload[at];
            const std::size_t length = p.payload[at + 1];
            if (length == 0) {
                report(QStringLiteral("packet.malformed"), QStringLiteral("nd-option"));
                return;
            }
            // The length of a list of DNS servers is always odd.
            if (type == 25 && length % 2 == 0) {
                report(QStringLiteral("icmpv6.bad-neighbor"),
                       QStringLiteral("RDNSS length %1").arg(length));
            }
            at += length * 8;
        }
    }
};

/// Fragments that cannot be joined correctly.
class FragmentDetector final : public IDetector
{
public:
    void inspect(const Packet& p, qint64 now, const Report& report) override
    {
        if (p.outgoing || !p.ip || !p.isFragment()) {
            return;
        }
        const int header = p.source.v6 ? 48 : 20;
        const int length = std::max(0, p.ipLength - header);
        const int end = p.fragmentOffset + length;
        const bool icmp = p.ipProtocol == 1 || p.ipProtocol == 58;
        if (end > 65535) {
            report(icmp ? QStringLiteral("icmp.ping-of-death") : QStringLiteral("ip.oversized"),
                   QStringLiteral("%1 bytes after reassembly").arg(end));
        }
        if (p.fragmentOffset == 0 && p.isTcp() && length < 20) {
            report(QStringLiteral("ip.tiny-fragment"), QStringLiteral("%1 bytes").arg(length));
        }
        auto& state = m_packets[{p.source, (p.identification << 8) | (p.ipProtocol & 0xff)}];
        if (now - state.start > 30000) {
            state = {now, {}};
        }
        for (const auto& [from, to] : state.ranges) {
            // A repeated fragment is normal, a partial overlap is not.
            if (p.fragmentOffset < to && end > from && (p.fragmentOffset != from || end != to)) {
                report(QStringLiteral("ip.teardrop"), QStringLiteral("%1-%2 over %3-%4")
                                                          .arg(p.fragmentOffset)
                                                          .arg(end)
                                                          .arg(from)
                                                          .arg(to));
                break;
            }
        }
        if (state.ranges.size() < 64) {
            state.ranges.append({p.fragmentOffset, end});
        }
    }

private:
    struct State
    {
        qint64 start{0};
        QList<QPair<int, int>> ranges{};
    };
    BoundedTable<QPair<IpAddress, int>, State> m_packets{1024};
};

/// Too many packets toward the same address.
class FloodDetector final : public IDetector
{
public:
    explicit FloodDetector(const Thresholds& limits) : m_limits(limits) {}

    void inspect(const Packet& p, qint64 now, const Report& report) override
    {
        m_peers.inspect(p);
        if (p.outgoing) {
            return;
        }
        const auto count = [&](Counter& counter, int limit, const char* id) {
            if (counter.add(now, 1000) == limit) {
                report(QLatin1String(id),
                       QStringLiteral("more than %1 packets per second").arg(limit));
            }
        };
        if (p.arp) {
            count(m_arp, m_limits.arpPerSecond, "arp.flood");
        } else if (p.hasFlags(tcp::Syn) && !p.hasFlags(tcp::Ack)) {
            count(m_syn[p.destination], m_limits.synPerSecond, "tcp.syn-flood");
        } else if (p.isUdp() && !m_peers.isAnswer(p)) {
            count(m_udp[p.destination], m_limits.udpPerSecond, "udp.flood");
        } else if ((p.ipProtocol == 1 && p.icmpType == 8) ||
                   (p.ipProtocol == 58 && p.icmpType == 128)) {
            count(m_icmp[p.destination], m_limits.icmpPerSecond, "icmp.flood");
        } else if (p.ipProtocol == 58 && p.icmpType == 134) {
            count(m_router, m_limits.icmpPerSecond, "icmpv6.router-flood");
        }
    }

private:
    Thresholds m_limits;
    Peers m_peers;
    Counter m_arp, m_router;
    BoundedTable<IpAddress, Counter> m_syn, m_udp, m_icmp;
};

/// Search for open ports, repeated logins and spreading of a worm.
class ScanDetector final : public IDetector
{
public:
    explicit ScanDetector(const Thresholds& limits) : m_limits(limits) {}

    void inspect(const Packet& p, qint64 now, const Report& report) override
    {
        m_peers.inspect(p);
        if (!p.ip || p.isFragment()) {
            return;
        }
        const bool connecting = p.hasFlags(tcp::Syn) && !p.hasFlags(tcp::Ack);
        if (p.outgoing) {
            static const QSet<int> spreading{22, 23, 135, 139, 445, 1433, 3389, 5900, 6379};
            if (connecting && spreading.contains(p.destinationPort) &&
                m_sweeps[p.destinationPort].add(p.destination, now, 60000) == m_limits.sweptHosts) {
                m_sweeps[p.destinationPort] = {};
                report(QStringLiteral("scan.outgoing"), QStringLiteral("port %1 of %2 computers")
                                                            .arg(p.destinationPort)
                                                            .arg(m_limits.sweptHosts));
            }
            return;
        }
        static const QHash<int, const char*> logins{{21, "login.ftp"},
                                                    {22, "login.ssh"},
                                                    {23, "login.telnet"},
                                                    {3389, "login.rdp"},
                                                    {5900, "login.vnc"}};
        if (const auto it = logins.constFind(p.destinationPort);
            p.newConversation && it != logins.cend() &&
            m_logins[{p.source, p.destinationPort}].add(now, 60000) == m_limits.loginsPerMinute) {
            report(QLatin1String(*it),
                   QStringLiteral("%1 connections in one minute").arg(m_limits.loginsPerMinute));
        }
        const char* kind = nullptr;
        if (p.isTcp()) {
            const bool closing = p.hasFlags(tcp::Fin) && !p.hasFlags(tcp::Ack);
            kind = connecting                                   ? "scan.syn"
                   : p.tcpFlags == 0                            ? "scan.null"
                   : p.hasFlags(tcp::Fin | tcp::Psh | tcp::Urg) ? "scan.xmas"
                   : closing                                    ? "scan.fin"
                                                                : nullptr;
            // A single packet of these kinds is already abnormal.
            if (kind && !connecting) {
                report(QLatin1String(kind), QStringLiteral("port %1").arg(p.destinationPort));
                return;
            }
        } else if (p.isUdp() && !m_peers.isAnswer(p) && !p.destination.isMulticast() &&
                   !p.destination.isBroadcast()) {
            kind = "scan.udp";
        }
        if (!kind) {
            return;
        }
        auto& ports = m_ports[{p.source, p.isUdp()}];
        if (ports.add(p.destinationPort, now, 10000) == m_limits.scannedPorts) {
            QList<int> list(ports.values.cbegin(), ports.values.cend());
            std::ranges::sort(list);
            QStringList names;
            for (const int port : list.mid(0, 8)) {
                names.append(QString::number(port));
            }
            ports = {};
            report(QLatin1String(kind),
                   QStringLiteral("ports %1…").arg(names.join(QStringLiteral(", "))));
        }
    }

private:
    Thresholds m_limits;
    Peers m_peers;
    BoundedTable<QPair<IpAddress, bool>, Distinct<int>> m_ports;
    BoundedTable<QPair<IpAddress, int>, Counter> m_logins;
    BoundedTable<int, Distinct<IpAddress>> m_sweeps{16};
};

/// Computers of the local network that take the place of another one.
class NeighborDetector final : public IDetector
{
public:
    void inspect(const Packet& p, qint64 now, const Report& report) override
    {
        if (p.outgoing) {
            return;
        }
        if (p.arp && !p.arp->sender.isNull()) {
            if (p.ethernet && p.arp->senderMac != p.sourceMac) {
                report(QStringLiteral("arp.spoofing"),
                       QStringLiteral("%1 announced by %2")
                           .arg(p.arp->sender.toString(), macText(p.sourceMac)));
            }
            learn(p.arp->sender, p.arp->senderMac, now, "arp.spoofing", report);
        } else if (p.ipProtocol == 58 && p.icmpType == 136 && p.ethernet &&
                   p.payload.size() >= 16) {
            IpAddress target;
            target.v6 = true;
            std::ranges::copy(p.payload.first(16), target.bytes.begin());
            learn(target, p.sourceMac, now, "icmpv6.neighbor-spoofing", report);
        } else if (p.ipProtocol == 58 && p.icmpType == 134) {
            another(m_routers, p.source, now, "icmpv6.rogue-router", report);
        } else if (p.isUdp() && p.sourcePort == 67 && p.payload.size() > 240 && p.payload[0] == 2) {
            another(m_servers, p.source, now, "dhcp.rogue-server", report);
        }
    }

private:
    struct Owner
    {
        MacAddress current{}, previous{};
        qint64 changed{0};
        int changes{0};
    };
    void learn(const IpAddress& address, const MacAddress& mac, qint64 now, const char* id,
               const Report& report)
    {
        const bool known = m_owners.contains(address);
        auto& owner = m_owners[address];
        if (!known) {
            owner = {mac, mac, now, 0};
        } else if (owner.current != mac) {
            // One change can be a replaced card. Two owners that alternate are a conflict.
            owner.changes = now - owner.changed < 60000 ? owner.changes + 1 : 1;
            if (owner.changes >= 2 ||
                (owner.previous == mac && owner.changes >= 1 && now - owner.changed < 60000)) {
                report(QLatin1String(id),
                       QStringLiteral("%1: %2 and %3")
                           .arg(address.toString(), macText(owner.current), macText(mac)));
            }
            owner.previous = owner.current;
            owner.current = mac;
            owner.changed = now;
        }
    }
    static void another(QHash<IpAddress, qint64>& known, const IpAddress& address, qint64 now,
                        const char* id, const Report& report)
    {
        known.removeIf([now](const auto& item) { return now - item.value() > 3600000; });
        if (!known.isEmpty() && !known.contains(address)) {
            report(QLatin1String(id),
                   QStringLiteral("%1, in addition to %2")
                       .arg(address.toString(), known.cbegin().key().toString()));
        }
        if (known.size() < 64) {
            known.insert(address, now);
        }
    }

    BoundedTable<IpAddress, Owner> m_owners;
    QHash<IpAddress, qint64> m_routers, m_servers;
};

/// Servers used to multiply a traffic, and tunnels hidden in DNS.
class ServiceDetector final : public IDetector
{
public:
    explicit ServiceDetector(const Thresholds& limits) : m_limits(limits) {}

    void inspect(const Packet& p, qint64 now, const Report& report) override
    {
        m_peers.inspect(p);
        if (!p.isUdp() || p.isFragment() || p.payload.empty()) {
            return;
        }
        const auto& data = p.payload;
        if (p.outgoing) {
            if (p.destinationPort == 53) {
                inspectName(p, now, report);
            }
            return;
        }
        if (p.destinationPort == 123 && data.size() >= 4 && (data[0] & 7) == 7 &&
            (data[3] == 42 || data[3] == 20)) {
            report(QStringLiteral("ntp.monlist"), {});
        }
        if (p.destinationPort == 11211) {
            report(QStringLiteral("memcached.amplification"), {});
        }
        if (p.destinationPort == 53) {
            int type = 0;
            const auto name = dnsQuestion(data, &type);
            if (type == 255) {
                report(QStringLiteral("dns.amplification"), QStringLiteral("ANY %1").arg(name));
            }
        }
        static const QHash<int, const char*> reflectors{
            {53, "DNS"},          {123, "NTP"},  {389, "CLDAP"}, {1900, "SSDP"},
            {11211, "memcached"}, {161, "SNMP"}, {19, "chargen"}};
        if (const auto it = reflectors.constFind(p.sourcePort);
            it != reflectors.cend() && data.size() > 400 && !m_peers.isAnswer(p) &&
            m_answers[p.destination].add(now, 10000) == 20) {
            report(QStringLiteral("udp.reflection"),
                   QStringLiteral("%1 answers that nobody asked for").arg(QLatin1String(*it)));
        }
    }

private:
    void inspectName(const Packet& p, qint64 now, const Report& report)
    {
        const auto labels = dnsQuestion(p.payload).split(QLatin1Char('.'));
        if (labels.size() < 3 ||
            !std::ranges::any_of(labels, [](const auto& label) { return label.size() > 40; })) {
            return;
        }
        const QString domain = labels.mid(labels.size() - 2).join(QLatin1Char('.'));
        if (m_names[domain].add(now, 60000) == m_limits.longDnsNames) {
            report(QStringLiteral("dns.tunnel"), domain);
        }
    }

    Thresholds m_limits;
    Peers m_peers;
    BoundedTable<IpAddress, Counter> m_answers;
    BoundedTable<QString, Counter> m_names{1024};
};

/// Removes the percent encoding. A sign that does not begin a valid code is kept: the
/// attacks against Struts begin with "%{".
QByteArray withoutPercents(const QByteArray& text)
{
    QByteArray result;
    result.reserve(text.size());
    for (qsizetype i = 0; i < text.size(); ++i) {
        if (text[i] == '%' && i + 2 < text.size() &&
            std::isxdigit(static_cast<unsigned char>(text[i + 1])) &&
            std::isxdigit(static_cast<unsigned char>(text[i + 2]))) {
            result += static_cast<char>(text.mid(i + 1, 2).toInt(nullptr, 16));
            i += 2;
        } else {
            result += text[i];
        }
    }
    return result;
}

/// Known contents of the exploitation of a vulnerability.
class ContentDetector final : public IDetector
{
public:
    explicit ContentDetector(std::vector<Signature> signatures)
        : m_signatures(std::move(signatures))
    {
    }

    void inspect(const Packet& p, qint64, const Report& report) override
    {
        if (p.outgoing || p.payload.empty()) {
            return;
        }
        heartbleed(p, report);
        QByteArray lower, decoded;
        for (const auto& signature : m_signatures) {
            const auto protocol = p.protocol();
            if (signature.protocol != protocol ||
                (!signature.ports.isEmpty() && !signature.ports.contains(p.destinationPort))) {
                continue;
            }
            if (lower.isNull()) {
                lower = QByteArray(reinterpret_cast<const char*>(p.payload.data()),
                                   static_cast<qsizetype>(p.payload.size()))
                            .toLower();
                // Twice, because attackers also encode the percent sign.
                decoded = withoutPercents(withoutPercents(lower)).toLower();
            }
            if (signature.matches(p, lower, decoded)) {
                report(signature.info.id, QStringLiteral("port %1").arg(p.destinationPort));
            }
        }
    }

private:
    /// A heartbeat that asks for more bytes than it sent.
    static void heartbleed(const Packet& p, const Report& report)
    {
        const auto& d = p.payload;
        if (p.isTcp() && d.size() >= 8 && d[0] == 0x18 && d[1] == 3 && d[2] <= 3 && d[5] == 1) {
            const int record = (d[3] << 8) | d[4];
            const int asked = (d[6] << 8) | d[7];
            if (asked + 3 > record) {
                report(QStringLiteral("tls.heartbleed"),
                       QStringLiteral("%1 bytes asked in a record of %2").arg(asked).arg(record));
            }
        }
    }

    std::vector<Signature> m_signatures;
};

} // namespace

bool Signature::matches(const Packet&, const QByteArray& lower, const QByteArray& decoded) const
{
    const QByteArray& content = percentDecoding ? decoded : lower;
    const auto present = [&content](const QByteArray& pattern) {
        return content.contains(pattern);
    };
    return std::ranges::all_of(all, present) &&
           (any.isEmpty() || std::ranges::any_of(any, present));
}

Result<QByteArray> SignatureCatalog::parsePattern(const QString& text)
{
    QByteArray result;
    const auto parts = text.split(QLatin1Char('|'));
    if (parts.size() % 2 == 0) {
        return fail(ErrorCode::Format, QStringLiteral("A pattern has an odd number of '|'."), text);
    }
    for (qsizetype i = 0; i < parts.size(); ++i) {
        result += i % 2 == 0 ? parts.at(i).toUtf8() : QByteArray::fromHex(parts.at(i).toLatin1());
    }
    if (result.size() < 2) {
        return fail(ErrorCode::Format, QStringLiteral("A pattern is too short."), text);
    }
    return result.toLower();
}

Result<SignatureCatalog> SignatureCatalog::parse(const QByteArray& json)
{
    const auto root = QJsonDocument::fromJson(json).object();
    SignatureCatalog catalog;
    for (const auto& value : root[QLatin1String("detectors")].toArray()) {
        const auto info = fromJson<AttackInfo>(value.toObject());
        catalog.m_infos.insert(info.id, info);
    }
    for (const auto& value : root[QLatin1String("signatures")].toArray()) {
        const auto object = value.toObject();
        Signature signature;
        signature.info = fromJson<AttackInfo>(object);
        signature.protocol =
            enumValue<Protocol>(object[QLatin1String("protocol")].toString(), Protocol::Tcp);
        signature.percentDecoding = object[QLatin1String("percentDecoding")].toBool();
        for (const auto& port : object[QLatin1String("ports")].toArray()) {
            signature.ports.insert(port.toInt());
        }
        for (auto [name, list] :
             {std::pair{"all", &signature.all}, std::pair{"any", &signature.any}}) {
            for (const auto& item : object[QLatin1String(name)].toArray()) {
                const auto pattern = parsePattern(item.toString());
                if (!pattern) {
                    return std::unexpected(pattern.error());
                }
                list->append(*pattern);
            }
        }
        // Short patterns exist in ordinary content. They are only useful together.
        const auto distinctive = [](const QByteArray& pattern) { return pattern.size() >= 4; };
        const bool precise = !signature.any.isEmpty()
                                 ? std::ranges::all_of(signature.any, distinctive) ||
                                       std::ranges::any_of(signature.all, distinctive)
                                 : std::ranges::any_of(signature.all, distinctive);
        if (signature.info.id.isEmpty() || !precise ||
            catalog.m_infos.contains(signature.info.id)) {
            return fail(ErrorCode::Format, QStringLiteral("A signature is incomplete or repeated."),
                        signature.info.id);
        }
        catalog.m_infos.insert(signature.info.id, signature.info);
        catalog.m_signatures.push_back(std::move(signature));
    }
    if (catalog.m_infos.isEmpty()) {
        return fail(ErrorCode::Format,
                    QStringLiteral("The catalog of attacks is empty or damaged."));
    }
    return catalog;
}

AttackInfo SignatureCatalog::info(const QString& id) const
{
    auto info = m_infos.value(id);
    if (info.id.isEmpty()) {
        info.id = info.name = id;
    }
    return info;
}

DetectionEngine::DetectionEngine(SignatureCatalog catalog, Thresholds thresholds, Found found)
    : m_catalog(std::move(catalog)), m_found(std::move(found))
{
    m_detectors.push_back(std::make_unique<HeaderDetector>());
    m_detectors.push_back(std::make_unique<FragmentDetector>());
    m_detectors.push_back(std::make_unique<FloodDetector>(thresholds));
    m_detectors.push_back(std::make_unique<ScanDetector>(thresholds));
    m_detectors.push_back(std::make_unique<NeighborDetector>());
    m_detectors.push_back(std::make_unique<ServiceDetector>(thresholds));
    m_detectors.push_back(std::make_unique<ContentDetector>(m_catalog.signatures()));
}

DetectionEngine::~DetectionEngine() = default;

void Conversations::inspect(Packet& p)
{
    if (!p.isTcp() || p.isFragment()) {
        return;
    }
    const auto& remote = p.outgoing ? p.destination : p.source;
    const int remotePort = p.outgoing ? p.destinationPort : p.sourcePort;
    const int localPort = p.outgoing ? p.sourcePort : p.destinationPort;
    const QPair key{remote, (remotePort << 16) | localPort};
    if (p.outgoing) {
        if (p.hasFlags(tcp::Syn | tcp::Ack)) {
            if (m_states.size() >= kMaximum) {
                m_states.clear();
            }
            m_states.insert(key, {p.tcpSequence, false});
        }
        return;
    }
    const auto it = m_states.find(key);
    if (it == m_states.end()) {
        return;
    }
    // A forged packet would have to guess this number among 65,000 groups.
    if (!it->verified && p.hasFlags(tcp::Ack) && !p.hasFlags(tcp::Syn)) {
        const std::uint32_t distance = p.tcpAcknowledgment - it->sequence;
        it->verified = p.newConversation = distance >= 1 && distance <= 65535;
    }
    p.conversation = it->verified;
    if (p.hasFlags(tcp::Rst)) {
        m_states.erase(it);
    }
}

void DetectionEngine::inspect(Packet packet, qint64 now)
{
    m_conversations.inspect(packet);
    const Report report = [&](const QString& id, const QString& evidence) {
        const QString key =
            id + QLatin1Char('|') + (packet.arp ? packet.arp->sender : packet.source).toString();
        if (const auto it = m_pending.find(key); it != m_pending.end()) {
            ++it->attack.count;
            it->attack.verified = it->attack.verified || packet.conversation;
            it->attack.last = QDateTime::currentDateTime();
            return;
        }
        if (m_pending.size() >= 512) {
            return; // The attacks already recorded tell enough about a storm of forged sources.
        }
        const auto info = m_catalog.info(id);
        Attack attack;
        attack.detector = id;
        attack.name = info.name;
        attack.cves = info.cves;
        attack.severity = info.severity;
        attack.osi = info.osi;
        attack.ends = packet.endpoints();
        attack.interface = packet.interface;
        attack.evidence = evidence;
        attack.verified = packet.conversation;
        attack.first = attack.last = QDateTime::currentDateTime();
        m_found(attack); // The first one is urgent. The repetitions follow in one message.
        attack.count = 0;
        m_pending.insert(key, {attack, now});
    };
    for (const auto& detector : m_detectors) {
        detector->inspect(packet, now, report);
    }
}

void DetectionEngine::flush(qint64 now, bool everything)
{
    m_pending.removeIf([&](const auto& item) {
        if (!everything && now - item.value().since < kGroupingMilliseconds) {
            return false;
        }
        if (item.value().attack.count > 0) {
            m_found(item.value().attack);
        }
        return true;
    });
}

} // namespace netguard
