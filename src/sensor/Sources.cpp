#include "sensor/Sources.h"

#include "core/Firewall.h"

// Before the headers of the kernel, which then avoid defining the same names.
#include <net/if.h>

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <linux/if_arp.h>
#include <linux/if_ether.h>
#include <linux/if_packet.h>
#include <linux/netfilter/nfnetlink.h>
#include <linux/netfilter/nfnetlink_conntrack.h>
#include <linux/netfilter/nfnetlink_log.h>
#include <linux/netlink.h>
#include <sys/socket.h>
#include <unistd.h>

#ifdef NETGUARD_HAS_EBPF
#include "bpf/shared.h"
#include <bpf/bpf.h>
#include <bpf/libbpf.h>
#endif

namespace netguard {
namespace {

std::unexpected<Error> systemError(const QString& message)
{
    return fail(ErrorCode::Io, message, QString::fromLocal8Bit(std::strerror(errno)));
}

/// Name of a network card. The numbers are stable, so they are remembered.
QString interfaceName(unsigned index)
{
    static QHash<unsigned, QString> names;
    if (index == 0) {
        return {};
    }
    auto it = names.find(index);
    if (it == names.end()) {
        std::array<char, IF_NAMESIZE> name{};
        ::if_indextoname(index, name.data());
        if (names.size() > 1024) {
            names.clear();
        }
        it = names.insert(index, QString::fromLatin1(name.data()));
    }
    return *it;
}

/// Attributes of a netlink message, by type. The nested flag is removed.
QHash<int, Bytes> attributes(Bytes data)
{
    QHash<int, Bytes> result;
    while (data.size() >= sizeof(nlattr)) {
        nlattr header{};
        std::memcpy(&header, data.data(), sizeof header);
        if (header.nla_len < sizeof header || header.nla_len > data.size()) {
            break;
        }
        result.insert(header.nla_type & NLA_TYPE_MASK,
                      data.subspan(sizeof header, header.nla_len - sizeof header));
        data = data.subspan(std::min<std::size_t>(NLA_ALIGN(header.nla_len), data.size()));
    }
    return result;
}
quint32 big32(Bytes data)
{
    return data.size() < 4
               ? 0
               : (static_cast<quint32>(data[0]) << 24) | (static_cast<quint32>(data[1]) << 16) |
                     (static_cast<quint32>(data[2]) << 8) | data[3];
}
int big16(Bytes data)
{
    return data.size() < 2 ? 0 : (data[0] << 8) | data[1];
}

class SocketSource : public ISource
{
public:
    explicit SocketSource(int descriptor) : m_descriptor(descriptor) {}
    ~SocketSource() override
    {
        if (m_descriptor >= 0) {
            ::close(m_descriptor);
        }
    }
    SocketSource(const SocketSource&) = delete;
    SocketSource& operator=(const SocketSource&) = delete;
    [[nodiscard]] int descriptor() const override { return m_descriptor; }

private:
    int m_descriptor;
};

class CaptureSource final : public SocketSource
{
public:
    using SocketSource::SocketSource;
    [[nodiscard]] QString name() const override { return QStringLiteral("capture"); }

    void read(ISourceListener& listener) override
    {
        for (int round = 0; round < 16; ++round) {
            std::array<mmsghdr, kBatch> messages{};
            std::array<iovec, kBatch> vectors{};
            std::array<sockaddr_ll, kBatch> addresses{};
            for (std::size_t i = 0; i < kBatch; ++i) {
                vectors[i] = {m_buffers[i].data(), m_buffers[i].size()};
                messages[i].msg_hdr.msg_iov = &vectors[i];
                messages[i].msg_hdr.msg_iovlen = 1;
                messages[i].msg_hdr.msg_name = &addresses[i];
                messages[i].msg_hdr.msg_namelen = sizeof addresses[i];
            }
            const int count = ::recvmmsg(descriptor(), messages.data(), kBatch,
                                         MSG_DONTWAIT | MSG_TRUNC, nullptr);
            for (int i = 0; i < count; ++i) {
                const auto index = static_cast<std::size_t>(i);
                const auto& address = addresses[index];
                if (address.sll_hatype == ARPHRD_LOOPBACK ||
                    address.sll_pkttype == PACKET_OTHERHOST) {
                    continue; // Local traffic, or the traffic of another computer.
                }
                const auto length = messages[index].msg_len;
                const auto link =
                    address.sll_hatype == ARPHRD_ETHER ? LinkType::Ethernet : LinkType::Ip;
                auto packet =
                    decode(Bytes(m_buffers[index]).first(std::min<std::size_t>(length, kSnap)),
                           link, static_cast<int>(length));
                packet.outgoing = address.sll_pkttype == PACKET_OUTGOING;
                packet.interface = interfaceName(static_cast<unsigned>(address.sll_ifindex));
                listener.onPacket(packet);
            }
            if (count < static_cast<int>(kBatch)) {
                break;
            }
        }
    }

    [[nodiscard]] quint64 lost() override
    {
        tpacket_stats statistics{};
        socklen_t size = sizeof statistics;
        // Reading resets the counter of the kernel.
        if (::getsockopt(descriptor(), SOL_PACKET, PACKET_STATISTICS, &statistics, &size) == 0) {
            m_lost += statistics.tp_drops;
        }
        return m_lost;
    }

private:
    static constexpr std::size_t kBatch = 64;
    static constexpr std::size_t kSnap = 2048;
    std::array<std::array<std::uint8_t, kSnap>, kBatch> m_buffers{};
    quint64 m_lost{0};
};

/// Socket of nfnetlink that delivers messages one by one.
class NetlinkSource : public SocketSource
{
public:
    using SocketSource::SocketSource;

    void read(ISourceListener& listener) override
    {
        alignas(nlmsghdr) std::array<std::uint8_t, 65536> buffer{};
        for (int round = 0; round < 64; ++round) {
            const auto size = ::recv(descriptor(), buffer.data(), buffer.size(), MSG_DONTWAIT);
            if (size < 0 && errno == ENOBUFS) {
                ++m_lost;
                continue;
            }
            if (size <= 0) {
                return;
            }
            Bytes data = Bytes(buffer).first(static_cast<std::size_t>(size));
            while (data.size() >= sizeof(nlmsghdr) + sizeof(nfgenmsg)) {
                nlmsghdr header{};
                std::memcpy(&header, data.data(), sizeof header);
                if (header.nlmsg_len < sizeof(nlmsghdr) + sizeof(nfgenmsg) ||
                    header.nlmsg_len > data.size()) {
                    break;
                }
                message(header.nlmsg_type,
                        data.subspan(sizeof(nlmsghdr) + sizeof(nfgenmsg),
                                     header.nlmsg_len - sizeof(nlmsghdr) - sizeof(nfgenmsg)),
                        listener);
                data =
                    data.subspan(std::min<std::size_t>(NLMSG_ALIGN(header.nlmsg_len), data.size()));
            }
        }
    }
    [[nodiscard]] quint64 lost() override { return m_lost; }

protected:
    virtual void message(int type, Bytes data, ISourceListener& listener) = 0;

private:
    quint64 m_lost{0};
};

class NflogSource final : public NetlinkSource
{
public:
    using NetlinkSource::NetlinkSource;
    [[nodiscard]] QString name() const override { return QStringLiteral("nflog"); }

protected:
    void message(int type, Bytes data, ISourceListener& listener) override
    {
        if (type == ((NFNL_SUBSYS_ULOG << 8) | NFULNL_MSG_PACKET)) {
            if (const auto refused = parseNflog(data)) {
                listener.onRefused(*refused);
            }
        }
    }
};

class ConntrackSource final : public NetlinkSource
{
public:
    using NetlinkSource::NetlinkSource;
    [[nodiscard]] QString name() const override { return QStringLiteral("conntrack"); }

protected:
    void message(int type, Bytes data, ISourceListener& listener) override
    {
        if (type == ((NFNL_SUBSYS_CTNETLINK << 8) | IPCTNL_MSG_CT_NEW)) {
            if (const auto ends = parseConntrack(data)) {
                listener.onConnection(*ends);
            }
        }
    }
};

class KernelLogSource final : public SocketSource
{
public:
    using SocketSource::SocketSource;
    [[nodiscard]] QString name() const override { return QStringLiteral("kernel-log"); }

    void read(ISourceListener& listener) override
    {
        std::array<char, 8192> buffer{};
        for (int round = 0; round < 256; ++round) {
            const auto size = ::read(descriptor(), buffer.data(), buffer.size());
            if (size < 0 && errno == EPIPE) {
                continue; // Old messages were overwritten.
            }
            if (size <= 0) {
                return;
            }
            const auto logged = parseLogLine(QString::fromUtf8(buffer.data(), size));
            if (!logged) {
                continue;
            }
            // The message replaces the packet, which is not available.
            RefusedPacket refused;
            auto& p = refused.packet;
            const auto address = [](const QString& text) {
                IpAddress result;
                const QHostAddress host(text);
                result.v6 = host.protocol() == QAbstractSocket::IPv6Protocol;
                if (result.v6) {
                    const auto value = host.toIPv6Address();
                    std::memcpy(result.bytes.data(), &value, 16);
                } else {
                    const quint32 value = host.toIPv4Address();
                    result.bytes = {static_cast<std::uint8_t>(value >> 24),
                                    static_cast<std::uint8_t>(value >> 16),
                                    static_cast<std::uint8_t>(value >> 8),
                                    static_cast<std::uint8_t>(value)};
                }
                return result;
            };
            p.ip = true;
            p.source = address(logged->ends.source);
            p.destination = address(logged->ends.destination);
            p.sourcePort = logged->ends.sourcePort;
            p.destinationPort = logged->ends.destinationPort;
            p.ttl = logged->ttl;
            p.ipLength = p.wireLength = logged->length;
            p.outgoing = logged->outgoing;
            p.interface = logged->interface;
            static const QHash<int, int> numbers{
                {int(Protocol::Tcp), 6},     {int(Protocol::Udp), 17},   {int(Protocol::Icmp), 1},
                {int(Protocol::Icmpv6), 58}, {int(Protocol::Sctp), 132}, {int(Protocol::Igmp), 2},
                {int(Protocol::Gre), 47}};
            p.ipProtocol = numbers.value(int(logged->ends.protocol), 255);
            refused.dropped = logged->dropped;
            refused.uid = logged->uid;
            listener.onRefused(refused);
        }
    }
};

#ifdef NETGUARD_HAS_EBPF
class RingBufferSource final : public ISource
{
public:
    static Result<std::unique_ptr<ISource>> open(const QString& path)
    {
        auto source = std::make_unique<RingBufferSource>();
        source->m_map = ::bpf_obj_get(path.toLocal8Bit().constData());
        if (source->m_map < 0) {
            return systemError(QStringLiteral("The events of eBPF are not available."));
        }
        source->m_buffer =
            ::ring_buffer__new(source->m_map, &RingBufferSource::sample, source.get(), nullptr);
        if (!source->m_buffer) {
            return systemError(QStringLiteral("The events of eBPF cannot be read."));
        }
        return source;
    }
    RingBufferSource() = default;
    ~RingBufferSource() override
    {
        ::ring_buffer__free(m_buffer);
        if (m_map >= 0) {
            ::close(m_map);
        }
    }
    RingBufferSource(const RingBufferSource&) = delete;
    RingBufferSource& operator=(const RingBufferSource&) = delete;

    [[nodiscard]] QString name() const override { return QStringLiteral("ebpf"); }
    [[nodiscard]] int descriptor() const override { return ::ring_buffer__epoll_fd(m_buffer); }
    void read(ISourceListener& listener) override
    {
        m_listener = &listener;
        (void)::ring_buffer__consume(m_buffer);
    }

private:
    static int sample(void* context, void* data, std::size_t size)
    {
        auto* self = static_cast<RingBufferSource*>(context);
        netguard_event event{};
        if (size < sizeof event || !self->m_listener) {
            return 0;
        }
        std::memcpy(&event, data, sizeof event);
        RefusedPacket refused;
        refused.packet =
            decode(Bytes(event.data, std::min<std::size_t>(event.captured, NETGUARD_SAMPLE)),
                   LinkType::Ip, static_cast<int>(event.length));
        refused.packet.outgoing = event.egress;
        refused.packet.interface = interfaceName(event.interface);
        refused.dropped = !event.audit;
        refused.uid = event.egress ? static_cast<qint64>(event.uid) : -1;
        self->m_listener->onRefused(refused);
        return 0;
    }

    int m_map{-1};
    ring_buffer* m_buffer{nullptr};
    ISourceListener* m_listener{nullptr};
};
#endif

int openNetlink(quint32 groups)
{
    const int descriptor =
        ::socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC | SOCK_NONBLOCK, NETLINK_NETFILTER);
    sockaddr_nl address{};
    address.nl_family = AF_NETLINK;
    address.nl_groups = groups;
    const int size = 4 * 1024 * 1024;
    if (descriptor >= 0) {
        (void)::setsockopt(descriptor, SOL_SOCKET, SO_RCVBUFFORCE, &size, sizeof size);
        if (::bind(descriptor, reinterpret_cast<const sockaddr*>(&address), sizeof address) != 0) {
            const int code = errno;
            ::close(descriptor);
            errno = code;
            return -1;
        }
    }
    return descriptor;
}

/// Sends a configuration message to nfnetlink_log and waits for its acknowledgment.
template <typename Value>
bool configure(int descriptor, int group, int family, int type, const Value& value)
{
    struct alignas(4)
    {
        nlmsghdr header{};
        nfgenmsg generic{};
        nlattr attribute{};
        Value value{};
        std::array<std::uint8_t, 8> padding{};
    } request;
    constexpr auto used =
        NLMSG_LENGTH(sizeof(nfgenmsg)) + NLA_ALIGN(sizeof(nlattr) + sizeof(Value));
    request.header.nlmsg_len = static_cast<__u32>(used);
    request.header.nlmsg_type = (NFNL_SUBSYS_ULOG << 8) | NFULNL_MSG_CONFIG;
    request.header.nlmsg_flags = NLM_F_REQUEST | NLM_F_ACK;
    request.generic =
        nfgenmsg{static_cast<__u8>(family), NFNETLINK_V0, htons(static_cast<uint16_t>(group))};
    request.attribute =
        nlattr{static_cast<__u16>(sizeof(nlattr) + sizeof(Value)), static_cast<__u16>(type)};
    request.value = value;
    if (::send(descriptor, &request, used, 0) < 0) {
        return false;
    }
    std::array<std::uint8_t, 4096> answer{};
    const timeval delay{2, 0};
    (void)::setsockopt(descriptor, SOL_SOCKET, SO_RCVTIMEO, &delay, sizeof delay);
    const int flags = ::fcntl(descriptor, F_GETFL);
    (void)::fcntl(descriptor, F_SETFL, flags & ~O_NONBLOCK);
    const auto size = ::recv(descriptor, answer.data(), answer.size(), 0);
    (void)::fcntl(descriptor, F_SETFL, flags);
    nlmsghdr header{};
    nlmsgerr error{};
    if (size < static_cast<ssize_t>(sizeof header + sizeof error)) {
        return false;
    }
    std::memcpy(&header, answer.data(), sizeof header);
    std::memcpy(&error, answer.data() + sizeof header, sizeof error);
    errno = -error.error;
    return header.nlmsg_type == NLMSG_ERROR && error.error == 0;
}

} // namespace

Result<std::unique_ptr<ISource>> openCapture()
{
    const int descriptor =
        ::socket(AF_PACKET, SOCK_RAW | SOCK_CLOEXEC | SOCK_NONBLOCK, htons(ETH_P_ALL));
    if (descriptor < 0) {
        return systemError(QStringLiteral("The network cards cannot be observed."));
    }
    const int size = 16 * 1024 * 1024;
    (void)::setsockopt(descriptor, SOL_SOCKET, SO_RCVBUFFORCE, &size, sizeof size);
    return std::make_unique<CaptureSource>(descriptor);
}

Result<std::unique_ptr<ISource>> openNflog(int group)
{
    const int descriptor = openNetlink(0);
    if (descriptor < 0) {
        return systemError(QStringLiteral("The refused packets cannot be read."));
    }
    auto source = std::make_unique<NflogSource>(descriptor);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
    struct Mode
    {
        __be32 range;
        __u8 mode;
        __u8 padding;
    } __attribute__((packed));
#pragma GCC diagnostic pop
    // Older kernels need the families to be bound first. Newer ones ignore it.
    (void)configure(descriptor, 0, AF_INET, NFULA_CFG_CMD,
                    nfulnl_msg_config_cmd{NFULNL_CFG_CMD_PF_BIND});
    (void)configure(descriptor, 0, AF_INET6, NFULA_CFG_CMD,
                    nfulnl_msg_config_cmd{NFULNL_CFG_CMD_PF_BIND});
    if (!configure(descriptor, group, AF_UNSPEC, NFULA_CFG_CMD,
                   nfulnl_msg_config_cmd{NFULNL_CFG_CMD_BIND}) ||
        !configure(descriptor, group, AF_UNSPEC, NFULA_CFG_MODE,
                   Mode{htonl(256), NFULNL_COPY_PACKET, 0})) {
        return systemError(QStringLiteral(
            "The refused packets cannot be read. Another program may use the same NFLOG group."));
    }
    // One message for each packet: a decision is expected quickly.
    (void)configure(descriptor, group, AF_UNSPEC, NFULA_CFG_QTHRESH, static_cast<__be32>(htonl(1)));
    return source;
}

Result<std::unique_ptr<ISource>> openConntrack()
{
    const int descriptor = openNetlink(1U << (NFNLGRP_CONNTRACK_NEW - 1));
    if (descriptor < 0) {
        return systemError(QStringLiteral("The connections cannot be followed."));
    }
    return std::make_unique<ConntrackSource>(descriptor);
}

Result<std::unique_ptr<ISource>> openKernelLog(const QString& path)
{
    const int descriptor =
        ::open(path.toLocal8Bit().constData(), O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (descriptor < 0) {
        return systemError(QStringLiteral("The messages of the kernel cannot be read."));
    }
    ::lseek(descriptor, 0, SEEK_END);
    return std::make_unique<KernelLogSource>(descriptor);
}

Result<std::unique_ptr<ISource>> openRingBuffer(const QString& pinnedMap)
{
#ifdef NETGUARD_HAS_EBPF
    return RingBufferSource::open(pinnedMap);
#else
    return fail(ErrorCode::Unavailable, QStringLiteral("The eBPF engine was not built."),
                pinnedMap);
#endif
}

std::optional<LoggedPacket> parseLogLine(const QString& line)
{
    static const std::array marks{"[UFW BLOCK]", "[UFW LIMIT BLOCK]", "[UFW AUDIT INVALID]"};
    if (!std::ranges::any_of(
            marks, [&line](const char* mark) { return line.contains(QLatin1String(mark)); })) {
        return std::nullopt;
    }
    QHash<QString, QString> values;
    for (const auto& word : line.split(QLatin1Char(' '), Qt::SkipEmptyParts)) {
        const auto equal = word.indexOf(QLatin1Char('='));
        // The first value counts: an ICMP error repeats the header of another packet.
        if (equal > 0 && !values.contains(word.left(equal))) {
            values.insert(word.left(equal), word.mid(equal + 1));
        }
    }
    LoggedPacket packet;
    packet.ends.source = QHostAddress(values.value(QStringLiteral("SRC"))).toString();
    packet.ends.destination = QHostAddress(values.value(QStringLiteral("DST"))).toString();
    if (packet.ends.source.isEmpty() || packet.ends.destination.isEmpty()) {
        return std::nullopt;
    }
    const QString in = values.value(QStringLiteral("IN"));
    const QString out = values.value(QStringLiteral("OUT"));
    if (!in.isEmpty() && !out.isEmpty()) {
        return std::nullopt; // Traffic that is only routed.
    }
    packet.outgoing = in.isEmpty();
    packet.interface = packet.outgoing ? out : in;
    packet.ends.family =
        packet.ends.source.contains(QLatin1Char(':')) ? IpFamily::V6 : IpFamily::V4;
    packet.ends.sourcePort = values.value(QStringLiteral("SPT")).toInt();
    packet.ends.destinationPort = values.value(QStringLiteral("DPT")).toInt();
    const QString protocol = values.value(QStringLiteral("PROTO"));
    packet.ends.protocol = protocol == QLatin1String("2")
                               ? Protocol::Igmp
                               : enumValue<Protocol>(protocol.toLower(), Protocol::Other);
    packet.ttl =
        values.value(QStringLiteral("TTL"), values.value(QStringLiteral("HOPLIMIT"))).toInt();
    packet.length = values.value(QStringLiteral("LEN")).toInt();
    bool known = false;
    const auto uid = values.value(QStringLiteral("UID")).toLongLong(&known);
    packet.uid = known ? uid : -1;
    return packet;
}

std::optional<Endpoints> parseConntrack(Bytes data)
{
    const auto all = attributes(data);
    const auto original = attributes(all.value(CTA_TUPLE_ORIG));
    const auto ip = attributes(original.value(CTA_TUPLE_IP));
    const auto transport = attributes(original.value(CTA_TUPLE_PROTO));
    const auto number = transport.value(CTA_PROTO_NUM);
    if (number.empty() || ip.isEmpty()) {
        return std::nullopt;
    }
    Packet packet; // Only used to convert the numbers.
    packet.ip = true;
    packet.ipProtocol = number[0];
    const bool v6 = ip.contains(CTA_IP_V6_SRC);
    const auto address = [v6](Bytes bytes) {
        IpAddress result;
        result.v6 = v6;
        std::ranges::copy(bytes.first(std::min<std::size_t>(bytes.size(), v6 ? 16 : 4)),
                          result.bytes.begin());
        return result;
    };
    packet.source = address(ip.value(v6 ? CTA_IP_V6_SRC : CTA_IP_V4_SRC));
    packet.destination = address(ip.value(v6 ? CTA_IP_V6_DST : CTA_IP_V4_DST));
    packet.sourcePort = big16(transport.value(CTA_PROTO_SRC_PORT));
    packet.destinationPort = big16(transport.value(CTA_PROTO_DST_PORT));
    return packet.endpoints();
}

std::optional<RefusedPacket> parseNflog(Bytes data)
{
    const auto all = attributes(data);
    const auto payload = all.value(NFULA_PAYLOAD);
    if (payload.empty()) {
        return std::nullopt;
    }
    RefusedPacket refused;
    refused.packet = decode(payload, LinkType::Ip, 65535);
    refused.packet.wireLength =
        refused.packet.ipLength > 0 ? refused.packet.ipLength : static_cast<int>(payload.size());
    const auto in = big32(all.value(NFULA_IFINDEX_INDEV));
    const auto out = big32(all.value(NFULA_IFINDEX_OUTDEV));
    refused.packet.outgoing = in == 0;
    refused.packet.interface = interfaceName(in == 0 ? out : in);
    const auto prefix = all.value(NFULA_PREFIX);
    refused.dropped = !QByteArray(reinterpret_cast<const char*>(prefix.data()),
                                  static_cast<qsizetype>(prefix.size()))
                           .startsWith(kLogAudited);
    refused.uid = all.contains(NFULA_UID) ? static_cast<qint64>(big32(all.value(NFULA_UID))) : -1;
    if (const auto hardware = all.value(NFULA_HWADDR);
        hardware.size() >= 10 && big16(hardware) == 6) {
        std::ranges::copy(hardware.subspan(4, 6), refused.hardware.begin());
        refused.hasHardware = true;
    }
    return refused;
}

} // namespace netguard
