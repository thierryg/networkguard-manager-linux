/// @file Sources.h
/// Kernel interfaces from which the sensor reads. They are opened with administrator
/// rights, then only read, after the rights were abandoned.
#pragma once

#include "core/Result.h"
#include "sensor/Packet.h"

#include <functional>
#include <memory>
#include <vector>

namespace netguard {

/// Packet that the firewall refused.
struct RefusedPacket
{
    Packet packet{};
    bool dropped{true};
    qint64 uid{-1};
    MacAddress hardware{};
    bool hasHardware{false};
};

/// Receives what the sources read.
class ISourceListener
{
public:
    virtual ~ISourceListener() = default;
    virtual void onPacket(const Packet& packet) = 0;
    virtual void onRefused(const RefusedPacket& refused) = 0;
    /// First packet of a connection that every firewall accepted.
    virtual void onConnection(const Endpoints& ends) = 0;
};

/// Open descriptor and the way to read it.
class ISource
{
public:
    virtual ~ISource() = default;
    [[nodiscard]] virtual QString name() const = 0;
    [[nodiscard]] virtual int descriptor() const = 0;
    /// Reads what is available, up to a limit, so that every source has its turn.
    virtual void read(ISourceListener& listener) = 0;
    /// Packets that the kernel discarded because the sensor was too slow.
    [[nodiscard]] virtual quint64 lost() { return 0; }
};

/// Every packet of the network cards.
[[nodiscard]] Result<std::unique_ptr<ISource>> openCapture();
/// Packets refused by nftables, iptables and firewalld.
[[nodiscard]] Result<std::unique_ptr<ISource>> openNflog(int group);
/// New connections, from the tracking of the kernel.
[[nodiscard]] Result<std::unique_ptr<ISource>> openConntrack();
/// Packets refused by UFW, from the messages of the kernel.
[[nodiscard]] Result<std::unique_ptr<ISource>>
openKernelLog(const QString& path = QStringLiteral("/dev/kmsg"));
/// Packets refused by the eBPF engine.
[[nodiscard]] Result<std::unique_ptr<ISource>> openRingBuffer(const QString& pinnedMap);

/// Line written by the LOG target of netfilter, for example by UFW.
struct LoggedPacket
{
    Endpoints ends{};
    QString interface {
    };
    bool outgoing{false};
    bool dropped{true};
    int ttl{0};
    int length{0};
    qint64 uid{-1};
};
[[nodiscard]] std::optional<LoggedPacket> parseLogLine(const QString& line);

/// Messages of nfnetlink. Exposed for the tests.
[[nodiscard]] std::optional<Endpoints> parseConntrack(Bytes attributes);
[[nodiscard]] std::optional<RefusedPacket> parseNflog(Bytes attributes);

} // namespace netguard
