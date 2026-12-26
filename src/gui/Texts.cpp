#include "gui/Texts.h"

#include "gui/CatalogTexts.h"
#include "gui/Theme.h"

namespace netguard {
namespace {

struct Entry
{
    const char* id;
    const char* title;
    const char* explanation{nullptr};
};

constexpr Entry kChecks[] = {
    {"network.firewall", QT_TRANSLATE_NOOP("netguard::Texts", "Active firewall"),
     QT_TRANSLATE_NOOP("netguard::Texts", "Without a firewall, every program that waits for "
                                          "connections can be reached from the network.")},
    {"network.exposed-services",
     QT_TRANSLATE_NOOP("netguard::Texts", "Sensitive services reachable from the network"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "Databases, shared folders and unencrypted services should only answer to "
                       "this computer. The page \"Ports\" lists them.")},
    {"network.vulnerabilities",
     QT_TRANSLATE_NOOP("netguard::Texts", "Known vulnerabilities of the network programs"),
     QT_TRANSLATE_NOOP(
         "netguard::Texts",
         "Install the updates of the system. The page \"Threats\" gives the details.")},
    {"network.syn-cookies", QT_TRANSLATE_NOOP("netguard::Texts", "Protection against SYN floods"),
     QT_TRANSLATE_NOOP(
         "netguard::Texts",
         "The kernel keeps accepting real connections during a flood of false ones.")},
    {"network.redirects", QT_TRANSLATE_NOOP("netguard::Texts", "Redirections of routes refused"),
     QT_TRANSLATE_NOOP(
         "netguard::Texts",
         "Another computer of the network could otherwise send your traffic through itself.")},
    {"network.source-routing", QT_TRANSLATE_NOOP("netguard::Texts", "Source routing refused"),
     QT_TRANSLATE_NOOP("netguard::Texts", "The sender of a packet should never choose its path.")},
    {"network.spoofing", QT_TRANSLATE_NOOP("netguard::Texts", "Forged source addresses refused"),
     QT_TRANSLATE_NOOP("netguard::Texts", "The kernel verifies that an answer would leave through "
                                          "the interface where the packet arrived.")},
    {"network.broadcast-ping", QT_TRANSLATE_NOOP("netguard::Texts", "No answer to broadcast pings"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "This computer cannot be used to amplify a Smurf attack.")},
    {"network.arp", QT_TRANSLATE_NOOP("netguard::Texts", "ARP answers limited to each interface"),
     QT_TRANSLATE_NOOP(
         "netguard::Texts",
         "Prevents another network from learning or taking the addresses of this computer.")},
    {"network.rare-protocols",
     QT_TRANSLATE_NOOP("netguard::Texts", "Rare network protocols disabled"),
     QT_TRANSLATE_NOOP("netguard::Texts", "DCCP, TIPC, RDS and similar protocols had serious "
                                          "vulnerabilities, and almost nobody uses them.")},
    {"network.forwarding", QT_TRANSLATE_NOOP("netguard::Texts", "No routing between networks"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "This computer passes traffic from one network to another. This is only "
                       "useful for a router, a VPN server or containers.")},
    {"ssh.root-login", QT_TRANSLATE_NOOP("netguard::Texts", "SSH: no direct login as root"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "An attacker knows this name. Log in with your account, then use sudo.")},
    {"ssh.passwords", QT_TRANSLATE_NOOP("netguard::Texts", "SSH: keys instead of passwords"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "A password can be guessed by repeated attempts, a key cannot.")},
    {"usb.usbguard", QT_TRANSLATE_NOOP("netguard::Texts", "USBGuard active"),
     QT_TRANSLATE_NOOP("netguard::Texts", "Without it, any USB device is accepted, including a "
                                          "false keyboard that types commands.")},
    {"usb.new-devices",
     QT_TRANSLATE_NOOP("netguard::Texts", "New USB devices wait for an authorization"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "Every controller accepts the new devices at once. USBGuard changes this "
                       "safely, without blocking your keyboard.")},
    {"usb.rare-drivers", QT_TRANSLATE_NOOP("netguard::Texts", "Rare USB drivers disabled"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "A forged device can load these old drivers and attack their errors.")},
    {"usb.programs", QT_TRANSLATE_NOOP("netguard::Texts", "No program starts from a USB drive"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "The drives are mounted without the right to execute files.")},
    {"usb.kernel-settings",
     QT_TRANSLATE_NOOP("netguard::Texts", "Limited actions for an injected keyboard"),
     QT_TRANSLATE_NOOP("netguard::Texts", "Restricts the system keys and the information of the "
                                          "kernel that an attack by USB can use.")},
    {"usb.thunderbolt", QT_TRANSLATE_NOOP("netguard::Texts", "Thunderbolt devices controlled"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "A Thunderbolt or USB4 device can otherwise read the memory directly.")},
    {"usb.iommu", QT_TRANSLATE_NOOP("netguard::Texts", "Memory protected by an IOMMU"),
     QT_TRANSLATE_NOOP(
         "netguard::Texts",
         "Enable VT-d or AMD-Vi in the firmware. It limits the memory that a device can read.")},
    {"usb.kernel-lockdown", QT_TRANSLATE_NOOP("netguard::Texts", "Kernel locked down"),
     QT_TRANSLATE_NOOP("netguard::Texts", "Even an administrator cannot modify the running kernel. "
                                          "Secure Boot usually enables it.")},
    {"usb.secure-boot", QT_TRANSLATE_NOOP("netguard::Texts", "Secure Boot active"),
     QT_TRANSLATE_NOOP(
         "netguard::Texts",
         "The computer refuses to start from a modified system or from an unknown USB drive.")},
};

constexpr Entry kFixes[] = {
    {"network-settings",
     QT_TRANSLATE_NOOP("netguard::Texts", "Safe values for the network stack of the kernel")},
    {"network-protocols",
     QT_TRANSLATE_NOOP("netguard::Texts", "Prevents the loading of the rare protocols")},
    {"usb-modules",
     QT_TRANSLATE_NOOP("netguard::Texts", "Prevents the loading of the rare USB drivers")},
    {"usb-mount-options",
     QT_TRANSLATE_NOOP("netguard::Texts", "Mounts the USB drives without the right to execute")},
    {"usb-kernel-settings",
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "Restricts the system keys and the information of the kernel")},
};

constexpr Entry kEvents[] = {
    {"firewall.enabled",
     QT_TRANSLATE_NOOP("netguard::Texts", "Firewall activated, waiting for the confirmation")},
    {"firewall.confirmed", QT_TRANSLATE_NOOP("netguard::Texts", "Firewall confirmed")},
    {"firewall.reverted",
     QT_TRANSLATE_NOOP("netguard::Texts", "Firewall undone: nobody confirmed it")},
    {"firewall.disabled", QT_TRANSLATE_NOOP("netguard::Texts", "Firewall disabled")},
    {"firewall.failed", QT_TRANSLATE_NOOP("netguard::Texts", "The firewall could not be applied")},
    {"firewall.engine", QT_TRANSLATE_NOOP("netguard::Texts", "Filtering engine changed")},
    {"firewall.installing",
     QT_TRANSLATE_NOOP("netguard::Texts", "Installation of a filtering engine")},
    {"rule.added", QT_TRANSLATE_NOOP("netguard::Texts", "Rule added")},
    {"rule.removed", QT_TRANSLATE_NOOP("netguard::Texts", "Rule removed")},
    {"rule.enabled", QT_TRANSLATE_NOOP("netguard::Texts", "Rule enabled")},
    {"rule.disabled", QT_TRANSLATE_NOOP("netguard::Texts", "Rule disabled")},
    {"policy.changed", QT_TRANSLATE_NOOP("netguard::Texts", "Settings changed")},
    {"notice.failed",
     QT_TRANSLATE_NOOP("netguard::Texts", "The SSH notice could not be installed")},
    {"update.finished", QT_TRANSLATE_NOOP("netguard::Texts", "Vulnerabilities updated")},
    {"update.failed",
     QT_TRANSLATE_NOOP("netguard::Texts", "The update of the vulnerabilities failed")},
    {"fix.applied", QT_TRANSLATE_NOOP("netguard::Texts", "Correction applied")},
    {"fix.reverted", QT_TRANSLATE_NOOP("netguard::Texts", "Correction undone")},
    {"knock.saved", QT_TRANSLATE_NOOP("netguard::Texts", "Port knocking sequence saved")},
    {"knock.removed", QT_TRANSLATE_NOOP("netguard::Texts", "Port knocking sequence removed")},
    {"knock.accepted", QT_TRANSLATE_NOOP("netguard::Texts", "Port knocking sequence recognized")},
    {"knock.failed", QT_TRANSLATE_NOOP("netguard::Texts", "Port knocking: the action failed")},
};

constexpr Entry kAdvice[] = {
    {"local", QT_TRANSLATE_NOOP("netguard::Texts", "Only for this computer")},
    {"reachable", QT_TRANSLATE_NOOP("netguard::Texts", "Reachable from the network")},
    {"remote-access",
     QT_TRANSLATE_NOOP("netguard::Texts", "Remote access: use keys rather than passwords")},
    {"clear-text",
     QT_TRANSLATE_NOOP("netguard::Texts", "Unencrypted: passwords can be read on the network")},
    {"internal-service",
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "Internal service: it should only answer to this computer")},
    {"local-network-service",
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "Useful on the local network, dangerous on the Internet")},
};

constexpr Entry kReasons[] = {
    {"attacker", QT_TRANSLATE_NOOP("netguard::Texts",
                                   "This computer already attacked yours during the last 7 days")},
    {"temporary-program",
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "The program is in a temporary directory, as malware often is")},
    {"deleted-program",
     QT_TRANSLATE_NOOP(
         "netguard::Texts",
         "The file of the program was deleted while it runs (this also happens after an update)")},
    {"suspicious-port",
     QT_TRANSLATE_NOOP("netguard::Texts", "This port is often used by remote control tools")},
    {"internal-protocol-to-internet",
     QT_TRANSLATE_NOOP("netguard::Texts", "This protocol should never leave the local network")},
    {"targeted-service",
     QT_TRANSLATE_NOOP("netguard::Texts", "Attackers often look for this service")},
    {"internet", QT_TRANSLATE_NOOP("netguard::Texts", "The remote computer is on the Internet")},
    {"announcement",
     QT_TRANSLATE_NOOP("netguard::Texts", "Announcement to the whole network, usually harmless")},
};

constexpr Entry kBackends[] = {
    {"nftables", QT_TRANSLATE_NOOP("netguard::Texts", "nftables"),
     QT_TRANSLATE_NOOP("netguard::Texts", "Current engine of Linux. Every rule changes in one "
                                          "operation. All functions are available.")},
    {"iptables", QT_TRANSLATE_NOOP("netguard::Texts", "iptables"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "Older engine, for systems and tools that still use it.")},
    {"ufw", QT_TRANSLATE_NOOP("netguard::Texts", "UFW"),
     QT_TRANSLATE_NOOP("netguard::Texts", "Usual firewall of Ubuntu and Linux Mint. Your existing "
                                          "UFW rules are kept. No audit mode.")},
    {"firewalld", QT_TRANSLATE_NOOP("netguard::Texts", "firewalld"),
     QT_TRANSLATE_NOOP("netguard::Texts", "Usual firewall of Fedora and Red Hat. Your zones are "
                                          "kept. No rule by interface or by account.")},
    {"ebpf", QT_TRANSLATE_NOOP("netguard::Texts", "eBPF"),
     QT_TRANSLATE_NOOP("netguard::Texts",
                       "Program inside the kernel, before the other engines. At most 64 rules in "
                       "each direction. Containers are filtered too.")},
};

// Messages of the service, which speaks English.
constexpr const char* kErrors[] = {
    QT_TRANSLATE_NOOP("netguard::Texts", "Administrator rights are required."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The NetworkGuard Manager service does not answer."),
    QT_TRANSLATE_NOOP("netguard::Texts", "This flow is not in the list anymore."),
    QT_TRANSLATE_NOOP("netguard::Texts",
                      "Keep at least the address or the port: this rule would accept everything."),
    QT_TRANSLATE_NOOP("netguard::Texts", "This rule does not exist anymore."),
    QT_TRANSLATE_NOOP("netguard::Texts", "This sequence does not exist anymore."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The firewall is already active."),
    QT_TRANSLATE_NOOP(
        "netguard::Texts",
        "Nothing waits for a confirmation. The firewall may have been undone already."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The filtering engine is not installed."),
    QT_TRANSLATE_NOOP("netguard::Texts",
                      "This engine has no audit mode. Choose nftables to use it."),
    QT_TRANSLATE_NOOP("netguard::Texts", "Another change of the firewall is not finished."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The engine is still missing after its installation."),
    QT_TRANSLATE_NOOP("netguard::Texts",
                      "nftables refused the rules. The previous ones are still active."),
    QT_TRANSLATE_NOOP("netguard::Texts",
                      "iptables refused the rules. The previous ones are still active."),
    QT_TRANSLATE_NOOP("netguard::Texts", "UFW has no audit mode. Choose nftables to use it."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The simulated external computer could not be created."),
    QT_TRANSLATE_NOOP("netguard::Texts", "A measure is already running."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The update is already running."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The OpenSSH server is not installed on this computer."),
    QT_TRANSLATE_NOOP("netguard::Texts", "sshd refused its new configuration, which was removed."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The program needs an absolute path."),
    QT_TRANSLATE_NOOP("netguard::Texts",
                      "Only root must be able to modify the program and its directories."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The sequence needs a name of at most 60 characters."),
    QT_TRANSLATE_NOOP("netguard::Texts", "A signed packet uses exactly one UDP port."),
    QT_TRANSLATE_NOOP("netguard::Texts", "A sequence needs between 3 and 10 steps."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The ports must not be in ascending or descending order: "
                                         "a port scan would open the access."),
    QT_TRANSLATE_NOOP("netguard::Texts", "A duration or a port is out of range."),
    QT_TRANSLATE_NOOP("netguard::Texts", "Choose a port to open, a program to start, or both."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The service could not be started."),
    QT_TRANSLATE_NOOP("netguard::Texts", "Another user runs this service."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The arguments must be a JSON object."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The caller cannot be identified."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The database could not be modified."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The database is not usable."),
    QT_TRANSLATE_NOOP("netguard::Texts",
                      "The eBPF engine can block a flow, but not send a refusal."),
    QT_TRANSLATE_NOOP(
        "netguard::Texts",
        "The eBPF engine was not built. Install clang and libbpf, then install the program again."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The measure of the ports is incomplete."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The measure of the ports is not available."),
    QT_TRANSLATE_NOOP("netguard::Texts", "The rules of iptables could not be removed."),
    QT_TRANSLATE_NOOP("netguard::Texts", "This engine cannot be installed automatically."),
    QT_TRANSLATE_NOOP("netguard::Texts", "Unknown correction."),
    QT_TRANSLATE_NOOP("netguard::Texts", "Unknown filtering engine."),
};

template <std::size_t Size> const Entry* find(const Entry (&entries)[Size], const QString& id)
{
    const auto* found = std::ranges::find_if(
        entries, [&id](const auto& entry) { return id == QLatin1String(entry.id); });
    return found == std::end(entries) ? nullptr : found;
}
template <std::size_t Size> QStringList ids(const Entry (&entries)[Size])
{
    QStringList result;
    for (const auto& entry : entries) {
        result.append(QLatin1String(entry.id));
    }
    return result;
}

} // namespace

QString Texts::severity(Severity value)
{
    switch (value) {
    case Severity::Info:
        return tr("Information");
    case Severity::Low:
        return tr("Low");
    case Severity::Medium:
        return tr("Medium");
    case Severity::High:
        return tr("High");
    case Severity::Critical:
        return tr("Critical");
    }
    return {};
}
QString Texts::confidence(Confidence value)
{
    switch (value) {
    case Confidence::Unknown:
        return tr("unknown");
    case Confidence::Low:
        return tr("low confidence");
    case Confidence::Medium:
        return tr("medium confidence");
    case Confidence::High:
        return tr("high confidence");
    }
    return {};
}
QString Texts::decision(Decision value)
{
    switch (value) {
    case Decision::Pending:
        return tr("To decide");
    case Decision::Allowed:
        return tr("Whitelist");
    case Decision::Blocked:
        return tr("Blacklist");
    }
    return {};
}
QString Texts::action(RuleAction value)
{
    switch (value) {
    case RuleAction::Allow:
        return tr("Allow");
    case RuleAction::Block:
        return tr("Block silently");
    case RuleAction::Reject:
        return tr("Refuse with an answer");
    }
    return {};
}
QString Texts::direction(Direction value)
{
    return value == Direction::In ? tr("Incoming") : tr("Outgoing");
}
QString Texts::lifetime(Lifetime value)
{
    switch (value) {
    case Lifetime::Permanent:
        return tr("Permanent");
    case Lifetime::Session:
        return tr("Until the service restarts");
    case Lifetime::Temporary:
        return tr("Temporary");
    }
    return {};
}
QString Texts::portState(PortState value)
{
    switch (value) {
    case PortState::Open:
        return tr("Open");
    case PortState::Closed:
        return tr("Closed");
    case PortState::Filtered:
        return tr("Filtered");
    case PortState::Unknown:
        return tr("Not measured");
    }
    return {};
}
QString Texts::checkState(CheckState value)
{
    switch (value) {
    case CheckState::Pass:
        return tr("Protected");
    case CheckState::Warning:
        return tr("To improve");
    case CheckState::Fail:
        return tr("Vulnerable");
    case CheckState::Unknown:
        return tr("Unknown");
    case CheckState::NotApplicable:
        return tr("Not concerned");
    }
    return {};
}
QString Texts::protocol(Protocol value)
{
    return value == Protocol::Any      ? tr("Any")
           : value == Protocol::Other  ? tr("Other")
           : value == Protocol::Icmpv6 ? QStringLiteral("ICMPv6")
                                       : enumName(value).toUpper();
}
QString Texts::family(IpFamily value)
{
    return value == IpFamily::Any  ? tr("IPv4 and IPv6")
           : value == IpFamily::V4 ? QStringLiteral("IPv4")
                                   : QStringLiteral("IPv6");
}
QString Texts::connectionState(const QString& state)
{
    return state == QLatin1String("established")  ? tr("Established")
           : state == QLatin1String("connecting") ? tr("Connecting")
                                                  : tr("Closing");
}
QString Texts::osiLayer(int number)
{
    switch (number) {
    case 1:
        return tr("Layer 1, physical");
    case 2:
        return tr("Layer 2, data link");
    case 3:
        return tr("Layer 3, network");
    case 4:
        return tr("Layer 4, transport");
    case 5:
        return tr("Layer 5, session");
    case 6:
        return tr("Layer 6, presentation");
    case 7:
        return tr("Layer 7, application");
    default:
        return {};
    }
}
QString Texts::origin(const QString& origin)
{
    return origin == QLatin1String("decision")  ? tr("Decision about a flow")
           : origin == QLatin1String("setup")   ? tr("Activation of the firewall")
           : origin == QLatin1String("knock")   ? tr("Port knocking")
           : origin == QLatin1String("defense") ? tr("Automatic defense")
                                                : tr("Added by hand");
}

QString Texts::portAdvice(const QString& id)
{
    const auto* entry = find(kAdvice, id);
    return entry ? tr(entry->title) : id;
}
QString Texts::flowReason(const QString& id)
{
    const auto* entry = find(kReasons, id);
    return entry ? tr(entry->title) : id;
}
QString Texts::backend(const QString& id)
{
    const auto* entry = find(kBackends, id);
    return entry ? tr(entry->title) : id;
}
QString Texts::backendDescription(const QString& id)
{
    const auto* entry = find(kBackends, id);
    return entry ? tr(entry->explanation) : QString();
}
QString Texts::event(const QString& kind)
{
    const auto* entry = find(kEvents, kind);
    return entry ? tr(entry->title) : kind;
}
QString Texts::checkTitle(const QString& id)
{
    const auto* entry = find(kChecks, id);
    return entry ? tr(entry->title) : id;
}
QString Texts::checkExplanation(const QString& id)
{
    const auto* entry = find(kChecks, id);
    return entry ? tr(entry->explanation) : QString();
}
QString Texts::fixDescription(const QString& id)
{
    const auto* entry = find(kFixes, id);
    return entry ? tr(entry->title) : id;
}
QString Texts::error(const QString& message)
{
    const auto* found = std::ranges::find_if(
        kErrors, [&message](const char* text) { return message == QLatin1String(text); });
    return found == std::end(kErrors) ? message : tr(*found);
}

QColor Texts::color(Severity value)
{
    const auto& c = Theme::colors();
    return value >= Severity::High     ? c.error
           : value == Severity::Medium ? c.warning
           : value == Severity::Low    ? c.info
                                       : c.muted;
}
QString Texts::attackName(const QString& id, const QString& name)
{
    const auto* found = std::ranges::find(
        kCatalogTexts, id, [](const CatalogText& entry) { return QLatin1String(entry.id); });
    return found == std::end(kCatalogTexts)
               ? name
               : QCoreApplication::translate("netguard::Catalog", found->name);
}
QString Texts::attackExplanation(const QString& id)
{
    const auto* found = std::ranges::find(
        kCatalogTexts, id, [](const CatalogText& entry) { return QLatin1String(entry.id); });
    return found == std::end(kCatalogTexts)
               ? QString()
               : QCoreApplication::translate("netguard::Catalog", found->explanation);
}
QString Texts::icon(Severity value)
{
    return value >= Severity::High     ? QStringLiteral("blocked")
           : value == Severity::Medium ? QStringLiteral("warning")
           : value == Severity::Low    ? QStringLiteral("about")
                                       : QStringLiteral("dash");
}
QColor Texts::color(CheckState value)
{
    const auto& c = Theme::colors();
    return value == CheckState::Pass      ? c.success
           : value == CheckState::Warning ? c.warning
           : value == CheckState::Fail    ? c.error
                                          : c.muted;
}
QString Texts::icon(CheckState value)
{
    switch (value) {
    case CheckState::Pass:
        return QStringLiteral("check");
    case CheckState::Warning:
        return QStringLiteral("warning");
    case CheckState::Fail:
        return QStringLiteral("blocked");
    case CheckState::Unknown:
        return QStringLiteral("question");
    case CheckState::NotApplicable:
        return QStringLiteral("dash");
    }
    return {};
}
QStringList Texts::checkIds()
{
    return ids(kChecks);
}
QStringList Texts::eventKinds()
{
    return ids(kEvents);
}

} // namespace netguard
