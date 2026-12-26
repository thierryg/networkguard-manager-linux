/// @file Packet.h
/// Decoding of network packets. The input is hostile: every access is bounded.
#pragma once

#include "core/Types.h"

#include <cstdint>
#include <span>

namespace netguard {

using Bytes = std::span<const std::uint8_t>;

/// First header of the captured data.
enum class LinkType { Ethernet, Ip };

/// IPv4 or IPv6 address, cheap to copy and to compare.
struct IpAddress
{
    std::array<std::uint8_t, 16> bytes{};
    bool v6{false};

    [[nodiscard]] QString toString() const;
    [[nodiscard]] QHostAddress toHost() const;
    [[nodiscard]] bool isMulticast() const
    {
        return v6 ? bytes[0] == 0xff : (bytes[0] & 0xf0) == 0xe0;
    }
    [[nodiscard]] bool isBroadcast() const;
    [[nodiscard]] bool isLoopback() const;
    [[nodiscard]] bool isNull() const
    {
        return std::ranges::all_of(bytes, [](auto b) { return b == 0; });
    }
    bool operator==(const IpAddress&) const = default;
};
[[nodiscard]] std::size_t qHash(const IpAddress& address, std::size_t seed = 0) noexcept;

using MacAddress = std::array<std::uint8_t, 6>;
[[nodiscard]] QString macText(const MacAddress& address);

/// Flags of the TCP header.
namespace tcp {
inline constexpr int Fin = 0x01, Syn = 0x02, Rst = 0x04, Psh = 0x08, Ack = 0x10, Urg = 0x20;
}

struct Arp
{
    int operation{0}; ///< 1 for a request, 2 for a reply.
    MacAddress senderMac{}, targetMac{};
    IpAddress sender{}, target{};
};

/// Fields of a packet that the detectors use.
struct Packet
{
    Bytes data{};      ///< Everything that was captured.
    int wireLength{0}; ///< Length on the network. Can be larger than the capture.
    bool outgoing{false};
    QString interface {
    };

    bool ethernet{false};
    MacAddress sourceMac{}, destinationMac{};
    int etherType{0};
    QList<int> vlans{};
    std::optional<Arp> arp{};

    bool ip{false};
    IpAddress source{}, destination{};
    int ttl{0};
    int ipProtocol{-1};
    int ipLength{0}; ///< Total length that the IP header declares.
    int identification{0};
    int fragmentOffset{0}; ///< In bytes.
    bool moreFragments{false};
    bool sourceRouting{false}; ///< Loose or strict source routing, or IPv6 routing type 0.
    QStringList tunnels{};     ///< Encapsulations that were crossed, from the outside.

    int sourcePort{0}, destinationPort{0};
    int tcpFlags{0};
    std::uint32_t tcpSequence{0}, tcpAcknowledgment{0};
    int tcpWindow{0};
    int tcpMss{0};
    bool tcpSack{false};
    QString tcpOptions{}; ///< Order of the options: "M" MSS, "S" SACK, "T" time, "W" scale, "N"
                          ///< NOP, "E" end.
    int icmpType{-1}, icmpCode{-1};
    Bytes payload{};             ///< After the transport header.
    bool conversation{false};    ///< The sender received our answer, so its address is not forged.
    bool newConversation{false}; ///< This packet completed the opening of the connection.
    QString malformed{};         ///< First inconsistency, empty for a correct packet.

    [[nodiscard]] bool isFragment() const { return moreFragments || fragmentOffset > 0; }
    [[nodiscard]] bool isTcp() const { return ipProtocol == 6; }
    [[nodiscard]] bool isUdp() const { return ipProtocol == 17; }
    [[nodiscard]] bool hasFlags(int flags) const { return isTcp() && (tcpFlags & flags) == flags; }
    [[nodiscard]] Protocol protocol() const;
    [[nodiscard]] Endpoints endpoints() const;
};

[[nodiscard]] Packet decode(Bytes data, LinkType link, int wireLength = -1);

/// Protocol of the application, deduced from the content rather than from the port.
struct Application
{
    QString name{};
    int osi{7};
    QList<QPair<QString, QString>> fields{};
};
[[nodiscard]] Application identify(const Packet& packet);

/// Readable description of each layer, from the lowest to the highest.
[[nodiscard]] QList<Layer> describe(const Packet& packet);
[[nodiscard]] QJsonArray layersToJson(const QList<Layer>& layers);

/// Probable operating system of the sender, from the habits of its network stack.
struct SystemGuess
{
    QString name{};
    Confidence confidence{Confidence::Unknown};
};
[[nodiscard]] SystemGuess guessSystem(const Packet& packet);

/// Name that a DNS question asks for, or an empty string.
[[nodiscard]] QString dnsQuestion(Bytes message, int* type = nullptr);

} // namespace netguard
