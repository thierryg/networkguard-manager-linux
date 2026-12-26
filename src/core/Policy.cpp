#include "core/Policy.h"

#include <QRegularExpression>

namespace netguard {
namespace {

bool hasPorts(Protocol protocol)
{
    return protocol == Protocol::Tcp || protocol == Protocol::Udp || protocol == Protocol::Sctp;
}

std::unexpected<Error> invalid(const QString& message)
{
    return fail(ErrorCode::InvalidArgument, message);
}

bool networkContains(const QString& network, const QString& address)
{
    if (network.isEmpty()) {
        return true;
    }
    const QHostAddress host(address);
    const auto subnet = QHostAddress::parseSubnet(network);
    return !host.isNull() && host.protocol() == subnet.first.protocol() && host.isInSubnet(subnet);
}

bool portsContain(const QString& ports, int port)
{
    if (ports.isEmpty()) {
        return true;
    }
    return std::ranges::any_of(ports.split(QLatin1Char(',')), [port](const QString& item) {
        const int first = item.section(QLatin1Char('-'), 0, 0).toInt();
        const int last = item.section(QLatin1Char('-'), -1).toInt();
        return port >= first && port <= last;
    });
}

} // namespace

Status Policy::validate() const
{
    const auto inside = [](int value, int low, int high) { return value >= low && value <= high; };
    if (!inside(autoBlockMinutes, 0, 10080) || !inside(retentionDays, 1, 3650) ||
        !inside(cveUpdateHours, 0, 24 * 31)) {
        return invalid(QStringLiteral("A duration is out of range."));
    }
    static const QRegularExpression backendName(QStringLiteral("^[a-z]{0,16}$"));
    if (!backendName.match(backend).hasMatch()) {
        return invalid(QStringLiteral("Unknown filtering engine."));
    }
    for (const auto& text : {noticeBefore, noticeAfter}) {
        const bool control = std::ranges::any_of(text, [](QChar c) {
            return c.category() == QChar::Other_Control && c != QLatin1Char('\n') &&
                   c != QLatin1Char('\t');
        });
        // Control characters could change the terminal of the person who connects.
        if (text.size() > 2000 || control) {
            return invalid(
                QStringLiteral("The SSH notice is too long or contains control characters."));
        }
    }
    return {};
}

Result<QString> normalizeNetwork(const QString& text)
{
    const QString trimmed = text.trimmed();
    if (trimmed.isEmpty() || trimmed == QLatin1String("any")) {
        return QString();
    }
    static const QRegularExpression allowed(QStringLiteral("^[0-9A-Fa-f:.]+(/[0-9]{1,3})?$"));
    const QHostAddress address(trimmed.section(QLatin1Char('/'), 0, 0));
    const int maximum = address.protocol() == QAbstractSocket::IPv6Protocol ? 128 : 32;
    const bool hasPrefix = trimmed.contains(QLatin1Char('/'));
    const int prefix = hasPrefix ? trimmed.section(QLatin1Char('/'), 1).toInt() : maximum;
    // An IPv4 address must be complete: Qt would read "10.1" as 10.0.0.1.
    const bool complete = address.protocol() == QAbstractSocket::IPv6Protocol ||
                          trimmed.section(QLatin1Char('/'), 0, 0).count(QLatin1Char('.')) == 3;
    if (!allowed.match(trimmed).hasMatch() || address.isNull() || prefix > maximum || !complete) {
        return invalid(
            QStringLiteral("\"%1\" is not an IP address or a network.").arg(trimmed.left(64)));
    }
    if (prefix == 0) {
        return invalid(QStringLiteral("Leave the address empty to accept any address."));
    }
    if (prefix == maximum) {
        return address.toString();
    }
    const auto subnet =
        QHostAddress::parseSubnet(address.toString() + QLatin1Char('/') + QString::number(prefix));
    return subnet.first.toString() + QLatin1Char('/') + QString::number(subnet.second);
}

Result<QString> normalizePorts(const QString& text)
{
    QStringList result;
    const QString trimmed = text.simplified().remove(QLatin1Char(' '));
    if (trimmed.isEmpty() || trimmed == QLatin1String("any")) {
        return QString();
    }
    static const QRegularExpression item(QStringLiteral("^([0-9]{1,5})(?:[-:]([0-9]{1,5}))?$"));
    for (const auto& part : trimmed.split(QLatin1Char(','))) {
        const auto match = item.match(part);
        const int first = match.captured(1).toInt();
        const int last = match.captured(2).isEmpty() ? first : match.captured(2).toInt();
        if (!match.hasMatch() || first < 1 || last > 65535 || first > last) {
            return invalid(QStringLiteral("\"%1\" is not a port, a range or a list of ports.")
                               .arg(text.left(64)));
        }
        result.append(first == last ? QString::number(first)
                                    : QStringLiteral("%1-%2").arg(first).arg(last));
    }
    if (result.size() > 15) { // Limit of the multiport module of iptables.
        return invalid(QStringLiteral("A rule accepts at most 15 ports or ranges."));
    }
    result.removeDuplicates();
    return result.join(QLatin1Char(','));
}

Result<FirewallRule> normalizeRule(FirewallRule rule)
{
    for (auto* network : {&rule.source, &rule.destination}) {
        auto normalized = normalizeNetwork(*network);
        if (!normalized) {
            return std::unexpected(normalized.error());
        }
        *network = *normalized;
        if (!network->isEmpty()) {
            const auto family = network->contains(QLatin1Char(':')) ? IpFamily::V6 : IpFamily::V4;
            if (rule.family != IpFamily::Any && rule.family != family) {
                return invalid(
                    QStringLiteral("The addresses of the rule do not have the same IP version."));
            }
            rule.family = family;
        }
    }
    if (rule.protocol == Protocol::Quic) {
        if (!rule.sourcePort.isEmpty()) {
            return invalid(QStringLiteral("A rule for QUIC cannot have a source port."));
        }
        if (rule.destinationPort.isEmpty()) {
            rule.destinationPort = QStringLiteral("443");
        }
        rule.protocol = Protocol::Udp;
    }
    for (auto* ports : {&rule.sourcePort, &rule.destinationPort}) {
        auto normalized = normalizePorts(*ports);
        if (!normalized) {
            return std::unexpected(normalized.error());
        }
        *ports = *normalized;
        if (!ports->isEmpty() && !hasPorts(rule.protocol)) {
            return invalid(QStringLiteral("A port needs the protocol TCP, UDP or SCTP."));
        }
    }
    if (rule.protocol == Protocol::Arp || rule.protocol == Protocol::Other) {
        return invalid(QStringLiteral("The firewall cannot filter this protocol by name."));
    }
    if ((rule.protocol == Protocol::Icmp && rule.family == IpFamily::V6) ||
        (rule.protocol == Protocol::Icmpv6 && rule.family == IpFamily::V4)) {
        return invalid(QStringLiteral("This protocol does not exist in this IP version."));
    }
    if (rule.protocol == Protocol::Icmp) {
        rule.family = IpFamily::V4;
    } else if (rule.protocol == Protocol::Icmpv6) {
        rule.family = IpFamily::V6;
    }
    rule.interface = rule.interface.trimmed();
    static const QRegularExpression interfaceName(
        QStringLiteral("^[A-Za-z0-9_][A-Za-z0-9_.@-]{0,14}$"));
    if (!rule.interface.isEmpty() && !interfaceName.match(rule.interface).hasMatch()) {
        return invalid(QStringLiteral("The name of the network interface is not valid."));
    }
    rule.user = rule.user.trimmed();
    static const QRegularExpression accountName(QStringLiteral("^[a-z_][a-z0-9_-]{0,31}$"));
    if (!rule.user.isEmpty() &&
        (rule.direction != Direction::Out || !accountName.match(rule.user).hasMatch())) {
        return invalid(QStringLiteral(
            "A user can only be chosen for outgoing flows, by the name of the account."));
    }
    rule.comment = rule.comment.simplified().left(200);
    if (rule.lifetime == Lifetime::Temporary && !rule.expires.isValid()) {
        return invalid(QStringLiteral("A temporary rule needs an end."));
    }
    if (rule.lifetime != Lifetime::Temporary) {
        rule.expires = {};
    }
    return rule;
}

bool matches(const FirewallRule& rule, Direction direction, const Endpoints& ends,
             const QString& interface)
{
    const auto protocol = ends.protocol == Protocol::Quic ? Protocol::Udp : ends.protocol;
    return rule.direction == direction &&
           (rule.protocol == Protocol::Any || rule.protocol == protocol) &&
           (rule.family == IpFamily::Any || rule.family == ends.family) &&
           (rule.interface.isEmpty() || interface.isEmpty() || rule.interface == interface) &&
           networkContains(rule.source, ends.source) &&
           networkContains(rule.destination, ends.destination) &&
           portsContain(rule.sourcePort, ends.sourcePort) &&
           portsContain(rule.destinationPort, ends.destinationPort);
}

RuleAction evaluate(const RuleSet& set, Direction direction, const Endpoints& ends,
                    const QString& interface)
{
    for (const auto& rule : set.rules) {
        if (rule.action != RuleAction::Allow && matches(rule, direction, ends, interface)) {
            return rule.action;
        }
    }
    for (const auto& rule : set.rules) {
        if (rule.action == RuleAction::Allow && matches(rule, direction, ends, interface)) {
            return RuleAction::Allow;
        }
    }
    if (set.policy.allowPing &&
        (ends.protocol == Protocol::Icmp || ends.protocol == Protocol::Icmpv6)) {
        return RuleAction::Allow;
    }
    if (set.policy.allowDiscovery && ends.protocol == Protocol::Udp &&
        (ends.destinationPort == 5353 || ends.destinationPort == 1900)) {
        return RuleAction::Allow;
    }
    return direction == Direction::In ? set.policy.defaultIn : set.policy.defaultOut;
}

FirewallRule ruleForFlow(const BlockedFlow& flow, RuleAction action, const DecisionScope& scope)
{
    FirewallRule rule;
    rule.direction = flow.direction;
    rule.action = action;
    rule.protocol = flow.ends.protocol == Protocol::Other || flow.ends.protocol == Protocol::Arp
                        ? Protocol::Any
                        : flow.ends.protocol;
    rule.family = flow.ends.family;
    if (scope.address) {
        (flow.direction == Direction::In ? rule.source : rule.destination) = flow.remote();
    }
    if (scope.port && flow.ends.destinationPort > 0 &&
        (hasPorts(rule.protocol) || rule.protocol == Protocol::Quic)) {
        rule.destinationPort = QString::number(flow.ends.destinationPort);
    }
    rule.lifetime = scope.lifetime;
    if (scope.lifetime == Lifetime::Temporary) {
        rule.expires =
            QDateTime::currentDateTime().addSecs(60LL * std::clamp(scope.minutes, 1, 10080));
    }
    rule.origin = QStringLiteral("decision");
    rule.comment = flow.hostname.isEmpty() ? flow.process.name : flow.hostname;
    return rule;
}

} // namespace netguard
