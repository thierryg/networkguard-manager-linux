#include "sensor/Packet.h"

#include <QtEndian>

#include <cstring>

namespace netguard {
namespace {

int read8(Bytes data, std::size_t offset)
{
    return offset < data.size() ? data[offset] : 0;
}
int read16(Bytes data, std::size_t offset)
{
    return (read8(data, offset) << 8) | read8(data, offset + 1);
}
Bytes after(Bytes data, std::size_t offset)
{
    return offset < data.size() ? data.subspan(offset) : Bytes{};
}

IpAddress addressV4(Bytes data, std::size_t offset)
{
    IpAddress address;
    if (offset + 4 <= data.size()) {
        std::memcpy(address.bytes.data(), data.data() + offset, 4);
    }
    return address;
}
IpAddress addressV6(Bytes data, std::size_t offset)
{
    IpAddress address;
    address.v6 = true;
    if (offset + 16 <= data.size()) {
        std::memcpy(address.bytes.data(), data.data() + offset, 16);
    }
    return address;
}
MacAddress mac(Bytes data, std::size_t offset)
{
    MacAddress address{};
    if (offset + 6 <= data.size()) {
        std::memcpy(address.data(), data.data() + offset, 6);
    }
    return address;
}

/// State of the decoding. `missing` is true when the capture, not the packet, is short.
class Decoder
{
public:
    explicit Decoder(Packet& packet) : m_packet(packet) {}

    void ethernet(Bytes data)
    {
        if (!has(data, 14, "ethernet-header")) {
            return;
        }
        m_packet.ethernet = true;
        m_packet.destinationMac = mac(data, 0);
        m_packet.sourceMac = mac(data, 6);
        int type = read16(data, 12);
        std::size_t offset = 14;
        while ((type == 0x8100 || type == 0x88a8) && m_packet.vlans.size() < 4) {
            if (!has(data, offset + 4, "vlan-header")) {
                return;
            }
            m_packet.vlans.append(read16(data, offset) & 0x0fff);
            type = read16(data, offset + 2);
            offset += 4;
        }
        m_packet.etherType = type;
        network(type, after(data, offset));
    }

    void network(int type, Bytes data)
    {
        if (type == 0x0800) {
            ipv4(data);
        } else if (type == 0x86dd) {
            ipv6(data);
        } else if (type == 0x0806 && has(data, 28, "arp-header")) {
            if (read16(data, 0) == 1 && read16(data, 2) == 0x0800 && read8(data, 4) == 6 &&
                read8(data, 5) == 4) {
                m_packet.arp = Arp{read16(data, 6), mac(data, 8), mac(data, 18),
                                   addressV4(data, 14), addressV4(data, 24)};
            } else {
                problem("arp-format");
            }
        } else if (type == 0x8847 && data.size() >= 4) {
            m_packet.tunnels.append(QStringLiteral("MPLS"));
            std::size_t offset = 0;
            while (offset + 4 <= data.size() && !(data[offset + 2] & 1)) {
                offset += 4;
            }
            anyIp(after(data, offset + 4));
        }
    }

    void anyIp(Bytes data)
    {
        const int version = read8(data, 0) >> 4;
        if (version == 4) {
            ipv4(data);
        } else if (version == 6) {
            ipv6(data);
        }
    }

private:
    bool has(Bytes data, std::size_t size, const char* reason)
    {
        if (data.size() >= size) {
            return true;
        }
        if (static_cast<int>(m_packet.data.size()) >= m_packet.wireLength) {
            problem(reason);
        }
        return false;
    }
    void problem(const char* reason)
    {
        if (m_packet.malformed.isEmpty()) {
            m_packet.malformed = QLatin1String(reason);
        }
    }

    void ipv4(Bytes data)
    {
        if (!has(data, 20, "ip-header")) {
            return;
        }
        const auto header = static_cast<std::size_t>(data[0] & 0x0f) * 4;
        m_packet.ip = true;
        m_packet.ipLength = read16(data, 2);
        m_packet.identification = read16(data, 4);
        const int fragment = read16(data, 6);
        m_packet.moreFragments = fragment & 0x2000;
        m_packet.fragmentOffset = (fragment & 0x1fff) * 8;
        m_packet.ttl = data[8];
        m_packet.ipProtocol = data[9];
        m_packet.source = addressV4(data, 12);
        m_packet.destination = addressV4(data, 16);
        if ((data[0] >> 4) != 4 || header < 20) {
            problem("ip-header-length");
            return;
        }
        if (!has(data, header, "ip-options")) {
            return;
        }
        for (std::size_t i = 20; i < header;) {
            const int option = data[i];
            if (option == 0) {
                break;
            }
            if (option == 131 || option == 137) {
                m_packet.sourceRouting = true;
            }
            const int length = option == 1 ? 1 : read8(data, i + 1);
            if (length == 0 || (option != 1 && length < 2) ||
                i + static_cast<std::size_t>(length) > header) {
                problem("ip-options");
                break;
            }
            i += static_cast<std::size_t>(length);
        }
        auto length = static_cast<std::size_t>(m_packet.ipLength);
        // Network cards that join packets can leave the length at zero.
        if (length != 0 && length < header) {
            problem("ip-length");
            return;
        }
        if (length == 0 || length > data.size()) {
            length = data.size();
        }
        transport(m_packet.ipProtocol, data.subspan(header, length - header));
    }

    void ipv6(Bytes data)
    {
        if (!has(data, 40, "ipv6-header")) {
            return;
        }
        m_packet.ip = true;
        m_packet.ipLength = 40 + read16(data, 4);
        m_packet.ttl = data[7];
        m_packet.source = addressV6(data, 8);
        m_packet.destination = addressV6(data, 24);
        m_packet.fragmentOffset = 0;
        m_packet.moreFragments = false;
        int next = data[6];
        Bytes rest = data.subspan(
            40, std::min(data.size() - 40, static_cast<std::size_t>(std::max(read16(data, 4), 0))));
        if (read16(data, 4) == 0) {
            rest = data.subspan(40);
        }
        for (int count = 0; next == 0 || next == 43 || next == 44 || next == 60 || next == 51;
             ++count) {
            if (count == 8) {
                problem("ipv6-extension-chain");
                return;
            }
            m_packet.ipProtocol = next;
            if (!has(rest, 8, "ipv6-extension")) {
                return;
            }
            const int following = rest[0];
            std::size_t length = next == 51 ? (static_cast<std::size_t>(rest[1]) + 2) * 4
                                            : (static_cast<std::size_t>(rest[1]) + 1) * 8;
            if (next == 43 && rest[2] == 0) {
                m_packet.sourceRouting = true;
            }
            if (next == 44) {
                length = 8;
                const int fragment = read16(rest, 2);
                m_packet.fragmentOffset = fragment & 0xfff8;
                m_packet.moreFragments = fragment & 1;
                m_packet.identification = read16(rest, 6);
            }
            if (!has(rest, length, "ipv6-extension")) {
                return;
            }
            rest = rest.subspan(length);
            next = following;
        }
        m_packet.ipProtocol = next;
        transport(next, rest);
    }

    void transport(int protocol, Bytes data)
    {
        m_packet.payload = data;
        if (m_packet.fragmentOffset > 0) {
            return; // The header is in the first fragment.
        }
        switch (protocol) {
        case 6:
            tcpHeader(data);
            break;
        case 17:
            if (has(data, 8, "udp-header")) {
                ports(data);
                const int length = read16(data, 4);
                m_packet.payload = data.subspan(8);
                if (length != 0 && length < 8) {
                    problem("udp-length");
                } else if (length != 0) {
                    m_packet.payload = m_packet.payload.first(
                        std::min(m_packet.payload.size(), static_cast<std::size_t>(length - 8)));
                }
                if (m_packet.destinationPort == 4789 && m_packet.payload.size() > 22) {
                    tunnel("VXLAN", m_packet.payload.subspan(8), true);
                }
            }
            break;
        case 1:
        case 58:
            if (has(data, 4, "icmp-header")) {
                m_packet.icmpType = data[0];
                m_packet.icmpCode = data[1];
                m_packet.payload = data.size() > 8 ? data.subspan(8) : Bytes{};
            }
            break;
        case 132:
            if (has(data, 12, "sctp-header")) {
                ports(data);
                m_packet.payload = data.subspan(12);
            }
            break;
        case 4:
        case 41:
            tunnel(protocol == 4 ? "IP-in-IP" : "6in4", data, false);
            break;
        case 47:
            if (has(data, 4, "gre-header")) {
                const int flags = data[0];
                const auto header = 4U + (flags & 0x80 ? 4U : 0U) + (flags & 0x20 ? 4U : 0U) +
                                    (flags & 0x10 ? 4U : 0U);
                const int type = read16(data, 2);
                if (type == 0x0800 || type == 0x86dd || type == 0x6558) {
                    tunnel("GRE", after(data, header), type == 0x6558);
                }
            }
            break;
        default:
            break;
        }
    }

    void tcpHeader(Bytes data)
    {
        if (!has(data, 20, "tcp-header")) {
            return;
        }
        ports(data);
        const auto header = static_cast<std::size_t>(data[12] >> 4) * 4;
        m_packet.tcpFlags = data[13] & 0x3f;
        m_packet.tcpSequence = (static_cast<std::uint32_t>(read16(data, 4)) << 16) |
                               static_cast<std::uint32_t>(read16(data, 6));
        m_packet.tcpAcknowledgment = (static_cast<std::uint32_t>(read16(data, 8)) << 16) |
                                     static_cast<std::uint32_t>(read16(data, 10));
        m_packet.tcpWindow = read16(data, 14);
        if (header < 20) {
            problem("tcp-header-length");
            return;
        }
        if (!has(data, header, "tcp-options")) {
            return;
        }
        for (std::size_t i = 20; i < header;) {
            const int option = data[i];
            const int length = option <= 1 ? 1 : read8(data, i + 1);
            if (length == 0 || (option > 1 && length < 2) ||
                i + static_cast<std::size_t>(length) > header) {
                problem("tcp-options");
                break;
            }
            switch (option) {
            case 0:
                m_packet.tcpOptions += QLatin1Char('E');
                break;
            case 1:
                m_packet.tcpOptions += QLatin1Char('N');
                break;
            case 2:
                m_packet.tcpOptions += QLatin1Char('M');
                m_packet.tcpMss = length == 4 ? read16(data, i + 2) : 0;
                break;
            case 3:
                m_packet.tcpOptions += QLatin1Char('W');
                break;
            case 4:
                m_packet.tcpOptions += QLatin1Char('S');
                m_packet.tcpSack = true;
                break;
            case 8:
                m_packet.tcpOptions += QLatin1Char('T');
                break;
            default:
                m_packet.tcpOptions += QLatin1Char('?');
                break;
            }
            if (option == 0) {
                break;
            }
            i += static_cast<std::size_t>(length);
        }
        m_packet.payload = data.subspan(header);
    }

    void ports(Bytes data)
    {
        m_packet.sourcePort = read16(data, 0);
        m_packet.destinationPort = read16(data, 2);
    }

    /// Continues with the packet inside. The depth is limited against forged nesting.
    void tunnel(const char* name, Bytes data, bool withEthernet)
    {
        if (m_packet.tunnels.size() >= 3) {
            problem("too-many-tunnels");
            return;
        }
        m_packet.tunnels.append(QLatin1String(name));
        if (withEthernet) {
            if (data.size() >= 14) {
                const int type = read16(data, 12);
                if (type == 0x0800 || type == 0x86dd) {
                    anyIp(data.subspan(14));
                }
            }
        } else {
            anyIp(data);
        }
    }

    Packet& m_packet;
};

QString text(Bytes data, std::size_t maximum = 200)
{
    // Only printable characters: the text is shown in a terminal and in the interface.
    QString result;
    for (const auto byte : data.first(std::min(data.size(), maximum))) {
        if (byte < 32 || byte > 126) {
            break;
        }
        result += QLatin1Char(static_cast<char>(byte));
    }
    return result;
}

bool startsWith(Bytes data, std::string_view prefix)
{
    return data.size() >= prefix.size() &&
           std::memcmp(data.data(), prefix.data(), prefix.size()) == 0;
}

/// Server name of a TLS ClientHello.
QString serverName(Bytes record)
{
    std::size_t at = 43;                                   // Record, handshake, version and random.
    at += static_cast<std::size_t>(read8(record, at)) + 1; // Session.
    at += static_cast<std::size_t>(read16(record, at)) + 2; // Ciphers.
    at += static_cast<std::size_t>(read8(record, at)) + 1;  // Compression.
    at += 2;                                                // Length of the extensions.
    while (at + 4 <= record.size()) {
        const int type = read16(record, at);
        const auto length = static_cast<std::size_t>(read16(record, at + 2));
        if (type == 0) {
            const auto size = static_cast<std::size_t>(read16(record, at + 7));
            const auto name = after(record, at + 9);
            return text(name.first(std::min(name.size(), size)));
        }
        at += 4 + length;
    }
    return {};
}

QString version(int value)
{
    switch (value) {
    case 0x0300:
        return QStringLiteral("SSL 3.0");
    case 0x0301:
        return QStringLiteral("TLS 1.0");
    case 0x0302:
        return QStringLiteral("TLS 1.1");
    case 0x0303:
        return QStringLiteral("TLS 1.2 or later");
    default:
        return QStringLiteral("0x%1").arg(value, 4, 16, QLatin1Char('0'));
    }
}

QString flagNames(int flags)
{
    QStringList names;
    for (const auto& [bit, name] :
         {std::pair{tcp::Syn, "SYN"}, std::pair{tcp::Ack, "ACK"}, std::pair{tcp::Fin, "FIN"},
          std::pair{tcp::Rst, "RST"}, std::pair{tcp::Psh, "PSH"}, std::pair{tcp::Urg, "URG"}}) {
        if (flags & bit) {
            names.append(QLatin1String(name));
        }
    }
    return names.isEmpty() ? QStringLiteral("none") : names.join(QLatin1Char(' '));
}

QString protocolName(int number)
{
    static const QHash<int, QString> names{
        {1, QStringLiteral("ICMP")},     {2, QStringLiteral("IGMP")},
        {4, QStringLiteral("IP-in-IP")}, {6, QStringLiteral("TCP")},
        {17, QStringLiteral("UDP")},     {41, QStringLiteral("IPv6")},
        {47, QStringLiteral("GRE")},     {50, QStringLiteral("ESP")},
        {51, QStringLiteral("AH")},      {58, QStringLiteral("ICMPv6")},
        {89, QStringLiteral("OSPF")},    {112, QStringLiteral("VRRP")},
        {132, QStringLiteral("SCTP")}};
    return names.value(number, QStringLiteral("protocol %1").arg(number));
}

QString icmpName(const Packet& packet)
{
    static const QHash<int, QString> v4{
        {0, QStringLiteral("echo reply")},           {3, QStringLiteral("destination unreachable")},
        {4, QStringLiteral("source quench")},        {5, QStringLiteral("redirect")},
        {8, QStringLiteral("echo request")},         {9, QStringLiteral("router advertisement")},
        {11, QStringLiteral("time exceeded")},       {13, QStringLiteral("timestamp request")},
        {17, QStringLiteral("address mask request")}};
    static const QHash<int, QString> v6{{1, QStringLiteral("destination unreachable")},
                                        {2, QStringLiteral("packet too big")},
                                        {3, QStringLiteral("time exceeded")},
                                        {128, QStringLiteral("echo request")},
                                        {129, QStringLiteral("echo reply")},
                                        {133, QStringLiteral("router solicitation")},
                                        {134, QStringLiteral("router advertisement")},
                                        {135, QStringLiteral("neighbor solicitation")},
                                        {136, QStringLiteral("neighbor advertisement")},
                                        {137, QStringLiteral("redirect")}};
    return (packet.ipProtocol == 58 ? v6 : v4)
        .value(packet.icmpType, QStringLiteral("type %1").arg(packet.icmpType));
}

} // namespace

QHostAddress IpAddress::toHost() const
{
    if (v6) {
        return QHostAddress(bytes.data());
    }
    quint32 value = 0;
    std::memcpy(&value, bytes.data(), 4);
    return QHostAddress(qFromBigEndian(value));
}

QString IpAddress::toString() const
{
    return toHost().toString();
}

bool IpAddress::isBroadcast() const
{
    // The last byte is a heuristic: the netmask is not in the packet.
    return !v6 && bytes[3] == 0xff && bytes[0] != 0;
}

bool IpAddress::isLoopback() const
{
    return v6 ? std::ranges::all_of(std::span(bytes).first(15), [](auto b) { return b == 0; }) &&
                    bytes[15] == 1
              : bytes[0] == 127;
}

std::size_t qHash(const IpAddress& address, std::size_t seed) noexcept
{
    return qHashBits(address.bytes.data(), address.bytes.size(), seed ^ (address.v6 ? 1U : 0U));
}

QString macText(const MacAddress& address)
{
    return QString::fromLatin1(
        QByteArray(reinterpret_cast<const char*>(address.data()), 6).toHex(':'));
}

Protocol Packet::protocol() const
{
    if (arp) {
        return Protocol::Arp;
    }
    switch (ipProtocol) {
    case 1:
        return Protocol::Icmp;
    case 2:
        return Protocol::Igmp;
    case 6:
        return Protocol::Tcp;
    case 17:
        return Protocol::Udp;
    case 47:
        return Protocol::Gre;
    case 50:
        return Protocol::Esp;
    case 51:
        return Protocol::Ah;
    case 58:
        return Protocol::Icmpv6;
    case 132:
        return Protocol::Sctp;
    default:
        return Protocol::Other;
    }
}

Endpoints Packet::endpoints() const
{
    if (arp) {
        return {Protocol::Arp, IpFamily::V4, arp->sender.toString(), 0, arp->target.toString(), 0};
    }
    if (!ip) {
        return {};
    }
    Endpoints ends{protocol(),
                   source.v6 ? IpFamily::V6 : IpFamily::V4,
                   source.toString(),
                   sourcePort,
                   destination.toString(),
                   destinationPort};
    if (isUdp() && (destinationPort == 443 || destinationPort == 80 ||
                    identify(*this).name == QLatin1String("QUIC"))) {
        ends.protocol = Protocol::Quic;
    }
    return ends;
}

Packet decode(Bytes data, LinkType link, int wireLength)
{
    Packet packet;
    packet.data = data;
    packet.wireLength = wireLength < 0 ? static_cast<int>(data.size()) : wireLength;
    Decoder decoder(packet);
    if (link == LinkType::Ethernet) {
        decoder.ethernet(data);
    } else {
        decoder.anyIp(data);
    }
    return packet;
}

QString dnsQuestion(Bytes message, int* type)
{
    if (message.size() < 17 || read16(message, 4) == 0) {
        return {};
    }
    QString name;
    std::size_t at = 12;
    while (at < message.size() && message[at] != 0) {
        const std::size_t length = message[at];
        if (length > 63 || at + 1 + length > message.size() || name.size() > 253) {
            return {}; // A question has no compressed name.
        }
        const auto label = text(message.subspan(at + 1, length));
        if (label.size() != static_cast<qsizetype>(length)) {
            return {};
        }
        name += (name.isEmpty() ? QString() : QStringLiteral(".")) + label;
        at += 1 + length;
    }
    if (type) {
        *type = read16(message, at + 1);
    }
    return name;
}

Application identify(const Packet& packet)
{
    const Bytes data = packet.payload;
    const auto port = [&packet](int value) {
        return packet.sourcePort == value || packet.destinationPort == value;
    };
    if (packet.isFragment() && packet.fragmentOffset > 0) {
        return {};
    }
    if (packet.isTcp()) {
        if (data.size() > 5 && data[0] == 0x16 && data[1] == 3) {
            Application tls{QStringLiteral("TLS"),
                            6,
                            {{QStringLiteral("Record version"), version(read16(data, 1))}}};
            if (read8(data, 5) == 1) {
                tls.fields.append({QStringLiteral("Message"), QStringLiteral("ClientHello")});
                if (const auto name = serverName(data); !name.isEmpty()) {
                    tls.fields.append({QStringLiteral("Server name"), name});
                }
            }
            return tls;
        }
        if (startsWith(data, "SSH-")) {
            return {QStringLiteral("SSH"), 7, {{QStringLiteral("Software"), text(data)}}};
        }
        for (const char* method : {"GET ", "POST ", "HEAD ", "PUT ", "DELETE ", "OPTIONS ",
                                   "CONNECT ", "PATCH ", "HTTP/1."}) {
            if (startsWith(data, method)) {
                Application http{
                    QStringLiteral("HTTP"), 7, {{QStringLiteral("Request"), text(data)}}};
                const auto content =
                    QByteArray(reinterpret_cast<const char*>(data.data()),
                               static_cast<qsizetype>(std::min<std::size_t>(data.size(), 2048)));
                for (const auto& line : content.split('\n')) {
                    if (line.toLower().startsWith("host:") ||
                        line.toLower().startsWith("user-agent:")) {
                        const auto colon = line.indexOf(':');
                        const auto value = line.mid(colon + 1).trimmed();
                        http.fields.append(
                            {QString::fromLatin1(line.left(colon)),
                             text({reinterpret_cast<const std::uint8_t*>(value.constData()),
                                   static_cast<std::size_t>(value.size())})});
                    }
                }
                return http;
            }
        }
        if (startsWith(data, "PRI * HTTP/2")) {
            return {QStringLiteral("HTTP/2"), 7, {}};
        }
        if (data.size() > 8 &&
            (startsWith(data.subspan(4), "\xffSMB") || startsWith(data.subspan(4), "\xfeSMB") ||
             startsWith(data.subspan(4), "\xfcSMB"))) {
            return {QStringLiteral("SMB"),
                    7,
                    {{QStringLiteral("Version"), data[4] == 0xff ? QStringLiteral("1 (obsolete)")
                                                                 : QStringLiteral("2 or 3")}}};
        }
        if (data.size() > 7 && data[0] == 3 && data[1] == 0 && read8(data, 5) == 0xe0) {
            return {QStringLiteral("RDP"), 7, {}};
        }
        if (data.size() > 8 && data[0] == 0x10 &&
            (startsWith(data.subspan(4), "MQTT") || startsWith(data.subspan(4), "MQIsdp"))) {
            return {QStringLiteral("MQTT"),
                    7,
                    {{QStringLiteral("Message"), QStringLiteral("CONNECT")}}};
        }
        if (port(53) && data.size() > 14) {
            return {QStringLiteral("DNS"),
                    7,
                    {{QStringLiteral("Question"), dnsQuestion(data.subspan(2))}}};
        }
        if (startsWith(data, "220 ")) {
            return {port(21) ? QStringLiteral("FTP") : QStringLiteral("SMTP"),
                    7,
                    {{QStringLiteral("Banner"), text(data)}}};
        }
    } else if (packet.isUdp() && !data.empty()) {
        if ((port(53) || port(5353) || port(5355)) && data.size() >= 12) {
            int type = 0;
            const auto name = dnsQuestion(data, &type);
            return {port(53)     ? QStringLiteral("DNS")
                    : port(5353) ? QStringLiteral("mDNS")
                                 : QStringLiteral("LLMNR"),
                    7,
                    {{QStringLiteral("Message"),
                      data[2] & 0x80 ? QStringLiteral("response") : QStringLiteral("query")},
                     {QStringLiteral("Question"), name},
                     {QStringLiteral("Type"), QString::number(type)}}};
        }
        if (data.size() >= 240 && read16(data, 236) == 0x6382 && read16(data, 238) == 0x5363) {
            return {QStringLiteral("DHCP"),
                    7,
                    {{QStringLiteral("Operation"),
                      data[0] == 1 ? QStringLiteral("request") : QStringLiteral("reply")}}};
        }
        if (port(123) && data.size() >= 8) {
            return {QStringLiteral("NTP"),
                    7,
                    {{QStringLiteral("Version"), QString::number((data[0] >> 3) & 7)},
                     {QStringLiteral("Mode"), QString::number(data[0] & 7)}}};
        }
        // Long header with the fixed bit, then a version that exists.
        if (data.size() >= 7 && (data[0] & 0xc0) == 0xc0) {
            const quint32 value = (static_cast<quint32>(read16(data, 1)) << 16) |
                                  static_cast<quint32>(read16(data, 3));
            if (value == 1 || value == 0x6b3343cf || (value & 0xffffff00) == 0xff000000 ||
                (value & 0xffff0000) == 0x51300000) {
                return {QStringLiteral("QUIC"),
                        7,
                        {{QStringLiteral("Version"),
                          value == 1 ? QStringLiteral("1 (RFC 9000)")
                          : value == 0x6b3343cf
                              ? QStringLiteral("2 (RFC 9369)")
                              : QStringLiteral("0x%1").arg(value, 8, 16, QLatin1Char('0'))},
                         {QStringLiteral("Content"), QStringLiteral("encrypted")}}};
            }
        }
        if (startsWith(data, "M-SEARCH") || startsWith(data, "NOTIFY * HTTP")) {
            return {QStringLiteral("SSDP"), 7, {{QStringLiteral("Request"), text(data)}}};
        }
        if (data.size() == 148 && data[0] == 1 && read8(data, 1) == 0 && read16(data, 2) == 0) {
            return {QStringLiteral("WireGuard"),
                    3,
                    {{QStringLiteral("Message"), QStringLiteral("handshake")}}};
        }
        if (data.size() > 13 && data[0] >= 20 && data[0] <= 25 && data[1] == 0xfe) {
            return {QStringLiteral("DTLS"), 6, {}};
        }
        if (startsWith(data, "INVITE ") || startsWith(data, "REGISTER ") ||
            startsWith(data, "OPTIONS sip:")) {
            return {QStringLiteral("SIP"), 7, {{QStringLiteral("Request"), text(data)}}};
        }
        if (port(161) && data[0] == 0x30) {
            return {QStringLiteral("SNMP"), 7, {}};
        }
        if (port(5683) && (data[0] >> 6) == 1) {
            return {QStringLiteral("CoAP"), 7, {}};
        }
    }
    return {};
}

QList<Layer> describe(const Packet& packet)
{
    QList<Layer> layers;
    const auto number = [](int value) { return QString::number(value); };
    if (!packet.interface.isEmpty()) {
        layers.append({1,
                       QStringLiteral("Interface"),
                       {{QStringLiteral("Name"), packet.interface},
                        {QStringLiteral("Length"), number(packet.wireLength)}}});
    }
    if (packet.ethernet) {
        Layer layer{2,
                    QStringLiteral("Ethernet"),
                    {{QStringLiteral("Source"), macText(packet.sourceMac)},
                     {QStringLiteral("Destination"), macText(packet.destinationMac)},
                     {QStringLiteral("Type"),
                      QStringLiteral("0x%1").arg(packet.etherType, 4, 16, QLatin1Char('0'))}}};
        for (const int vlan : packet.vlans) {
            layer.fields.append({QStringLiteral("VLAN"), number(vlan)});
        }
        layers.append(layer);
    }
    if (packet.arp) {
        layers.append(
            {2,
             QStringLiteral("ARP"),
             {{QStringLiteral("Operation"),
               packet.arp->operation == 1 ? QStringLiteral("request") : QStringLiteral("reply")},
              {QStringLiteral("Sender"),
               packet.arp->sender.toString() +
                   QStringLiteral(" (%1)").arg(macText(packet.arp->senderMac))},
              {QStringLiteral("Target"), packet.arp->target.toString()}}});
    }
    for (const auto& tunnel : packet.tunnels) {
        layers.append(
            {3, tunnel, {{QStringLiteral("Content"), QStringLiteral("encapsulated packet")}}});
    }
    if (packet.ip) {
        Layer layer{3,
                    packet.source.v6 ? QStringLiteral("IPv6") : QStringLiteral("IPv4"),
                    {{QStringLiteral("Source"), packet.source.toString()},
                     {QStringLiteral("Destination"), packet.destination.toString()},
                     {packet.source.v6 ? QStringLiteral("Hop limit") : QStringLiteral("TTL"),
                      number(packet.ttl)},
                     {QStringLiteral("Protocol"), QStringLiteral("%1 (%2)")
                                                      .arg(protocolName(packet.ipProtocol))
                                                      .arg(packet.ipProtocol)},
                     {QStringLiteral("Total length"), number(packet.ipLength)}}};
        if (packet.isFragment()) {
            layer.fields.append(
                {QStringLiteral("Fragment"),
                 QStringLiteral("offset %1%2")
                     .arg(packet.fragmentOffset)
                     .arg(packet.moreFragments ? QStringLiteral(", more follow") : QString())});
        }
        layers.append(layer);
        if (packet.icmpType >= 0) {
            layers.append({3,
                           protocolName(packet.ipProtocol),
                           {{QStringLiteral("Type"), icmpName(packet)},
                            {QStringLiteral("Code"), number(packet.icmpCode)}}});
        }
    }
    if (packet.isTcp() || packet.isUdp() || packet.ipProtocol == 132) {
        Layer layer{4,
                    protocolName(packet.ipProtocol),
                    {{QStringLiteral("Source port"), number(packet.sourcePort)},
                     {QStringLiteral("Destination port"), number(packet.destinationPort)}}};
        if (packet.isTcp()) {
            layer.fields.append({QStringLiteral("Flags"), flagNames(packet.tcpFlags)});
            layer.fields.append({QStringLiteral("Window"), number(packet.tcpWindow)});
            if (packet.tcpMss > 0) {
                layer.fields.append({QStringLiteral("Maximum segment"), number(packet.tcpMss)});
            }
        }
        layer.fields.append(
            {QStringLiteral("Payload"), QStringLiteral("%1 bytes").arg(packet.payload.size())});
        layers.append(layer);
    }
    const auto application = identify(packet);
    if (!application.name.isEmpty()) {
        layers.append({application.osi, application.name, application.fields});
    }
    if (!packet.malformed.isEmpty() && !layers.isEmpty()) {
        layers.last().fields.append({QStringLiteral("Malformed"), packet.malformed});
    }
    return layers;
}

QJsonArray layersToJson(const QList<Layer>& layers)
{
    QJsonArray result;
    for (const auto& layer : layers) {
        QJsonArray fields;
        for (const auto& [name, value] : layer.fields) {
            fields.append(QJsonArray{name, value});
        }
        result.append(QJsonObject{{"osi", layer.osi}, {"name", layer.name}, {"fields", fields}});
    }
    return result;
}

SystemGuess guessSystem(const Packet& packet)
{
    if (!packet.ip || packet.ttl == 0) {
        return {};
    }
    const int initial = packet.ttl <= 32    ? 32
                        : packet.ttl <= 64  ? 64
                        : packet.ttl <= 128 ? 128
                                            : 255;
    if (packet.hasFlags(tcp::Syn) && !packet.hasFlags(tcp::Ack)) {
        const auto& options = packet.tcpOptions;
        if (options == QLatin1String("M") && packet.tcpWindow <= 4096) {
            return {QStringLiteral("Port scanner"), Confidence::Medium};
        }
        if (options == QLatin1String("MSTNW") && initial == 64) {
            return {QStringLiteral("Linux"), Confidence::High};
        }
        if (initial == 128 &&
            (options.startsWith(QLatin1String("MNWNNS")) || options == QLatin1String("MNWST"))) {
            return {QStringLiteral("Windows"), Confidence::High};
        }
        if (options.startsWith(QLatin1String("MNWNNTS")) && initial == 64) {
            return {QStringLiteral("macOS or iOS"), Confidence::High};
        }
        if (options == QLatin1String("MNWST") && initial == 64) {
            return {QStringLiteral("FreeBSD"), Confidence::Medium};
        }
    }
    // The initial lifetime alone says little: NAT and VPN also change it.
    switch (initial) {
    case 64:
        return {QStringLiteral("Linux, macOS or Android"), Confidence::Low};
    case 128:
        return {QStringLiteral("Windows"), Confidence::Low};
    case 255:
        return {QStringLiteral("Network equipment"), Confidence::Low};
    default:
        return {};
    }
}

} // namespace netguard
