/// @file PacketBuilder.h
/// Builds packets byte by byte, correct by default.
#pragma once

#include "sensor/Packet.h"

#include <vector>

namespace netguard::testing_support {

using Buffer = std::vector<std::uint8_t>;

inline void put16(Buffer& out, int value)
{
    out.push_back(static_cast<std::uint8_t>(value >> 8));
    out.push_back(static_cast<std::uint8_t>(value));
}
inline void put32(Buffer& out, std::uint32_t value)
{
    put16(out, static_cast<int>(value >> 16));
    put16(out, static_cast<int>(value & 0xffff));
}
inline void put(Buffer& out, const QByteArray& bytes)
{
    out.insert(out.end(), bytes.begin(), bytes.end());
}
inline void put(Buffer& out, const Buffer& bytes)
{
    out.insert(out.end(), bytes.begin(), bytes.end());
}

inline void putAddress(Buffer& out, const char* text)
{
    const QHostAddress address{QLatin1String(text)};
    if (address.protocol() == QAbstractSocket::IPv6Protocol) {
        const auto bytes = address.toIPv6Address();
        out.insert(out.end(), bytes.c, bytes.c + 16);
    } else {
        put32(out, address.toIPv4Address());
    }
}

struct IpOptions
{
    int ttl{64};
    int identification{1};
    int fragment{0}; ///< Raw field: flags and offset in groups of 8 bytes.
    Buffer options{};
    int length{-1};
};

/// IPv4 or IPv6 header, according to the source.
inline Buffer ip(const char* source, const char* destination, int protocol, const Buffer& content,
                 const IpOptions& options = {})
{
    Buffer out;
    if (QLatin1String(source).contains(QLatin1Char(':'))) {
        out.push_back(0x60);
        out.insert(out.end(), 3, 0);
        put16(out, options.length >= 0 ? options.length : static_cast<int>(content.size()));
        out.push_back(static_cast<std::uint8_t>(protocol));
        out.push_back(static_cast<std::uint8_t>(options.ttl));
    } else {
        const auto header = 20 + options.options.size();
        out.push_back(static_cast<std::uint8_t>(0x40 | (header / 4)));
        out.push_back(0);
        put16(out,
              options.length >= 0 ? options.length : static_cast<int>(header + content.size()));
        put16(out, options.identification);
        put16(out, options.fragment);
        out.push_back(static_cast<std::uint8_t>(options.ttl));
        out.push_back(static_cast<std::uint8_t>(protocol));
        put16(out, 0);
    }
    putAddress(out, source);
    putAddress(out, destination);
    put(out, options.options);
    put(out, content);
    return out;
}

struct TcpOptions
{
    int flags{tcp::Syn};
    std::uint32_t sequence{1000}, acknowledgment{0};
    int window{64240};
    Buffer options{};
};

inline Buffer tcpSegment(int source, int destination, const TcpOptions& options = {},
                         const QByteArray& payload = {})
{
    Buffer out;
    put16(out, source);
    put16(out, destination);
    put32(out, options.sequence);
    put32(out, options.acknowledgment);
    out.push_back(static_cast<std::uint8_t>((5 + options.options.size() / 4) << 4));
    out.push_back(static_cast<std::uint8_t>(options.flags));
    put16(out, options.window);
    put32(out, 0);
    put(out, options.options);
    put(out, payload);
    return out;
}
inline Buffer udpDatagram(int source, int destination, const QByteArray& payload = {})
{
    Buffer out;
    put16(out, source);
    put16(out, destination);
    put16(out, static_cast<int>(8 + payload.size()));
    put16(out, 0);
    put(out, payload);
    return out;
}
inline Buffer icmp(int type, int code = 0, const QByteArray& payload = QByteArray(4, '\0'))
{
    Buffer out{static_cast<std::uint8_t>(type), static_cast<std::uint8_t>(code), 0, 0};
    put(out, payload);
    return out;
}
inline Buffer ethernet(int type, const Buffer& content,
                       const MacAddress& source = {2, 0, 0, 0, 0, 1},
                       const MacAddress& destination = {2, 0, 0, 0, 0, 2})
{
    Buffer out(destination.begin(), destination.end());
    out.insert(out.end(), source.begin(), source.end());
    put16(out, type);
    put(out, content);
    return out;
}
inline Buffer arp(int operation, const MacAddress& sender, const char* senderIp,
                  const char* targetIp)
{
    Buffer out;
    put16(out, 1);
    put16(out, 0x0800);
    out.push_back(6);
    out.push_back(4);
    put16(out, operation);
    out.insert(out.end(), sender.begin(), sender.end());
    putAddress(out, senderIp);
    out.insert(out.end(), 6, 0);
    putAddress(out, targetIp);
    return out;
}
inline QByteArray dnsQuery(const QByteArray& name, int type = 1)
{
    QByteArray out = QByteArray::fromHex("123401000001000000000000");
    for (const auto& label : name.split('.')) {
        out += static_cast<char>(label.size());
        out += label;
    }
    out += '\0';
    out += static_cast<char>(type >> 8);
    out += static_cast<char>(type);
    return out + QByteArray::fromHex("0001");
}

} // namespace netguard::testing_support
