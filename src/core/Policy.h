/// @file Policy.h
/// Settings of the protection and evaluation of the rules.
#pragma once

#include "core/Result.h"
#include "core/Types.h"

namespace netguard {

/// Effect of the firewall.
enum class FilterMode {
    Enforce, ///< Refused flows are blocked.
    Audit,   ///< Refused flows are recorded, but accepted.
};
template <> struct EnumNames<FilterMode>
{
    static constexpr std::array names{"enforce", "audit"};
};

/// Settings that an administrator can change.
struct Policy
{
    bool firewallEnabled{false}; ///< Changed only by the dedicated requests.
    QString backend{};           ///< Empty until one is chosen for this computer.
    FilterMode mode{FilterMode::Enforce};
    RuleAction defaultIn{RuleAction::Block};
    RuleAction defaultOut{RuleAction::Allow};
    bool allowPing{true};
    bool allowDiscovery{true}; ///< mDNS and SSDP on the local network.
    int autoBlockMinutes{0};   ///< Blocks the source of a serious attack. 0 for never.
    bool deepInspection{true}; ///< Also reads the content of TCP connections.
    bool resolveNames{true};
    bool accessLog{true};
    int retentionDays{30};
    int cveUpdateHours{24};           ///< 0 for never.
    bool onlineVulnerabilities{true}; ///< Sends the names and versions of packages to OSV.
    bool sshNotice{false};
    QString noticeBefore{QStringLiteral(
        "Authorized access only. This computer is monitored and protected in real time.\n"
        "Every connection is recorded.")};
    QString noticeAfter{QStringLiteral("This computer is monitored and protected in real time. "
                                       "Your network activity is recorded.")};

    static void describe(auto&& v, auto& s)
    {
        v("firewallEnabled", s.firewallEnabled);
        v("backend", s.backend);
        v("mode", s.mode);
        v("defaultIn", s.defaultIn);
        v("defaultOut", s.defaultOut);
        v("allowPing", s.allowPing);
        v("allowDiscovery", s.allowDiscovery);
        v("autoBlockMinutes", s.autoBlockMinutes);
        v("deepInspection", s.deepInspection);
        v("resolveNames", s.resolveNames);
        v("accessLog", s.accessLog);
        v("retentionDays", s.retentionDays);
        v("cveUpdateHours", s.cveUpdateHours);
        v("onlineVulnerabilities", s.onlineVulnerabilities);
        v("sshNotice", s.sshNotice);
        v("noticeBefore", s.noticeBefore);
        v("noticeAfter", s.noticeAfter);
    }
    /// Refuses values that are out of range.
    [[nodiscard]] Status validate() const;
};

/// Everything that a filtering engine has to apply.
struct RuleSet
{
    Policy policy{};
    QList<FirewallRule> rules{}; ///< Only those that are enabled and valid now.
};

/// Verifies a rule and writes its fields in their canonical form. Every engine relies
/// on it: no text of the user reaches a configuration without passing here.
[[nodiscard]] Result<FirewallRule> normalizeRule(FirewallRule rule);

/// Address or network in canonical form, for example "192.0.2.0/24".
[[nodiscard]] Result<QString> normalizeNetwork(const QString& text);
/// List of ports and ranges in canonical form, for example "80,8000-8100".
[[nodiscard]] Result<QString> normalizePorts(const QString& text);

/// True when a flow corresponds to a rule. The user of the flow is not compared.
[[nodiscard]] bool matches(const FirewallRule& rule, Direction direction, const Endpoints& ends,
                           const QString& interface = {});

/// Verdict of a set of rules for a new connection. Blocking rules come first.
[[nodiscard]] RuleAction evaluate(const RuleSet& set, Direction direction, const Endpoints& ends,
                                  const QString& interface = {});

/// Criteria that a decision about a flow can keep.
struct DecisionScope
{
    bool address{true}; ///< Only this remote computer.
    bool port{true};    ///< Only this service.
    Lifetime lifetime{Lifetime::Permanent};
    int minutes{10}; ///< For a temporary decision.

    static void describe(auto&& v, auto& s)
    {
        v("address", s.address);
        v("port", s.port);
        v("lifetime", s.lifetime);
        v("minutes", s.minutes);
    }
};

/// Rule that corresponds to the decision of the user about a flow.
[[nodiscard]] FirewallRule ruleForFlow(const BlockedFlow& flow, RuleAction action,
                                       const DecisionScope& scope);

} // namespace netguard
