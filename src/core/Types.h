/// @file Types.h
/// Vocabulary of the domain, shared by the service, the sensor and the interfaces.
#pragma once

#include "core/Json.h"

#include <QHostAddress>

namespace netguard {

enum class Direction { In, Out };
template <> struct EnumNames<Direction>
{
    static constexpr std::array names{"in", "out"};
};

/// Protocols that a rule can name. QUIC is UDP on ports 443 and 80 for a firewall.
enum class Protocol { Any, Tcp, Udp, Quic, Icmp, Icmpv6, Sctp, Igmp, Gre, Esp, Ah, Arp, Other };
template <> struct EnumNames<Protocol>
{
    static constexpr std::array names{"any",  "tcp", "udp", "quic", "icmp", "icmpv6", "sctp",
                                      "igmp", "gre", "esp", "ah",   "arp",  "other"};
};

enum class IpFamily { Any, V4, V6 };
template <> struct EnumNames<IpFamily>
{
    static constexpr std::array names{"any", "ipv4", "ipv6"};
};

enum class RuleAction { Allow, Block, Reject };
template <> struct EnumNames<RuleAction>
{
    static constexpr std::array names{"allow", "block", "reject"};
};

/// How long a decision is valid.
enum class Lifetime {
    Permanent,
    Session,   ///< Until the service restarts, so at most until the next boot.
    Temporary, ///< Until FirewallRule::expires.
};
template <> struct EnumNames<Lifetime>
{
    static constexpr std::array names{"permanent", "session", "temporary"};
};

enum class Severity { Info, Low, Medium, High, Critical };
template <> struct EnumNames<Severity>
{
    static constexpr std::array names{"info", "low", "medium", "high", "critical"};
};

/// Certainty of a deduction such as the operating system of a remote computer.
enum class Confidence { Unknown, Low, Medium, High };
template <> struct EnumNames<Confidence>
{
    static constexpr std::array names{"unknown", "low", "medium", "high"};
};

/// What the user decided about a blocked flow.
enum class Decision { Pending, Allowed, Blocked };
template <> struct EnumNames<Decision>
{
    static constexpr std::array names{"pending", "allowed", "blocked"};
};

/// State of a port as another computer sees it.
enum class PortState { Unknown, Open, Closed, Filtered };
template <> struct EnumNames<PortState>
{
    static constexpr std::array names{"unknown", "open", "closed", "filtered"};
};

/// Addresses from which a listening service can be reached.
enum class PortScope { Computer, Interface, Everywhere };
template <> struct EnumNames<PortScope>
{
    static constexpr std::array names{"computer", "interface", "everywhere"};
};

/// Rule of the whitelist (allow) or of the blacklist (block, reject).
struct FirewallRule
{
    qint64 id{0};
    bool enabled{true};
    Direction direction{Direction::In};
    RuleAction action{RuleAction::Allow};
    Protocol protocol{Protocol::Any};
    IpFamily family{IpFamily::Any};
    QString source{}; ///< Address or network. Empty for any.
    QString destination{};
    QString sourcePort{}; ///< "80", "8000-8100" or "80,443". Empty for any.
    QString destinationPort{};
    QString interface {
    };
    QString user{}; ///< Local account, for outgoing flows only.
    QString comment{};
    Lifetime lifetime{Lifetime::Permanent};
    QDateTime expires{};
    QDateTime created{};
    QString author{};
    QString origin{}; ///< "manual", "decision", "setup", "knock" or "defense".

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("enabled", s.enabled);
        v("direction", s.direction);
        v("action", s.action);
        v("protocol", s.protocol);
        v("family", s.family);
        v("source", s.source);
        v("destination", s.destination);
        v("sourcePort", s.sourcePort);
        v("destinationPort", s.destinationPort);
        v("interface", s.interface);
        v("user", s.user);
        v("comment", s.comment);
        v("lifetime", s.lifetime);
        v("expires", s.expires);
        v("created", s.created);
        v("author", s.author);
        v("origin", s.origin);
    }
    [[nodiscard]] bool isExpired(const QDateTime& now) const
    {
        return expires.isValid() && expires <= now;
    }
};

/// One protocol layer of a packet, for the inspection.
struct Layer
{
    int osi{0}; ///< Number in the OSI model, from 1 to 7.
    QString name{};
    QList<QPair<QString, QString>> fields{};
};

/// Source, destination and protocol of a packet or of a connection.
struct Endpoints
{
    Protocol protocol{Protocol::Other};
    IpFamily family{IpFamily::V4};
    QString source{};
    int sourcePort{0};
    QString destination{};
    int destinationPort{0};

    static void describe(auto&& v, auto& s)
    {
        v("protocol", s.protocol);
        v("family", s.family);
        v("source", s.source);
        v("sourcePort", s.sourcePort);
        v("destination", s.destination);
        v("destinationPort", s.destinationPort);
    }
    bool operator==(const Endpoints&) const = default;
};

/// Local program at one end of a flow.
struct ProcessInfo
{
    qint64 pid{0};
    QString name{};
    QString path{};
    QString user{};

    static void describe(auto&& v, auto& s)
    {
        v("pid", s.pid);
        v("name", s.name);
        v("path", s.path);
        v("user", s.user);
    }
};

/// Similar packets that the firewall refused (or would refuse, in audit mode).
struct BlockedFlow
{
    qint64 id{0};
    Direction direction{Direction::In};
    Endpoints ends{};
    QString interface {
    };
    QString application{}; ///< Application protocol, for example "SSH" or "TLS".
    QString hostname{};    ///< Reverse DNS name of the remote computer.
    QString system{};      ///< Probable operating system of the remote computer.
    Confidence systemConfidence{Confidence::Unknown};
    QString hardware{}; ///< MAC address of the previous hop.
    int ttl{0};
    int length{0};
    int osi{4}; ///< Highest layer that was identified.
    ProcessInfo process{};
    qint64 uid{-1};
    Severity risk{Severity::Low};
    QStringList reasons{}; ///< Identifiers that explain the risk.
    Decision decision{Decision::Pending};
    bool dropped{true}; ///< False in audit mode.
    int count{1};
    QDateTime first{};
    QDateTime last{};
    QJsonArray layers{}; ///< Decoded packet, see layersToJson().
    QString payload{};   ///< First bytes of the packet, in Base64.

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("direction", s.direction);
        v("ends", s.ends);
        v("interface", s.interface);
        v("application", s.application);
        v("hostname", s.hostname);
        v("system", s.system);
        v("systemConfidence", s.systemConfidence);
        v("hardware", s.hardware);
        v("ttl", s.ttl);
        v("length", s.length);
        v("osi", s.osi);
        v("process", s.process);
        v("uid", s.uid);
        v("risk", s.risk);
        v("reasons", s.reasons);
        v("decision", s.decision);
        v("dropped", s.dropped);
        v("count", s.count);
        v("first", s.first);
        v("last", s.last);
        v("layers", s.layers);
        v("payload", s.payload);
    }
    [[nodiscard]] QString remote() const
    {
        return direction == Direction::In ? ends.source : ends.destination;
    }
};

/// Accepted or refused connection, for the access log.
struct Access
{
    qint64 id{0};
    QDateTime time{};
    Direction direction{Direction::In};
    bool accepted{true};
    Endpoints ends{};
    QString process{};
    QString user{};

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("time", s.time);
        v("direction", s.direction);
        v("accepted", s.accepted);
        v("ends", s.ends);
        v("process", s.process);
        v("user", s.user);
    }
};

/// Attack or attempt to use a vulnerability.
struct Attack
{
    qint64 id{0};
    QString detector{}; ///< Identifier in the catalog, for example "tcp.syn-flood".
    QString name{};
    QStringList cves{};
    Severity severity{Severity::Medium};
    Endpoints ends{};
    QString interface {
    };
    int osi{3};
    QString evidence{};
    bool exploited{false}; ///< One of the CVE is known to be used by attackers.
    bool verified{false};  ///< The source completed a TCP connection: its address is not forged.
    bool blockedSource{false};
    int count{1};
    QDateTime first{};
    QDateTime last{};

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("detector", s.detector);
        v("name", s.name);
        v("cves", s.cves);
        v("severity", s.severity);
        v("ends", s.ends);
        v("interface", s.interface);
        v("osi", s.osi);
        v("evidence", s.evidence);
        v("exploited", s.exploited);
        v("verified", s.verified);
        v("blockedSource", s.blockedSource);
        v("count", s.count);
        v("first", s.first);
        v("last", s.last);
    }
};

/// Port on which a local program waits for connections.
struct ListeningPort
{
    Protocol protocol{Protocol::Tcp};
    IpFamily family{IpFamily::V4};
    QString address{};
    int port{0};
    QString service{};
    ProcessInfo process{};
    PortScope scope{PortScope::Everywhere};
    PortState firewall{PortState::Unknown}; ///< Deduced from the rules.
    PortState external{PortState::Unknown}; ///< Measured from another network stack.
    QDateTime measured{};
    Severity risk{Severity::Info};
    QString advice{}; ///< Identifier of the reason of the risk.

    static void describe(auto&& v, auto& s)
    {
        v("protocol", s.protocol);
        v("family", s.family);
        v("address", s.address);
        v("port", s.port);
        v("service", s.service);
        v("process", s.process);
        v("scope", s.scope);
        v("firewall", s.firewall);
        v("external", s.external);
        v("measured", s.measured);
        v("risk", s.risk);
        v("advice", s.advice);
    }
};

/// Connection in progress.
struct Connection
{
    Direction direction{Direction::Out};
    Endpoints ends{};
    QString state{};
    ProcessInfo process{};

    static void describe(auto&& v, auto& s)
    {
        v("direction", s.direction);
        v("ends", s.ends);
        v("state", s.state);
        v("process", s.process);
    }
};

/// Vulnerability of an installed package that uses the network.
struct Vulnerability
{
    QString id{}; ///< CVE when there is one, or the identifier of the advisory.
    QString package{};
    QString installed{};
    QString fixed{};
    QString summary{};
    Severity severity{Severity::Medium};
    double score{0}; ///< CVSS, 0 when unknown.
    double epss{0};  ///< Probability of exploitation within 30 days, from 0 to 1.
    bool exploited{false};
    bool exposed{false}; ///< The package listens on a port.

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("package", s.package);
        v("installed", s.installed);
        v("fixed", s.fixed);
        v("summary", s.summary);
        v("severity", s.severity);
        v("score", s.score);
        v("epss", s.epss);
        v("exploited", s.exploited);
        v("exposed", s.exposed);
    }
};

/// Sequence of packets that opens a port or starts a program.
struct KnockSequence
{
    qint64 id{0};
    QString name{};
    bool enabled{true};
    bool signedPacket{false}; ///< One authenticated packet instead of a sequence.
    QStringList steps{};      ///< "tcp:7000", "udp:8000"… A single UDP port when signed.
    QString secret{};         ///< Key of the signed packet, in hexadecimal.
    int windowSeconds{15};
    int openPort{0}; ///< 0 to open nothing.
    Protocol openProtocol{Protocol::Tcp};
    int openSeconds{60};
    QString program{}; ///< Absolute path. Empty to start nothing.
    QStringList arguments{};
    QString account{QStringLiteral("nobody")};
    QDateTime lastUsed{};

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("name", s.name);
        v("enabled", s.enabled);
        v("signedPacket", s.signedPacket);
        v("steps", s.steps);
        v("secret", s.secret);
        v("windowSeconds", s.windowSeconds);
        v("openPort", s.openPort);
        v("openProtocol", s.openProtocol);
        v("openSeconds", s.openSeconds);
        v("program", s.program);
        v("arguments", s.arguments);
        v("account", s.account);
        v("lastUsed", s.lastUsed);
    }
};

enum class CheckState { Pass, Warning, Fail, Unknown, NotApplicable };
template <> struct EnumNames<CheckState>
{
    static constexpr std::array names{"pass", "warning", "fail", "unknown", "not-applicable"};
};

/// Result of one control of the computer.
struct HostCheck
{
    QString id{};
    QString group{}; ///< "network" or "usb".
    CheckState state{CheckState::Unknown};
    QString value{};
    QString command{}; ///< Manual correction, when there is no automatic one.
    QString fix{};     ///< Identifier for HardeningActions.
    bool fixApplied{false};

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("group", s.group);
        v("state", s.state);
        v("value", s.value);
        v("command", s.command);
        v("fix", s.fix);
        v("fixApplied", s.fixApplied);
    }
};

/// Line of the audit trail.
struct Event
{
    qint64 id{0};
    QDateTime time{};
    QString kind{}; ///< For example "rule.added".
    Severity severity{Severity::Info};
    QString subject{};
    QString user{};
    QString details{};

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("time", s.time);
        v("kind", s.kind);
        v("severity", s.severity);
        v("subject", s.subject);
        v("user", s.user);
        v("details", s.details);
    }
};

/// Name of the service that usually uses a port, or an empty string.
[[nodiscard]] QString serviceName(int port, Protocol protocol);

/// "192.0.2.1:22", "[2001:db8::1]:22" or the address alone.
[[nodiscard]] QString endpointText(const QString& address, int port);

/// True for loopback, link-local, private and multicast addresses.
[[nodiscard]] bool isLocalAddress(const QHostAddress& address);

} // namespace netguard
