#include "core/ProcessTable.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>

#include <cstring>
#include <pwd.h>
#include <unistd.h>

namespace netguard {
namespace {

constexpr int kEstablished = 1, kSynSent = 2, kUnconnected = 7, kListen = 10;

/// "0100007F:1F90": words of 32 bits in the order of the processor.
QPair<QHostAddress, int> endpoint(const QString& text)
{
    const auto bytes = QByteArray::fromHex(text.section(QLatin1Char(':'), 0, 0).toLatin1());
    const int port = text.section(QLatin1Char(':'), 1).toInt(nullptr, 16);
    if (bytes.size() == 4) {
        const auto* b = reinterpret_cast<const quint8*>(bytes.constData());
        return {QHostAddress((quint32(b[3]) << 24) | (quint32(b[2]) << 16) | (quint32(b[1]) << 8) |
                             b[0]),
                port};
    }
    if (bytes.size() == 16) {
        Q_IPV6ADDR address{};
        for (int i = 0; i < 16; ++i) {
            address[i] = static_cast<quint8>(bytes[(i & ~3) + 3 - (i & 3)]);
        }
        QHostAddress host(address);
        bool mapped = false;
        const quint32 v4 = host.toIPv4Address(&mapped);
        // "::ffff:192.0.2.1" is an IPv4 connection to an IPv6 socket.
        return {mapped && !host.isEqual(QHostAddress::AnyIPv6, QHostAddress::StrictConversion)
                    ? QHostAddress(v4)
                    : host,
                port};
    }
    return {};
}

QString accountName(uint uid)
{
    std::array<char, 4096> buffer{};
    passwd storage{};
    passwd* account = nullptr;
    return ::getpwuid_r(uid, &storage, buffer.data(), buffer.size(), &account) == 0 && account
               ? QString::fromLocal8Bit(account->pw_name)
               : QString::number(uid);
}

} // namespace

QList<ProcTable::Socket> ProcTable::sockets() const
{
    QList<Socket> result;
    for (const auto& [name, protocol, family] : {std::tuple{"tcp", Protocol::Tcp, IpFamily::V4},
                                                 std::tuple{"tcp6", Protocol::Tcp, IpFamily::V6},
                                                 std::tuple{"udp", Protocol::Udp, IpFamily::V4},
                                                 std::tuple{"udp6", Protocol::Udp, IpFamily::V6}}) {
        QFile file(m_root + QStringLiteral("/proc/net/") + QLatin1String(name));
        if (!file.open(QIODevice::ReadOnly)) {
            continue;
        }
        const auto lines =
            QString::fromLatin1(file.readAll()).split(QLatin1Char('\n'), Qt::SkipEmptyParts);
        for (qsizetype i = 1; i < lines.size(); ++i) {
            const auto fields = lines.at(i).simplified().split(QLatin1Char(' '));
            if (fields.size() < 10) {
                continue;
            }
            const auto local = endpoint(fields.at(1));
            const auto remote = endpoint(fields.at(2));
            result.append({protocol, family, local.first, remote.first, local.second, remote.second,
                           fields.at(3).toInt(nullptr, 16), fields.at(7).toUInt(),
                           fields.at(9).toULongLong()});
        }
    }
    return result;
}

void ProcTable::refresh()
{
    m_owners.clear();
    const QDir proc(m_root + QStringLiteral("/proc"));
    for (const auto& name : proc.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        bool number = false;
        const auto pid = name.toLongLong(&number);
        if (!number) {
            continue;
        }
        const QDir descriptors(proc.filePath(name) + QStringLiteral("/fd"));
        for (const auto& item :
             descriptors.entryList(QDir::Files | QDir::System | QDir::NoDotAndDotDot)) {
            const QString target = QFile::symLinkTarget(descriptors.filePath(item));
            const auto start = target.indexOf(QLatin1String("socket:["));
            if (start >= 0) {
                m_owners.insert(QStringView(target).mid(start + 8).chopped(1).toULongLong(), pid);
            }
        }
    }
    m_age.start();
}

ProcessInfo ProcTable::process(quint64 inode, uint uid)
{
    if (inode == 0) {
        return {}; // The kernel owns the socket, or the connection is ending.
    }
    if (!m_age.isValid() || m_age.elapsed() > 5000 ||
        (!m_owners.contains(inode) && m_age.elapsed() > 250)) {
        refresh();
    }
    ProcessInfo info;
    info.user = accountName(uid);
    info.pid = m_owners.value(inode, 0);
    if (info.pid > 0) {
        const QString base = m_root + QStringLiteral("/proc/%1/").arg(info.pid);
        QFile name(base + QStringLiteral("comm"));
        info.name = name.open(QIODevice::ReadOnly) ? QString::fromUtf8(name.readAll()).trimmed()
                                                   : QString();
        std::array<char, 4096> target{};
        // The text is kept as the kernel gives it, with " (deleted)" when it applies.
        if (const auto size =
                ::readlink(QFile::encodeName(base + QStringLiteral("exe")).constData(),
                           target.data(), target.size());
            size > 0) {
            info.path = QString::fromUtf8(target.data(), size);
        }
    }
    return info;
}

QList<ListeningPort> ProcTable::listening()
{
    QList<ListeningPort> result;
    for (const auto& socket : sockets()) {
        const bool waiting = socket.protocol == Protocol::Tcp
                                 ? socket.state == kListen
                                 : socket.state == kUnconnected && socket.remotePort == 0;
        if (!waiting || socket.localPort == 0) {
            continue;
        }
        ListeningPort port;
        port.protocol = socket.protocol;
        port.family = socket.family;
        port.address = socket.local.toString();
        port.port = socket.localPort;
        port.service = serviceName(port.port, port.protocol);
        port.process = process(socket.inode, socket.uid);
        port.scope = socket.local.isLoopback() ? PortScope::Computer
                     : socket.local == QHostAddress(QHostAddress::AnyIPv4) ||
                             socket.local == QHostAddress(QHostAddress::AnyIPv6)
                         ? PortScope::Everywhere
                         : PortScope::Interface;
        const auto [risk, advice] = assessPort(port);
        port.risk = risk;
        port.advice = advice;
        const bool known = std::ranges::any_of(result, [&port](const auto& other) {
            return other.protocol == port.protocol && other.family == port.family &&
                   other.address == port.address && other.port == port.port;
        });
        if (!known) { // Several sockets can share a port.
            result.append(port);
        }
    }
    std::ranges::stable_sort(result, [](const auto& a, const auto& b) {
        return std::tie(a.port, a.protocol) < std::tie(b.port, b.protocol);
    });
    return result;
}

QList<Connection> ProcTable::connections()
{
    const auto all = sockets();
    QSet<int> served;
    for (const auto& socket : all) {
        if (socket.protocol == Protocol::Tcp && socket.state == kListen) {
            served.insert(socket.localPort);
        }
    }
    static const QHash<int, QString> states{{kEstablished, QStringLiteral("established")},
                                            {kSynSent, QStringLiteral("connecting")},
                                            {3, QStringLiteral("connecting")},
                                            {4, QStringLiteral("closing")},
                                            {5, QStringLiteral("closing")},
                                            {8, QStringLiteral("closing")},
                                            {9, QStringLiteral("closing")},
                                            {11, QStringLiteral("closing")}};
    QList<Connection> result;
    for (const auto& socket : all) {
        if (socket.remotePort == 0 || !states.contains(socket.state) ||
            socket.remote.isLoopback()) {
            continue;
        }
        Connection connection;
        connection.state = states.value(socket.state);
        connection.direction = socket.protocol == Protocol::Tcp && served.contains(socket.localPort)
                                   ? Direction::In
                                   : Direction::Out;
        auto protocol = socket.protocol;
        if (protocol == Protocol::Udp && socket.remotePort == 443) {
            protocol = Protocol::Quic;
        }
        const auto family =
            socket.remote.protocol() == QAbstractSocket::IPv6Protocol ? IpFamily::V6 : IpFamily::V4;
        connection.ends = connection.direction == Direction::Out
                              ? Endpoints{protocol,
                                          family,
                                          socket.local.toString(),
                                          socket.localPort,
                                          socket.remote.toString(),
                                          socket.remotePort}
                              : Endpoints{protocol,
                                          family,
                                          socket.remote.toString(),
                                          socket.remotePort,
                                          socket.local.toString(),
                                          socket.localPort};
        connection.process = process(socket.inode, socket.uid);
        result.append(connection);
    }
    return result;
}

ProcessInfo ProcTable::owner(Direction direction, const Endpoints& ends)
{
    const auto protocol = ends.protocol == Protocol::Quic ? Protocol::Udp : ends.protocol;
    const bool out = direction == Direction::Out;
    const int localPort = out ? ends.sourcePort : ends.destinationPort;
    const int remotePort = out ? ends.destinationPort : ends.sourcePort;
    const QHostAddress remote(out ? ends.destination : ends.source);
    if (localPort == 0) {
        return {};
    }
    const Socket* best = nullptr;
    const auto all = sockets();
    for (const auto& socket : all) {
        if (socket.protocol != protocol || socket.localPort != localPort) {
            continue;
        }
        if (socket.remotePort == remotePort && socket.remote == remote) {
            best = &socket;
            break; // The exact connection.
        }
        if (socket.remotePort == 0 && socket.inode != 0) {
            best = &socket; // The program that waits on this port.
        }
    }
    return best ? process(best->inode, best->uid) : ProcessInfo{};
}

std::pair<Severity, QString> assessPort(const ListeningPort& port)
{
    if (port.scope == PortScope::Computer) {
        return {Severity::Info, QStringLiteral("local")};
    }
    static const QSet<int> clear{21, 23, 69, 512, 513, 514, 1883, 5900};
    static const QSet<int> data{1433, 1521, 2375, 2379, 3306,  5432,  5984,
                                6379, 6443, 9200, 9300, 11211, 11434, 27017};
    static const QSet<int> local{137, 138, 139, 445, 111, 2049, 631, 3389, 1900, 5353, 5355, 3702};
    if (clear.contains(port.port)) {
        return {Severity::High, QStringLiteral("clear-text")};
    }
    if (data.contains(port.port)) {
        return {Severity::High, QStringLiteral("internal-service")};
    }
    if (local.contains(port.port)) {
        return {Severity::Medium, QStringLiteral("local-network-service")};
    }
    return port.port == 22 ? std::pair{Severity::Low, QStringLiteral("remote-access")}
                           : std::pair{Severity::Low, QStringLiteral("reachable")};
}

void assessFlow(BlockedFlow& flow, bool knownAttacker)
{
    flow.risk = Severity::Low;
    flow.reasons.clear();
    const auto add = [&flow](Severity severity, const char* reason) {
        flow.risk = std::max(flow.risk, severity);
        flow.reasons.append(QLatin1String(reason));
    };
    if (knownAttacker) {
        add(Severity::High, "attacker");
    }
    const QHostAddress remote(flow.remote());
    if (flow.direction == Direction::Out) {
        static const QSet<int> suspicious{1337, 4444, 5555, 6666, 6667, 6697, 9001, 31337};
        static const QSet<int> spreading{23, 135, 139, 445, 1433, 3389};
        const QString& path = flow.process.path;
        if (path.startsWith(QLatin1String("/tmp/")) ||
            path.startsWith(QLatin1String("/dev/shm/")) ||
            path.startsWith(QLatin1String("/var/tmp/"))) {
            add(Severity::High, "temporary-program");
        }
        if (path.endsWith(QLatin1String(" (deleted)"))) {
            add(Severity::Medium, "deleted-program");
        }
        if (suspicious.contains(flow.ends.destinationPort)) {
            add(Severity::Medium, "suspicious-port");
        }
        if (spreading.contains(flow.ends.destinationPort) && !isLocalAddress(remote)) {
            add(Severity::High, "internal-protocol-to-internet");
        }
        return;
    }
    const QHostAddress local(flow.ends.destination);
    if (local.isMulticast() || local.isBroadcast() ||
        flow.ends.destination.endsWith(QLatin1String(".255"))) {
        flow.reasons.append(QStringLiteral("announcement"));
        flow.risk = knownAttacker ? flow.risk : Severity::Info;
        return;
    }
    static const QSet<int> targets{21,   22,   23,   135,  139,  445,  1433,
                                   2375, 3306, 3389, 5432, 5900, 6379, 9200};
    if (targets.contains(flow.ends.destinationPort)) {
        add(isLocalAddress(remote) ? Severity::Medium : Severity::High, "targeted-service");
    }
    if (!isLocalAddress(remote)) {
        flow.reasons.append(QStringLiteral("internet"));
    }
}

} // namespace netguard
