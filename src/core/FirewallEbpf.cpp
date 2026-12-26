/// @file FirewallEbpf.cpp
/// Engine that loads the filter of src/bpf in the kernel.
#include "core/Firewall.h"

#include <QFileInfo>

#ifdef NETGUARD_HAS_EBPF
#include "bpf/shared.h"

#include <QDir>

#include <bpf/bpf.h>
#include <bpf/libbpf.h>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/mount.h>
#include <sys/vfs.h>
#include <unistd.h>
#endif

namespace netguard {

EbpfBackend::EbpfBackend(QString objectFile, QString controlGroup)
    : m_objectFile(std::move(objectFile)), m_controlGroup(std::move(controlGroup))
{
}

bool EbpfBackend::isBuilt()
{
#ifdef NETGUARD_HAS_EBPF
    return true;
#else
    return false;
#endif
}

bool EbpfBackend::isAvailable() const
{
    // The unified hierarchy of control groups (version 2) is necessary.
    return isBuilt() && QFileInfo::exists(m_objectFile) &&
           QFileInfo::exists(m_controlGroup + QStringLiteral("/cgroup.controllers"));
}

Status EbpfBackend::supports(const FirewallRule& rule) const
{
    if (rule.action == RuleAction::Reject) {
        return fail(ErrorCode::InvalidArgument,
                    QStringLiteral("The eBPF engine can block a flow, but not send a refusal."));
    }
    return {};
}

Result<QString> EbpfBackend::preview(const RuleSet& set) const
{
    QString text = QStringLiteral("program  : %1\nattached : %2 (ingress, egress)\nmode     : "
                                  "%3\ndefault  : in %4, out %5\n")
                       .arg(m_objectFile, m_controlGroup, enumName(set.policy.mode),
                            enumName(set.policy.defaultIn), enumName(set.policy.defaultOut));
    for (const auto& rule : set.rules) {
        text += QStringLiteral("rule %1: %2 %3 %4 %5 -> %6\n")
                    .arg(QString::number(rule.id), enumName(rule.action), enumName(rule.direction),
                         enumName(rule.protocol),
                         (rule.source.isEmpty() ? QStringLiteral("any") : rule.source) +
                             QLatin1Char(' ') + rule.sourcePort,
                         (rule.destination.isEmpty() ? QStringLiteral("any") : rule.destination) +
                             QLatin1Char(' ') + rule.destinationPort);
    }
    return text;
}

#ifdef NETGUARD_HAS_EBPF
namespace {

QByteArray pin(const char* name)
{
    return QByteArray(EbpfBackend::kPinDirectory) + '/' + name;
}

std::unexpected<Error> systemError(const QString& message)
{
    return fail(ErrorCode::Process, message, QString::fromLocal8Bit(std::strerror(errno)));
}

/// File descriptor that closes itself.
class Descriptor
{
public:
    explicit Descriptor(int value) : m_value(value) {}
    ~Descriptor()
    {
        if (m_value >= 0) {
            ::close(m_value);
        }
    }
    Descriptor(const Descriptor&) = delete;
    Descriptor& operator=(const Descriptor&) = delete;
    [[nodiscard]] int get() const { return m_value; }

private:
    int m_value;
};

void writeAddress(const QString& network, __u8* address, __u8* mask)
{
    if (network.isEmpty()) {
        return; // A null mask accepts everything.
    }
    const auto [host, prefix] = QHostAddress::parseSubnet(network);
    std::array<__u8, 16> bytes{};
    if (host.protocol() == QAbstractSocket::IPv4Protocol) {
        const quint32 value = htonl(host.toIPv4Address());
        std::memcpy(bytes.data(), &value, 4);
    } else {
        const auto value = host.toIPv6Address();
        std::memcpy(bytes.data(), &value, 16);
    }
    for (int bit = 0; bit < prefix; ++bit) {
        mask[bit / 8] = static_cast<__u8>(mask[bit / 8] | (0x80 >> (bit % 8)));
    }
    for (int i = 0; i < 16; ++i) {
        address[i] = bytes[static_cast<std::size_t>(i)] & mask[i];
    }
}

/// A rule with lists of ports becomes several entries.
Result<std::vector<netguard_rule>> compile(const RuleSet& set)
{
    std::vector<netguard_rule> result;
    for (const bool allow : {false, true}) {
        for (const auto& rule : set.rules) {
            if ((rule.action == RuleAction::Allow) != allow) {
                continue;
            }
            netguard_rule entry{};
            entry.egress = rule.direction == Direction::Out;
            entry.action = allow ? NETGUARD_ALLOW : NETGUARD_BLOCK;
            entry.family = rule.family == IpFamily::V4 ? 4 : rule.family == IpFamily::V6 ? 6 : 0;
            switch (rule.protocol) {
            case Protocol::Tcp:
                entry.protocol = IPPROTO_TCP;
                break;
            case Protocol::Udp:
            case Protocol::Quic:
                entry.protocol = IPPROTO_UDP;
                break;
            case Protocol::Icmp:
                entry.protocol = IPPROTO_ICMP;
                break;
            case Protocol::Icmpv6:
                entry.protocol = IPPROTO_ICMPV6;
                break;
            case Protocol::Sctp:
                entry.protocol = IPPROTO_SCTP;
                break;
            case Protocol::Igmp:
                entry.protocol = IPPROTO_IGMP;
                break;
            case Protocol::Gre:
                entry.protocol = IPPROTO_GRE;
                break;
            case Protocol::Esp:
                entry.protocol = IPPROTO_ESP;
                break;
            case Protocol::Ah:
                entry.protocol = IPPROTO_AH;
                break;
            default:
                break;
            }
            writeAddress(rule.source, entry.source, entry.source_mask);
            writeAddress(rule.destination, entry.destination, entry.destination_mask);
            if (!rule.user.isEmpty()) {
                const auto id = accountId(rule.user);
                if (!id) {
                    return std::unexpected(id.error());
                }
                entry.has_uid = 1;
                entry.uid = *id;
            }
            if (!rule.interface.isEmpty()) {
                entry.interface = ::if_nametoindex(rule.interface.toLatin1().constData());
                if (entry.interface == 0) {
                    return fail(ErrorCode::NotFound,
                                QStringLiteral("The network interface %1 does not exist.")
                                    .arg(rule.interface));
                }
            }
            for (const auto& source : rule.sourcePort.split(QLatin1Char(','))) {
                for (const auto& destination : rule.destinationPort.split(QLatin1Char(','))) {
                    const auto range = [](const QString& text, __u16& low, __u16& high) {
                        low =
                            text.isEmpty()
                                ? 0
                                : static_cast<__u16>(text.section(QLatin1Char('-'), 0, 0).toUInt());
                        high =
                            text.isEmpty()
                                ? 65535
                                : static_cast<__u16>(text.section(QLatin1Char('-'), -1).toUInt());
                    };
                    range(source, entry.source_low, entry.source_high);
                    range(destination, entry.destination_low, entry.destination_high);
                    result.push_back(entry);
                }
            }
        }
    }
    if (result.size() > NETGUARD_MAX_RULES) {
        return fail(
            ErrorCode::InvalidArgument,
            QStringLiteral("The eBPF engine accepts at most %1 rules. Choose nftables to use more.")
                .arg(NETGUARD_MAX_RULES));
    }
    return result;
}

} // namespace

Status EbpfBackend::apply(const RuleSet& set)
{
    for (const auto& rule : set.rules) {
        if (const auto status = supports(rule); !status) {
            return status;
        }
    }
    const auto entries = compile(set);
    if (!entries) {
        return std::unexpected(entries.error());
    }
    netguard_config config{};
    Descriptor rulesMap(::bpf_obj_get(pin("rules").constData()));
    Descriptor configMap(::bpf_obj_get(pin("config").constData()));
    const bool loaded = rulesMap.get() >= 0 && configMap.get() >= 0;
    const __u32 zero = 0;
    if (loaded) {
        (void)::bpf_map_lookup_elem(configMap.get(), &zero, &config);
    }
    config.bank ^= 1;
    config.count = static_cast<__u32>(entries->size());
    config.audit = set.policy.mode == FilterMode::Audit;
    config.default_in = set.policy.defaultIn == RuleAction::Allow ? NETGUARD_ALLOW : NETGUARD_BLOCK;
    config.default_out =
        set.policy.defaultOut == RuleAction::Allow ? NETGUARD_ALLOW : NETGUARD_BLOCK;
    config.allow_ping = set.policy.allowPing;
    config.allow_discovery = set.policy.allowDiscovery;
    const auto fill = [&](int rules, int settings) {
        for (__u32 i = 0; i < entries->size(); ++i) {
            const __u32 key = config.bank * NETGUARD_MAX_RULES + i;
            if (::bpf_map_update_elem(rules, &key, &(*entries)[i], BPF_ANY) != 0) {
                return false;
            }
        }
        return ::bpf_map_update_elem(settings, &zero, &config, BPF_ANY) == 0;
    };
    if (loaded) {
        return fill(rulesMap.get(), configMap.get())
                   ? Status{}
                   : systemError(QStringLiteral("The rules could not be sent to the kernel."));
    }

    struct statfs information
    {
    };
    if (::statfs("/sys/fs/bpf", &information) != 0 || information.f_type != 0xcafe4a11) {
        (void)::mount("bpf", "/sys/fs/bpf", "bpf", 0, "mode=0700");
    }
    ::libbpf_set_print(nullptr);
    const std::unique_ptr<bpf_object, void (*)(bpf_object*)> object(
        ::bpf_object__open_file(QFile::encodeName(m_objectFile).constData(), nullptr),
        [](bpf_object* item) { ::bpf_object__close(item); });
    if (!object || ::libbpf_get_error(object.get()) || ::bpf_object__load(object.get()) != 0) {
        return systemError(
            QStringLiteral("The kernel refused the eBPF program. Linux 5.8 or later is required."));
    }
    const int rules = ::bpf_object__find_map_fd_by_name(object.get(), "rules");
    const int settings = ::bpf_object__find_map_fd_by_name(object.get(), "config");
    const Descriptor group(
        ::open(QFile::encodeName(m_controlGroup).constData(), O_RDONLY | O_DIRECTORY | O_CLOEXEC));
    if (!fill(rules, settings) || group.get() < 0 || !QDir().mkpath(QLatin1String(kPinDirectory))) {
        return systemError(QStringLiteral("The eBPF program could not be prepared."));
    }
    for (const char* name : {"rules", "config", "events", "flows"}) {
        if (::bpf_obj_pin(::bpf_object__find_map_fd_by_name(object.get(), name),
                          pin(name).constData()) != 0) {
            const auto error = systemError(QStringLiteral("The eBPF maps could not be shared."));
            (void)clear();
            return error;
        }
    }
    for (const auto& [name, type] : {std::pair{"netguard_in", BPF_CGROUP_INET_INGRESS},
                                     std::pair{"netguard_out", BPF_CGROUP_INET_EGRESS}}) {
        const auto* program = ::bpf_object__find_program_by_name(object.get(), name);
        const int descriptor = program ? ::bpf_program__fd(program) : -1;
        if (descriptor < 0 || ::bpf_obj_pin(descriptor, pin(name).constData()) != 0 ||
            ::bpf_prog_attach(descriptor, group.get(), type, BPF_F_ALLOW_MULTI) != 0) {
            const auto error =
                systemError(QStringLiteral("The eBPF program could not be attached."));
            (void)clear();
            return error;
        }
    }
    return {};
}

Status EbpfBackend::clear()
{
    const Descriptor group(
        ::open(QFile::encodeName(m_controlGroup).constData(), O_RDONLY | O_DIRECTORY | O_CLOEXEC));
    for (const auto& [name, type] : {std::pair{"netguard_in", BPF_CGROUP_INET_INGRESS},
                                     std::pair{"netguard_out", BPF_CGROUP_INET_EGRESS}}) {
        const Descriptor program(::bpf_obj_get(pin(name).constData()));
        if (program.get() >= 0 && ::bpf_prog_detach2(program.get(), group.get(), type) != 0 &&
            errno != ENOENT) {
            return systemError(QStringLiteral("The eBPF program could not be detached."));
        }
        ::unlink(pin(name).constData());
    }
    for (const char* name : {"rules", "config", "events", "flows"}) {
        ::unlink(pin(name).constData());
    }
    ::rmdir(kPinDirectory);
    return {};
}
#else
Status EbpfBackend::apply(const RuleSet&)
{
    return fail(ErrorCode::Unavailable,
                QStringLiteral("The eBPF engine was not built. Install clang and libbpf, then "
                               "install the program again."));
}

Status EbpfBackend::clear()
{
    return {};
}
#endif

} // namespace netguard
