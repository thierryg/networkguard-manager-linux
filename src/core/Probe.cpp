#include "core/Probe.h"

#include "core/Policy.h"

#include <QElapsedTimer>
#include <QJsonDocument>

#include <cerrno>
#include <cstring>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

namespace netguard {

using namespace std::chrono_literals;

namespace {

constexpr auto kNamespace = "networkguard-probe";
constexpr auto kLink = "ngprobe0";
constexpr auto kPeerLink = "ngprobe1";

socklen_t fill(sockaddr_storage& storage, const QHostAddress& address, int port)
{
    if (address.protocol() == QAbstractSocket::IPv6Protocol) {
        sockaddr_in6 v6{};
        v6.sin6_family = AF_INET6;
        v6.sin6_port = htons(static_cast<uint16_t>(port));
        const auto bytes = address.toIPv6Address();
        std::memcpy(&v6.sin6_addr, &bytes, 16);
        v6.sin6_scope_id = address.scopeId().toUInt();
        std::memcpy(&storage, &v6, sizeof v6);
        return sizeof v6;
    }
    sockaddr_in v4{};
    v4.sin_family = AF_INET;
    v4.sin_port = htons(static_cast<uint16_t>(port));
    v4.sin_addr.s_addr = htonl(address.toIPv4Address());
    std::memcpy(&storage, &v4, sizeof v4);
    return sizeof v4;
}

/// Question that makes the usual services answer.
QByteArray greeting(int port)
{
    switch (port) {
    case 53:
    case 5353:
        return QByteArray::fromHex("4e4701000001000000000000076578616d706c6503636f6d0000010001");
    case 123:
        return QByteArray::fromHex("e3") + QByteArray(47, '\0');
    case 161:
        return QByteArray::fromHex(
            "302602010104067075626c6963a019020101020100020100300e300c06082b060102010101000500");
    case 1900:
        return "M-SEARCH * HTTP/1.1\r\nHOST: 239.255.255.250:1900\r\nMAN: \"ssdp:discover\"\r\nMX: "
               "1\r\nST: ssdp:all\r\n\r\n";
    default:
        return QByteArray(1, '\0');
    }
}

} // namespace

void probePorts(QList<ProbeTarget>& targets, std::chrono::milliseconds timeout)
{
    constexpr qsizetype kBatch = 200;
    for (qsizetype start = 0; start < targets.size(); start += kBatch) {
        const auto count = std::min(kBatch, targets.size() - start);
        std::vector<pollfd> descriptors(static_cast<std::size_t>(count), pollfd{-1, 0, 0});
        int waiting = 0;
        for (qsizetype i = 0; i < count; ++i) {
            auto& target = targets[start + i];
            auto& entry = descriptors[static_cast<std::size_t>(i)];
            const bool datagram =
                target.protocol == Protocol::Udp || target.protocol == Protocol::Quic;
            const QHostAddress address(target.address);
            sockaddr_storage storage{};
            const auto size = fill(storage, address, target.port);
            const int descriptor =
                ::socket(address.protocol() == QAbstractSocket::IPv6Protocol ? AF_INET6 : AF_INET,
                         (datagram ? SOCK_DGRAM : SOCK_STREAM) | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
            if (descriptor < 0) {
                continue;
            }
            target.state = PortState::Filtered; // Until something answers.
            const int code =
                ::connect(descriptor, reinterpret_cast<const sockaddr*>(&storage), size);
            if (code != 0 && errno != EINPROGRESS) {
                target.state = errno == ECONNREFUSED ? PortState::Closed : PortState::Filtered;
                ::close(descriptor);
                continue;
            }
            if (datagram) {
                const auto message = greeting(target.port);
                (void)::send(descriptor, message.constData(),
                             static_cast<std::size_t>(message.size()), 0);
            }
            entry = {descriptor, static_cast<short>(datagram ? POLLIN : POLLOUT), 0};
            ++waiting;
        }
        QElapsedTimer clock;
        clock.start();
        while (waiting > 0 && clock.elapsed() < timeout.count()) {
            if (::poll(descriptors.data(), descriptors.size(),
                       static_cast<int>(timeout.count() - clock.elapsed())) <= 0) {
                break;
            }
            for (qsizetype i = 0; i < count; ++i) {
                auto& entry = descriptors[static_cast<std::size_t>(i)];
                if (entry.fd < 0 || entry.revents == 0) {
                    continue;
                }
                int problem = 0;
                socklen_t size = sizeof problem;
                (void)::getsockopt(entry.fd, SOL_SOCKET, SO_ERROR, &problem, &size);
                targets[start + i].state = problem == 0              ? PortState::Open
                                           : problem == ECONNREFUSED ? PortState::Closed
                                                                     : PortState::Filtered;
                ::close(entry.fd);
                entry = {-1, 0, 0};
                --waiting;
            }
        }
        for (auto& entry : descriptors) {
            if (entry.fd >= 0) {
                ::close(entry.fd);
            }
        }
    }
}

Result<QList<int>> expandPorts(const QString& text)
{
    const auto normalized = normalizePorts(text);
    if (!normalized) {
        return std::unexpected(normalized.error());
    }
    QList<int> ports;
    for (const auto& item : normalized->split(QLatin1Char(','), Qt::SkipEmptyParts)) {
        for (int port = item.section(QLatin1Char('-'), 0, 0).toInt();
             port <= item.section(QLatin1Char('-'), -1).toInt(); ++port) {
            ports.append(port);
        }
    }
    return ports;
}

bool NamespaceProbe::isProbeAddress(const QString& address)
{
    return address == QLatin1String(kPeerV4) || address == QLatin1String(kPeerV6) ||
           address == QLatin1String(kHostV4) || address == QLatin1String(kHostV6);
}

void NamespaceProbe::cleanUp() const
{
    // The deletion of the namespace also deletes both ends of the cable, but later.
    (void)m_runner->run(
        {.program = QStringLiteral("ip"),
         .arguments = {QStringLiteral("link"), QStringLiteral("delete"), QLatin1String(kLink)}});
    (void)m_runner->run({.program = QStringLiteral("ip"),
                         .arguments = {QStringLiteral("netns"), QStringLiteral("delete"),
                                       QLatin1String(kNamespace)}});
}

Result<QList<ProbeTarget>> NamespaceProbe::run(const QList<ProbeTarget>& targets)
{
    if (targets.isEmpty()) {
        return targets;
    }
    cleanUp(); // Left by an interruption.
    struct Guard
    {
        const NamespaceProbe& probe;
        ~Guard() { probe.cleanUp(); }
    } guard{*this};
    const QString space = QLatin1String(kNamespace);
    const QString link = QLatin1String(kLink);
    const QString peer = QLatin1String(kPeerLink);
    const QList<QStringList> commands{
        {QStringLiteral("netns"), QStringLiteral("add"), space},
        {QStringLiteral("link"), QStringLiteral("add"), link, QStringLiteral("type"),
         QStringLiteral("veth"), QStringLiteral("peer"), QStringLiteral("name"), peer,
         QStringLiteral("netns"), space},
        {QStringLiteral("address"), QStringLiteral("add"),
         QLatin1String(kHostV4) + QStringLiteral("/30"), QStringLiteral("dev"), link},
        {QStringLiteral("link"), QStringLiteral("set"), link, QStringLiteral("up")},
        {QStringLiteral("-n"), space, QStringLiteral("link"), QStringLiteral("set"),
         QStringLiteral("lo"), QStringLiteral("up")},
        {QStringLiteral("-n"), space, QStringLiteral("address"), QStringLiteral("add"),
         QLatin1String(kPeerV4) + QStringLiteral("/30"), QStringLiteral("dev"), peer},
        {QStringLiteral("-n"), space, QStringLiteral("link"), QStringLiteral("set"), peer,
         QStringLiteral("up")},
        {QStringLiteral("-n"), space, QStringLiteral("route"), QStringLiteral("add"),
         QStringLiteral("default"), QStringLiteral("via"), QLatin1String(kHostV4)},
    };
    for (const auto& arguments : commands) {
        const auto output =
            runChecked(*m_runner, {.program = QStringLiteral("ip"), .arguments = arguments});
        if (!output) {
            return fail(output.error().code,
                        QStringLiteral("The simulated external computer could not be created."),
                        output.error().fullText());
        }
    }
    // IPv6 can be disabled, so its failure is not an error.
    for (const auto& arguments : QList<QStringList>{
             {QStringLiteral("address"), QStringLiteral("add"),
              QLatin1String(kHostV6) + QStringLiteral("/64"), QStringLiteral("dev"), link,
              QStringLiteral("nodad")},
             {QStringLiteral("-n"), space, QStringLiteral("address"), QStringLiteral("add"),
              QLatin1String(kPeerV6) + QStringLiteral("/64"), QStringLiteral("dev"), peer,
              QStringLiteral("nodad")},
             {QStringLiteral("-n"), space, QStringLiteral("-6"), QStringLiteral("route"),
              QStringLiteral("add"), QStringLiteral("default"), QStringLiteral("via"),
              QLatin1String(kHostV6)}}) {
        (void)m_runner->run({.program = QStringLiteral("ip"), .arguments = arguments});
    }
    const auto output = runChecked(
        *m_runner, {.program = QStringLiteral("ip"),
                    .arguments = {QStringLiteral("netns"), QStringLiteral("exec"), space, m_program,
                                  QStringLiteral("probe-targets")},
                    .input = QJsonDocument(toJsonArray(targets)).toJson(QJsonDocument::Compact),
                    .timeout = 60s});
    if (!output) {
        return std::unexpected(output.error());
    }
    return fromJsonArray<ProbeTarget>(QJsonDocument::fromJson(output->standardOutput).array());
}

} // namespace netguard
