#include "core/Types.h"

#include <netdb.h>
#include <netinet/in.h>

namespace netguard {

QString serviceName(int port, Protocol protocol)
{
    // Names that /etc/services does not have, or that are more familiar.
    static const QHash<int, QString> known{
        {22, QStringLiteral("SSH")},          {53, QStringLiteral("DNS")},
        {67, QStringLiteral("DHCP")},         {68, QStringLiteral("DHCP")},
        {80, QStringLiteral("HTTP")},         {123, QStringLiteral("NTP")},
        {443, QStringLiteral("HTTPS")},       {445, QStringLiteral("SMB")},
        {546, QStringLiteral("DHCPv6")},      {547, QStringLiteral("DHCPv6")},
        {631, QStringLiteral("IPP")},         {853, QStringLiteral("DNS over TLS")},
        {1883, QStringLiteral("MQTT")},       {1900, QStringLiteral("SSDP")},
        {2375, QStringLiteral("Docker")},     {3306, QStringLiteral("MySQL")},
        {3389, QStringLiteral("RDP")},        {3702, QStringLiteral("WS-Discovery")},
        {5353, QStringLiteral("mDNS")},       {5355, QStringLiteral("LLMNR")},
        {5432, QStringLiteral("PostgreSQL")}, {5683, QStringLiteral("CoAP")},
        {5900, QStringLiteral("VNC")},        {6379, QStringLiteral("Redis")},
        {8080, QStringLiteral("HTTP")},       {9200, QStringLiteral("Elasticsearch")},
        {11211, QStringLiteral("memcached")}, {11434, QStringLiteral("Ollama")},
        {27017, QStringLiteral("MongoDB")},   {51820, QStringLiteral("WireGuard")},
    };
    if (port <= 0) {
        return {};
    }
    const bool datagram = protocol == Protocol::Udp || protocol == Protocol::Quic;
    if (datagram && (port == 443 || port == 80)) {
        return QStringLiteral("QUIC");
    }
    if (const auto it = known.constFind(port); it != known.cend()) {
        return *it;
    }
    servent storage{};
    servent* entry = nullptr;
    std::array<char, 1024> buffer{};
    if (::getservbyport_r(htons(static_cast<uint16_t>(port)), datagram ? "udp" : "tcp", &storage,
                          buffer.data(), buffer.size(), &entry) == 0 &&
        entry) {
        return QString::fromLatin1(entry->s_name);
    }
    return {};
}

QString endpointText(const QString& address, int port)
{
    if (port <= 0) {
        return address;
    }
    return (address.contains(QLatin1Char(':')) ? QStringLiteral("[%1]:%2")
                                               : QStringLiteral("%1:%2"))
        .arg(address)
        .arg(port);
}

bool isLocalAddress(const QHostAddress& address)
{
    if (address.isNull() || address.isLoopback() || address.isLinkLocal() ||
        address.isMulticast() || address.isBroadcast() || address.isUniqueLocalUnicast()) {
        return true;
    }
    static const std::array networks{
        QHostAddress::parseSubnet(QStringLiteral("10.0.0.0/8")),
        QHostAddress::parseSubnet(QStringLiteral("172.16.0.0/12")),
        QHostAddress::parseSubnet(QStringLiteral("192.168.0.0/16")),
        QHostAddress::parseSubnet(QStringLiteral("100.64.0.0/10")),
    };
    return std::ranges::any_of(networks,
                               [&](const auto& network) { return address.isInSubnet(network); });
}

} // namespace netguard
