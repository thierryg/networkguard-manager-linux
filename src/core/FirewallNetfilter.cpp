/// @file FirewallNetfilter.cpp
/// Engines that write netfilter rules directly: nftables and iptables.
#include "core/Firewall.h"

#include <QTextStream>

namespace netguard {
namespace {

QString firstError(const QString& text)
{
    return text.section(QLatin1Char('\n'), 0, 2);
}

// ---- nftables ------------------------------------------------------------------------

constexpr auto kNftLimit = "limit rate 50/second burst 100 packets ";

QString nftPorts(const QString& ports)
{
    return ports.contains(QLatin1Char(',')) || ports.contains(QLatin1Char('-'))
               ? QStringLiteral("{ %1 }").arg(
                     QString(ports).replace(QLatin1Char(','), QStringLiteral(", ")))
               : ports;
}

/// Conditions of a rule, without its verdict.
Result<QString> nftMatch(const FirewallRule& rule)
{
    QStringList parts;
    if (!rule.interface.isEmpty()) {
        parts << QStringLiteral("%1 \"%2\"")
                     .arg(rule.direction == Direction::In ? QStringLiteral("iifname")
                                                          : QStringLiteral("oifname"),
                          rule.interface);
    }
    if (!rule.user.isEmpty()) {
        const auto id = accountId(rule.user);
        if (!id) {
            return std::unexpected(id.error());
        }
        parts << QStringLiteral("meta skuid %1").arg(*id);
    }
    const QString ip = rule.family == IpFamily::V6 ? QStringLiteral("ip6") : QStringLiteral("ip");
    if (rule.family != IpFamily::Any) {
        parts << QStringLiteral("meta nfproto ") + enumName(rule.family);
    }
    if (!rule.source.isEmpty()) {
        parts << ip + QStringLiteral(" saddr ") + rule.source;
    }
    if (!rule.destination.isEmpty()) {
        parts << ip + QStringLiteral(" daddr ") + rule.destination;
    }
    if (rule.protocol != Protocol::Any) {
        const QString name = rule.protocol == Protocol::Icmpv6 ? QStringLiteral("ipv6-icmp")
                                                               : enumName(rule.protocol);
        parts << QStringLiteral("meta l4proto ") + name;
        if (!rule.sourcePort.isEmpty()) {
            parts << name + QStringLiteral(" sport ") + nftPorts(rule.sourcePort);
        }
        if (!rule.destinationPort.isEmpty()) {
            parts << name + QStringLiteral(" dport ") + nftPorts(rule.destinationPort);
        }
    }
    return parts.join(QLatin1Char(' '));
}

/// Chain that records a packet, then refuses it.
void nftRefusal(QTextStream& out, const char* name, RuleAction action, bool audit)
{
    out << "    chain " << name << " {\n        " << kNftLimit << "log prefix \""
        << (audit ? kLogAudited : kLogDropped) << "\" group " << kLogGroup << " snaplen 256\n";
    if (audit) {
        out << "        counter accept\n";
    } else if (action == RuleAction::Reject) {
        out << "        meta l4proto tcp counter reject with tcp reset\n"
               "        counter reject with icmpx type admin-prohibited\n";
    } else {
        out << "        counter drop\n";
    }
    out << "    }\n";
}

Result<QString> nftScript(const RuleSet& set)
{
    const auto& policy = set.policy;
    const bool audit = policy.mode == FilterMode::Audit;
    QString text;
    QTextStream out(&text);
    // The empty declaration makes the deletion valid when the table does not exist.
    out << "table inet networkguard {}\ndelete table inet networkguard\n\ntable inet networkguard "
           "{\n";
    nftRefusal(out, "refuse", RuleAction::Block, audit);
    nftRefusal(out, "reject_politely", RuleAction::Reject, audit);
    for (const auto direction : {Direction::In, Direction::Out}) {
        const bool in = direction == Direction::In;
        out << "\n    chain " << (in ? "input" : "output") << " {\n"
            << "        type filter hook " << (in ? "input" : "output")
            << " priority -5; policy accept;\n"
            << "        " << (in ? "iifname" : "oifname") << " \"lo\" accept\n";
        // The blacklist comes first: it also stops the connections in progress.
        for (const auto action : {RuleAction::Block, RuleAction::Reject, RuleAction::Allow}) {
            if (action == RuleAction::Allow) {
                out << "        ct state established,related accept\n"
                    // Without these messages IPv6 and the address of the computer stop working.
                    << "        icmpv6 type { nd-router-solicit, nd-router-advert, "
                       "nd-neighbor-solicit, "
                       "nd-neighbor-advert, mld-listener-query, mld-listener-report, "
                       "mld-listener-done, mld2-listener-report } accept\n"
                    << (in ? "        udp sport 67 udp dport 68 accept\n        udp sport 547 udp "
                             "dport 546 accept\n"
                           : "        udp sport 68 udp dport 67 accept\n        udp sport 546 udp "
                             "dport 547 accept\n");
            }
            for (const auto& rule : set.rules) {
                if (rule.direction != direction || rule.action != action) {
                    continue;
                }
                const auto match = nftMatch(rule);
                if (!match) {
                    return std::unexpected(match.error());
                }
                out << "        " << *match << (match->isEmpty() ? "" : " ")
                    << (action == RuleAction::Allow   ? "counter accept"
                        : action == RuleAction::Block ? "goto refuse"
                                                      : "goto reject_politely")
                    << " comment \"rule " << rule.id << "\"\n";
            }
        }
        if (policy.allowPing) {
            out << "        icmp type echo-request accept\n        icmpv6 type echo-request "
                   "accept\n";
        }
        if (policy.allowDiscovery) {
            out << "        udp dport { 1900, 5353 } accept\n";
        }
        const auto action = in ? policy.defaultIn : policy.defaultOut;
        if (action != RuleAction::Allow) {
            out << "        goto " << (action == RuleAction::Block ? "refuse" : "reject_politely")
                << "\n";
        }
        out << "    }\n";
    }
    out << "}\n";
    return text;
}

// ---- iptables ------------------------------------------------------------------------

QString iptPorts(const QString& ports, const char* one, const char* many)
{
    const QString value = QString(ports).replace(QLatin1Char('-'), QLatin1Char(':'));
    return ports.contains(QLatin1Char(','))
               ? QStringLiteral(" -m multiport --%1 %2").arg(QLatin1String(many), value)
               : QStringLiteral(" --%1 %2").arg(QLatin1String(one), value);
}

Result<QString> iptMatch(const FirewallRule& rule, IpFamily family)
{
    QString text;
    if (!rule.interface.isEmpty()) {
        text +=
            (rule.direction == Direction::In ? QStringLiteral(" -i ") : QStringLiteral(" -o ")) +
            rule.interface;
    }
    if (rule.protocol != Protocol::Any) {
        const QString name = rule.protocol == Protocol::Icmpv6 ? QStringLiteral("ipv6-icmp")
                                                               : enumName(rule.protocol);
        text += QStringLiteral(" -p ") + name;
        // Without "-m", older versions do not know the options of the ports.
        if (rule.protocol == Protocol::Tcp || rule.protocol == Protocol::Udp ||
            rule.protocol == Protocol::Sctp) {
            text += QStringLiteral(" -m ") + name;
        }
    }
    if (!rule.source.isEmpty()) {
        text += QStringLiteral(" -s ") + rule.source;
    }
    if (!rule.destination.isEmpty()) {
        text += QStringLiteral(" -d ") + rule.destination;
    }
    if (!rule.sourcePort.isEmpty()) {
        text += iptPorts(rule.sourcePort, "sport", "sports");
    }
    if (!rule.destinationPort.isEmpty()) {
        text += iptPorts(rule.destinationPort, "dport", "dports");
    }
    if (!rule.user.isEmpty()) {
        const auto id = accountId(rule.user);
        if (!id) {
            return std::unexpected(id.error());
        }
        text += QStringLiteral(" -m owner --uid-owner %1").arg(*id);
    }
    Q_UNUSED(family)
    return text;
}

} // namespace

bool NftablesBackend::isAvailable() const
{
    return !m_runner->findExecutable(QStringLiteral("nft")).isEmpty();
}

Result<QString> NftablesBackend::preview(const RuleSet& set) const
{
    return nftScript(set);
}

Status NftablesBackend::load(const QString& script) const
{
    const auto output = m_runner->run({.program = QStringLiteral("nft"),
                                       .arguments = {QStringLiteral("-f"), QStringLiteral("-")},
                                       .input = script.toUtf8()});
    if (!output) {
        return std::unexpected(output.error());
    }
    if (!output->succeeded()) {
        return fail(
            ErrorCode::Process,
            QStringLiteral("nftables refused the rules. The previous ones are still active."),
            firstError(output->errorText()));
    }
    return {};
}

Status NftablesBackend::apply(const RuleSet& set)
{
    const auto script = nftScript(set);
    return script ? load(*script) : std::unexpected(script.error());
}

Status NftablesBackend::clear()
{
    return isAvailable() ? load(QStringLiteral(
                               "table inet networkguard {}\ndelete table inet networkguard\n"))
                         : Status{};
}

Status NftablesBackend::enableTracking(bool enabled)
{
    QString script = QStringLiteral(
        "table inet networkguard_monitor {}\ndelete table inet networkguard_monitor\n");
    if (enabled) {
        script += QStringLiteral("table inet networkguard_monitor {\n"
                                 "    chain input { type filter hook input priority 300; policy "
                                 "accept; ct state new counter; }\n"
                                 "    chain output { type filter hook output priority 300; policy "
                                 "accept; ct state new counter; }\n"
                                 "}\n");
    }
    return load(script);
}

bool IptablesBackend::isAvailable() const
{
    return !m_runner->findExecutable(QStringLiteral("iptables-restore")).isEmpty();
}

Result<QString> IptablesBackend::script(const RuleSet& set, IpFamily family)
{
    const auto& policy = set.policy;
    const bool audit = policy.mode == FilterMode::Audit;
    const bool v6 = family == IpFamily::V6;
    QString text;
    QTextStream out(&text);
    out << "*filter\n:NETGUARD-IN - [0:0]\n:NETGUARD-OUT - [0:0]\n:NETGUARD-REFUSE - "
           "[0:0]\n:NETGUARD-REJECT - [0:0]\n";
    for (const char* chain : {"NETGUARD-REFUSE", "NETGUARD-REJECT"}) {
        out << "-A " << chain
            << " -m limit --limit 50/second --limit-burst 100 -j NFLOG --nflog-group " << kLogGroup
            << " --nflog-prefix \"" << (audit ? kLogAudited : kLogDropped) << "\"\n";
        if (audit) {
            out << "-A " << chain << " -j RETURN\n";
        } else if (QLatin1String(chain) == QLatin1String("NETGUARD-REJECT")) {
            out << "-A " << chain << " -p tcp -j REJECT --reject-with tcp-reset\n-A " << chain
                << " -j REJECT --reject-with "
                << (v6 ? "icmp6-adm-prohibited" : "icmp-admin-prohibited") << "\n";
        } else {
            out << "-A " << chain << " -j DROP\n";
        }
    }
    for (const auto direction : {Direction::In, Direction::Out}) {
        const bool in = direction == Direction::In;
        const QString chain =
            in ? QStringLiteral("-A NETGUARD-IN") : QStringLiteral("-A NETGUARD-OUT");
        // RETURN rather than ACCEPT: the other rules of the computer are still read.
        out << chain << (in ? " -i" : " -o") << " lo -j RETURN\n";
        for (const auto action : {RuleAction::Block, RuleAction::Reject, RuleAction::Allow}) {
            if (action == RuleAction::Allow) {
                out << chain << " -m conntrack --ctstate ESTABLISHED,RELATED -j RETURN\n";
                if (v6) {
                    for (const int type : {130, 131, 132, 133, 134, 135, 136, 143}) {
                        out << chain << " -p ipv6-icmp --icmpv6-type " << type << " -j RETURN\n";
                    }
                    out << chain << " -p udp -m udp"
                        << (in ? " --sport 547 --dport 546" : " --sport 546 --dport 547")
                        << " -j RETURN\n";
                } else {
                    out << chain << " -p udp -m udp"
                        << (in ? " --sport 67 --dport 68" : " --sport 68 --dport 67")
                        << " -j RETURN\n";
                }
            }
            for (const auto& rule : set.rules) {
                if (rule.direction != direction || rule.action != action ||
                    (rule.family != IpFamily::Any && rule.family != family)) {
                    continue;
                }
                const auto match = iptMatch(rule, family);
                if (!match) {
                    return std::unexpected(match.error());
                }
                out << chain << *match << " -m comment --comment \"rule " << rule.id << "\" "
                    << (action == RuleAction::Allow   ? "-j RETURN"
                        : action == RuleAction::Block ? "-g NETGUARD-REFUSE"
                                                      : "-g NETGUARD-REJECT")
                    << "\n";
            }
        }
        if (policy.allowPing) {
            out << chain << (v6 ? " -p ipv6-icmp --icmpv6-type 128" : " -p icmp --icmp-type 8")
                << " -j RETURN\n";
        }
        if (policy.allowDiscovery) {
            out << chain << " -p udp -m udp -m multiport --dports 1900,5353 -j RETURN\n";
        }
        const auto action = in ? policy.defaultIn : policy.defaultOut;
        if (action != RuleAction::Allow) {
            out << chain
                << (action == RuleAction::Block ? " -g NETGUARD-REFUSE\n"
                                                : " -g NETGUARD-REJECT\n");
        }
    }
    return text;
}

Result<QString> IptablesBackend::preview(const RuleSet& set) const
{
    const auto v4 = script(set, IpFamily::V4);
    const auto v6 = script(set, IpFamily::V6);
    if (!v4 || !v6) {
        return std::unexpected(v4 ? v6.error() : v4.error());
    }
    return QStringLiteral("# iptables-restore --noflush\n%1COMMIT\n\n# ip6tables-restore "
                          "--noflush\n%2COMMIT\n")
        .arg(*v4, *v6);
}

bool IptablesBackend::hasJump(const QString& program, const QString& chain,
                              const QString& target) const
{
    const auto output =
        m_runner->run({.program = program,
                       .arguments = {QStringLiteral("-w"), QStringLiteral("5"),
                                     QStringLiteral("-C"), chain, QStringLiteral("-j"), target}});
    return output && output->succeeded();
}

Status IptablesBackend::apply(const RuleSet& set)
{
    for (const auto family : {IpFamily::V4, IpFamily::V6}) {
        const QString program =
            family == IpFamily::V4 ? QStringLiteral("iptables") : QStringLiteral("ip6tables");
        auto text = script(set, family);
        if (!text) {
            return std::unexpected(text.error());
        }
        for (const auto& [chain, target] :
             {std::pair{"INPUT", "NETGUARD-IN"}, std::pair{"OUTPUT", "NETGUARD-OUT"}}) {
            if (!hasJump(program, QLatin1String(chain), QLatin1String(target))) {
                *text += QStringLiteral("-I %1 1 -j %2\n")
                             .arg(QLatin1String(chain), QLatin1String(target));
            }
        }
        *text += QStringLiteral("COMMIT\n");
        const auto output =
            m_runner->run({.program = program + QStringLiteral("-restore"),
                           .arguments = {QStringLiteral("--noflush"), QStringLiteral("--wait"),
                                         QStringLiteral("5")},
                           .input = text->toUtf8()});
        if (!output) {
            return std::unexpected(output.error());
        }
        if (!output->succeeded()) {
            return fail(
                ErrorCode::Process,
                QStringLiteral("iptables refused the rules. The previous ones are still active."),
                firstError(output->errorText()));
        }
    }
    return {};
}

Status IptablesBackend::clear()
{
    if (!isAvailable()) {
        return {};
    }
    for (const auto& program : {QStringLiteral("iptables"), QStringLiteral("ip6tables")}) {
        const auto run = [&](const QStringList& arguments) {
            return m_runner->run(
                {.program = program,
                 .arguments = QStringList{QStringLiteral("-w"), QStringLiteral("5")} + arguments});
        };
        for (const auto& [chain, target] :
             {std::pair{"INPUT", "NETGUARD-IN"}, std::pair{"OUTPUT", "NETGUARD-OUT"}}) {
            if (hasJump(program, QLatin1String(chain), QLatin1String(target))) {
                (void)run({QStringLiteral("-D"), QLatin1String(chain), QStringLiteral("-j"),
                           QLatin1String(target)});
            }
            if (hasJump(program, QLatin1String(chain), QLatin1String(target))) {
                return fail(ErrorCode::Process,
                            QStringLiteral("The rules of iptables could not be removed."),
                            QLatin1String(target));
            }
        }
        // All of them are emptied first, because they refer to each other. A failure
        // means that the chain does not exist.
        for (const char* option : {"-F", "-X"}) {
            for (const char* chain :
                 {"NETGUARD-IN", "NETGUARD-OUT", "NETGUARD-REFUSE", "NETGUARD-REJECT"}) {
                (void)run({QLatin1String(option), QLatin1String(chain)});
            }
        }
    }
    return {};
}

} // namespace netguard
