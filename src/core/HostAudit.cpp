#include "core/HostAudit.h"

#include "core/SshNotice.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSaveFile>

#include <cstring>

namespace netguard {
namespace {

using namespace std::chrono_literals;

constexpr auto kNetworkSettings =
    "# Installed by NetworkGuard Manager. Protects the network stack of the kernel.\n"
    "# A SYN flood cannot exhaust the connections.\n"
    "net.ipv4.tcp_syncookies = 1\n"
    "net.ipv4.tcp_rfc1337 = 1\n"
    "# Another computer cannot change the routes of this one.\n"
    "net.ipv4.conf.all.accept_redirects = 0\n"
    "net.ipv4.conf.default.accept_redirects = 0\n"
    "net.ipv4.conf.all.secure_redirects = 0\n"
    "net.ipv4.conf.default.secure_redirects = 0\n"
    "net.ipv6.conf.all.accept_redirects = 0\n"
    "net.ipv6.conf.default.accept_redirects = 0\n"
    "net.ipv4.conf.all.send_redirects = 0\n"
    "net.ipv4.conf.default.send_redirects = 0\n"
    "# The sender of a packet cannot choose its path.\n"
    "net.ipv4.conf.all.accept_source_route = 0\n"
    "net.ipv4.conf.default.accept_source_route = 0\n"
    "net.ipv6.conf.all.accept_source_route = 0\n"
    "net.ipv6.conf.default.accept_source_route = 0\n"
    "# Forged source addresses are refused. The value 2 also works with a VPN.\n"
    "net.ipv4.conf.all.rp_filter = 2\n"
    "net.ipv4.conf.default.rp_filter = 2\n"
    "# This computer does not take part in a Smurf attack.\n"
    "net.ipv4.icmp_echo_ignore_broadcasts = 1\n"
    "net.ipv4.icmp_ignore_bogus_error_responses = 1\n"
    "# Answers to ARP only for the addresses of the interface.\n"
    "net.ipv4.conf.all.arp_ignore = 1\n";

constexpr auto kRareProtocols =
    "# Installed by NetworkGuard Manager. These protocols are rare, and any local program\n"
    "# could load their module to use one of its vulnerabilities.\n"
    "install dccp /bin/false\ninstall tipc /bin/false\ninstall rds /bin/false\ninstall ax25 "
    "/bin/false\n"
    "install netrom /bin/false\ninstall rose /bin/false\ninstall x25 /bin/false\ninstall appletalk "
    "/bin/false\n"
    "install ipx /bin/false\ninstall decnet /bin/false\ninstall econet /bin/false\ninstall "
    "af_802154 /bin/false\n"
    "install n_hdlc /bin/false\ninstall atm /bin/false\n";

constexpr auto kUsbModules =
    "# Installed by NetworkGuard Manager. Prevents the automatic loading of USB drivers\n"
    "# for rare hardware, which an attacker could reach with a forged device.\n"
    "install usbatm /bin/false\ninstall cxacru /bin/false\ninstall speedtch /bin/false\ninstall "
    "ueagle-atm /bin/false\n"
    "install cdc-phonet /bin/false\ninstall snd-usb-usx2y /bin/false\ninstall snd-usb-us122l "
    "/bin/false\n"
    "install snd-usb-caiaq /bin/false\ninstall snd-usb-6fire /bin/false\ninstall snd-usb-hiface "
    "/bin/false\n"
    "install io_edgeport /bin/false\ninstall io_ti /bin/false\ninstall mos7720 /bin/false\ninstall "
    "whiteheat /bin/false\n"
    "install go7007-usb /bin/false\ninstall pvrusb2 /bin/false\ninstall ims-pcu "
    "/bin/false\ninstall usbtest /bin/false\n";

constexpr auto kUsbMount =
    "# Installed by NetworkGuard Manager. Programs cannot start from a USB drive.\n"
    "ACTION!=\"remove\", SUBSYSTEM==\"block\", SUBSYSTEMS==\"usb\", "
    "ENV{UDISKS_MOUNT_OPTIONS_DEFAULTS}=\"nosuid,nodev,noexec\", "
    "ENV{UDISKS_MOUNT_OPTIONS_VFAT_DEFAULTS}=\"uid=$UID,gid=$GID,shortname=mixed,utf8=1,showexec,"
    "flush,noexec\", "
    "ENV{UDISKS_MOUNT_OPTIONS_EXFAT_DEFAULTS}=\"uid=$UID,gid=$GID,iocharset=utf8,errors=remount-ro,"
    "noexec\"\n";

constexpr auto kUsbSettings =
    "# Installed by NetworkGuard Manager. Limits what a program injected by a USB\n"
    "# keyboard can do. Only sync, read-only remount and restart stay on the keyboard.\n"
    "kernel.sysrq = 176\n"
    "kernel.dmesg_restrict = 1\n"
    "kernel.kptr_restrict = 2\n"
    "kernel.unprivileged_bpf_disabled = 1\n"
    "dev.tty.legacy_tiocsti = 0\n";

struct Correction
{
    const char* id;
    const char* path;
    const char* content;
    const char* sibling; ///< Equivalent file of USBGuard Manager, or null.
};
constexpr std::array kCorrections{
    Correction{"network-settings", "/etc/sysctl.d/90-networkguard-manager.conf", kNetworkSettings,
               nullptr},
    Correction{"network-protocols", "/etc/modprobe.d/networkguard-manager.conf", kRareProtocols,
               nullptr},
    Correction{"usb-modules", "/etc/modprobe.d/networkguard-manager-usb.conf", kUsbModules,
               "/etc/modprobe.d/usbguard-manager.conf"},
    Correction{"usb-mount-options", "/etc/udev/rules.d/99-networkguard-manager-usb.rules",
               kUsbMount, "/etc/udev/rules.d/99-usbguard-manager-mount.rules"},
    Correction{"usb-kernel-settings", "/etc/sysctl.d/91-networkguard-manager-usb.conf",
               kUsbSettings, "/etc/sysctl.d/90-usbguard-manager.conf"},
};

const Correction* findCorrection(const QString& id)
{
    const auto* found = std::ranges::find_if(
        kCorrections, [&id](const auto& item) { return id == QLatin1String(item.id); });
    return found == kCorrections.end() ? nullptr : found;
}

QString readText(const QString& path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.read(1024 * 1024)).trimmed()
                                          : QString();
}

Status writeFile(const QString& path, const QByteArray& data, QFileDevice::Permissions permissions)
{
    QSaveFile file(path);
    if (!QDir().mkpath(QFileInfo(path).absolutePath()) || !file.open(QIODevice::WriteOnly) ||
        file.write(data) != data.size() || !file.setPermissions(permissions) || !file.commit()) {
        return fail(ErrorCode::Io, QStringLiteral("Cannot write %1.").arg(path),
                    file.errorString());
    }
    return {};
}

/// Settings of a sysctl file, in order.
QList<QPair<QString, QString>> settings(const QByteArray& content)
{
    QList<QPair<QString, QString>> result;
    for (const auto& line :
         QString::fromLatin1(content).split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
        if (!line.startsWith(QLatin1Char('#'))) {
            result.append({line.section(QLatin1Char('='), 0, 0).trimmed(),
                           line.section(QLatin1Char('='), 1).trimmed()});
        }
    }
    return result;
}

bool isSysctl(const Correction& correction)
{
    return QLatin1String(correction.path).startsWith(QLatin1String("/etc/sysctl.d/"));
}

} // namespace

// ---- Corrections ---------------------------------------------------------------------

HardeningActions::HardeningActions(std::shared_ptr<const IProcessRunner> runner,
                                   QString stateDirectory, QString root)
    : m_runner(std::move(runner)), m_state(std::move(stateDirectory)), m_root(std::move(root))
{
}

QStringList HardeningActions::ids()
{
    QStringList result;
    for (const auto& item : kCorrections) {
        result.append(QLatin1String(item.id));
    }
    return result;
}

QByteArray HardeningActions::content(const QString& id)
{
    const auto* correction = findCorrection(id);
    return correction ? QByteArray(correction->content) : QByteArray();
}

QString HardeningActions::filePath(const QString& id)
{
    const auto* correction = findCorrection(id);
    return correction ? QLatin1String(correction->path) : QString();
}

bool HardeningActions::isApplied(const QString& id) const
{
    return findCorrection(id) && QFile::exists(m_root + filePath(id));
}

QString HardeningActions::memoryPath(const QString& id) const
{
    return m_state + QStringLiteral("/previous-%1.json").arg(id);
}

QString HardeningActions::sysctlPath(const QString& name) const
{
    return m_root + QStringLiteral("/proc/sys/") +
           QString(name).replace(QLatin1Char('.'), QLatin1Char('/'));
}

void HardeningActions::activate(const QString& id) const
{
    if (id == QLatin1String("usb-mount-options")) {
        (void)m_runner->run({.program = QStringLiteral("udevadm"),
                             .arguments = {QStringLiteral("control"), QStringLiteral("--reload")}});
    }
}

Status HardeningActions::apply(const QString& id) const
{
    const auto* correction = findCorrection(id);
    if (!correction) {
        return fail(ErrorCode::NotFound, QStringLiteral("Unknown correction."), id);
    }
    if (isSysctl(*correction) && !isApplied(id)) {
        QJsonObject previous;
        for (const auto& [name, value] : settings(content(id))) {
            if (QFile::exists(sysctlPath(name))) {
                previous.insert(name, readText(sysctlPath(name)));
            }
        }
        if (const auto status = writeFile(memoryPath(id), QJsonDocument(previous).toJson(),
                                          QFileDevice::ReadOwner | QFileDevice::WriteOwner);
            !status) {
            return status;
        }
    }
    const auto permissions = QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                             QFileDevice::ReadGroup | QFileDevice::ReadOther;
    if (const auto status = writeFile(m_root + filePath(id), content(id), permissions); !status) {
        return status;
    }
    if (isSysctl(*correction)) {
        // A setting that this kernel does not have is ignored.
        (void)m_runner->run({.program = QStringLiteral("sysctl"),
                             .arguments = {QStringLiteral("--quiet"), QStringLiteral("--ignore"),
                                           QStringLiteral("--load"), m_root + filePath(id)}});
    }
    activate(id);
    return {};
}

Status HardeningActions::revert(const QString& id) const
{
    const auto* correction = findCorrection(id);
    if (!correction) {
        return fail(ErrorCode::NotFound, QStringLiteral("Unknown correction."), id);
    }
    QFile file(m_root + filePath(id));
    if (file.exists() && !file.remove()) {
        return fail(ErrorCode::Io, QStringLiteral("Cannot delete %1.").arg(file.fileName()),
                    file.errorString());
    }
    if (isSysctl(*correction)) {
        const auto previous = QJsonDocument::fromJson(readText(memoryPath(id)).toUtf8()).object();
        for (auto it = previous.begin(); it != previous.end(); ++it) {
            // Some values can only become stricter until the next boot, so a failure is normal.
            QFile setting(sysctlPath(it.key()));
            if (setting.open(QIODevice::WriteOnly)) {
                (void)setting.write(it.value().toString().toLatin1());
            }
        }
        QFile::remove(memoryPath(id));
    }
    activate(id);
    return {};
}

// ---- Evaluation ----------------------------------------------------------------------

HostAudit::HostAudit(std::shared_ptr<const IProcessRunner> runner, const HardeningActions& actions,
                     QString root)
    : m_runner(std::move(runner)), m_actions(actions), m_root(std::move(root))
{
}

QString HostAudit::text(const QString& path) const
{
    return readText(m_root + path);
}

bool HostAudit::exists(const QString& path) const
{
    return QFileInfo::exists(m_root + path);
}

bool HostAudit::serviceActive(const QString& name) const
{
    const auto output =
        exists(QStringLiteral("/run/systemd/system"))
            ? m_runner->run(
                  {.program = QStringLiteral("systemctl"),
                   .arguments = {QStringLiteral("is-active"), QStringLiteral("--quiet"), name}})
            : m_runner->run(
                  {.program = QStringLiteral("rc-service"),
                   .arguments = {QStringLiteral("--quiet"), name, QStringLiteral("status")}});
    return output && output->succeeded();
}

QList<HostCheck> HostAudit::run(const AuditContext& context) const
{
    QList<HostCheck> checks;
    network(checks, context);
    const auto start = checks.size();
    usb(checks);
    for (qsizetype i = 0; i < checks.size(); ++i) {
        checks[i].group = i < start ? QStringLiteral("network") : QStringLiteral("usb");
        // Undoing is possible even when something else also makes the control succeed.
        checks[i].fixApplied = !checks[i].fix.isEmpty() && m_actions.isApplied(checks[i].fix);
    }
    return checks;
}

void HostAudit::network(QList<HostCheck>& checks, const AuditContext& context) const
{
    using enum CheckState;
    const auto add = [&checks](const char* id, CheckState state, const QString& value = {},
                               const QString& command = {}, const char* fix = "") {
        checks.append({.id = QLatin1String(id),
                       .state = state,
                       .value = value,
                       .command = command,
                       .fix = QLatin1String(fix)});
    };
    add("network.firewall",
        !context.firewall ? Fail
        : context.audit   ? Warning
                          : Pass,
        context.audit ? QStringLiteral("audit") : QString());
    add("network.exposed-services", context.riskyPorts > 0 ? Warning : Pass,
        QString::number(context.riskyPorts));
    add("network.vulnerabilities",
        context.exploitedVulnerabilities > 0 ? Fail
        : context.vulnerabilities > 0        ? Warning
                                             : Pass,
        QString::number(context.vulnerabilities));

    const auto sysctl = [this](const char* name) {
        return text(QStringLiteral("/proc/sys/net/") + QLatin1String(name));
    };
    /// Compares one or several settings with their safe value.
    const auto setting = [&](const char* id, std::initializer_list<const char*> names,
                             const auto& safe) {
        QStringList wrong;
        bool known = false;
        for (const char* name : names) {
            const QString value = sysctl(name);
            known = known || !value.isEmpty();
            if (!value.isEmpty() && !safe(value.toInt())) {
                wrong.append(QLatin1String(name).mid(5) + QLatin1Char('=') + value);
            }
        }
        add(id,
            !known            ? NotApplicable
            : wrong.isEmpty() ? Pass
                              : Warning,
            wrong.join(QLatin1Char(' ')), {}, "network-settings");
    };
    const auto zero = [](int value) { return value == 0; };
    const auto positive = [](int value) { return value > 0; };
    setting("network.syn-cookies", {"ipv4/tcp_syncookies"}, positive);
    setting("network.redirects",
            {"ipv4/conf/all/accept_redirects", "ipv6/conf/all/accept_redirects"}, zero);
    setting("network.source-routing",
            {"ipv4/conf/all/accept_source_route", "ipv6/conf/all/accept_source_route"}, zero);
    setting("network.spoofing", {"ipv4/conf/all/rp_filter"}, positive);
    setting("network.broadcast-ping", {"ipv4/icmp_echo_ignore_broadcasts"}, positive);
    setting("network.arp", {"ipv4/conf/all/arp_ignore"}, positive);
    add("network.rare-protocols",
        m_actions.isApplied(QStringLiteral("network-protocols")) ? Pass : Warning, {}, {},
        "network-protocols");
    const bool containers = exists(QStringLiteral("/run/docker.sock")) ||
                            exists(QStringLiteral("/run/libvirt")) ||
                            exists(QStringLiteral("/run/podman"));
    add("network.forwarding",
        sysctl("ipv4/ip_forward") != QLatin1String("1") ? Pass
        : containers                                    ? NotApplicable
                                                        : Warning,
        {}, QStringLiteral("sysctl -w net.ipv4.ip_forward=0"));

    const QString sshd = m_runner->findExecutable(QStringLiteral("sshd"));
    const auto output = sshd.isEmpty() ? Result<ProcessOutput>(ProcessOutput{1, {}, {}})
                                       : runSshd(*m_runner, sshd, {QStringLiteral("-T")}, m_root);
    if (sshd.isEmpty() || !output || !output->succeeded()) {
        add("ssh.root-login", sshd.isEmpty() ? NotApplicable : Unknown);
        add("ssh.passwords", sshd.isEmpty() ? NotApplicable : Unknown);
    } else {
        const auto option = [&output](const char* name) {
            for (const auto& line : output->standardOutput.split('\n')) {
                if (line.startsWith(QByteArray(name) + ' ')) {
                    return QString::fromLatin1(
                               line.mid(static_cast<qsizetype>(std::strlen(name)) + 1))
                        .trimmed();
                }
            }
            return QString();
        };
        const QString root = option("permitrootlogin");
        const QString passwords = option("passwordauthentication");
        add("ssh.root-login", root == QLatin1String("yes") ? Fail : Pass, root,
            QStringLiteral("PermitRootLogin no"));
        add("ssh.passwords", passwords == QLatin1String("yes") ? Warning : Pass, passwords,
            QStringLiteral("PasswordAuthentication no"));
    }
}

void HostAudit::usb(QList<HostCheck>& checks) const
{
    using enum CheckState;
    const auto add = [&checks](const char* id, CheckState state, const QString& value = {},
                               const QString& command = {}, const char* fix = "") {
        checks.append({.id = QLatin1String(id),
                       .state = state,
                       .value = value,
                       .command = command,
                       .fix = QLatin1String(fix)});
    };
    if (m_runner->findExecutable(QStringLiteral("usbguard")).isEmpty()) {
        add("usb.usbguard", Fail, QStringLiteral("not installed"),
            QStringLiteral("https://github.com/thierryg/usbguard-manager-linux"));
    } else {
        const bool active = serviceActive(QStringLiteral("usbguard"));
        add("usb.usbguard", active ? Pass : Fail, {},
            QStringLiteral("usbguard generate-policy > /etc/usbguard/rules.conf && systemctl "
                           "enable --now usbguard"));
    }
    {
        const QDir devices(m_root + QStringLiteral("/sys/bus/usb/devices"));
        const auto hosts = devices.entryList({QStringLiteral("usb*")});
        QStringList open;
        for (const auto& name : hosts) {
            if (text(QStringLiteral("/sys/bus/usb/devices/%1/authorized_default").arg(name)) !=
                QLatin1String("0")) {
                open.append(name);
            }
        }
        add("usb.new-devices",
            hosts.isEmpty()  ? NotApplicable
            : open.isEmpty() ? Pass
                             : Warning,
            open.join(QLatin1Char(' ')));
    }
    const auto correction = [&](const char* id, const char* fix) {
        const auto* item = findCorrection(QLatin1String(fix));
        const bool safe =
            m_actions.isApplied(QLatin1String(fix)) || exists(QLatin1String(item->sibling));
        add(id, safe ? Pass : Warning, safe ? QString() : QLatin1String(item->path), {}, fix);
    };
    correction("usb.rare-drivers", "usb-modules");
    correction("usb.programs", "usb-mount-options");
    correction("usb.kernel-settings", "usb-kernel-settings");
    {
        const QDir domains(m_root + QStringLiteral("/sys/bus/thunderbolt/devices"));
        const auto names = domains.entryList({QStringLiteral("domain*")});
        if (names.isEmpty()) {
            add("usb.thunderbolt", NotApplicable);
        } else {
            const QString base =
                QStringLiteral("/sys/bus/thunderbolt/devices/%1/").arg(names.first());
            const QString level = text(base + QStringLiteral("security"));
            const bool protection =
                text(base + QStringLiteral("iommu_dma_protection")) == QLatin1String("1");
            add("usb.thunderbolt", level == QLatin1String("none") && !protection ? Fail : Pass,
                level + (protection ? QStringLiteral(", IOMMU") : QString()));
        }
        const bool iommu = !QDir(m_root + QStringLiteral("/sys/class/iommu"))
                                .entryList(QDir::AllEntries | QDir::NoDotAndDotDot)
                                .isEmpty();
        add("usb.iommu", iommu ? Pass : Warning, {}, QStringLiteral("intel_iommu=on"));
    }
    {
        const QString lockdown = text(QStringLiteral("/sys/kernel/security/lockdown"));
        add("usb.kernel-lockdown",
            lockdown.isEmpty()                           ? Unknown
            : lockdown.contains(QLatin1String("[none]")) ? Warning
                                                         : Pass,
            lockdown.section(QLatin1Char('['), 1).section(QLatin1Char(']'), 0, 0),
            QStringLiteral("lockdown=integrity"));
        QFile variable(
            m_root +
            QStringLiteral(
                "/sys/firmware/efi/efivars/SecureBoot-8be4df61-93ca-11d2-aa0d-00e098032b8c"));
        if (!exists(QStringLiteral("/sys/firmware/efi"))) {
            add("usb.secure-boot", Warning, QStringLiteral("legacy BIOS"));
        } else {
            add("usb.secure-boot", !variable.open(QIODevice::ReadOnly) ? Unknown
                                   : variable.readAll().endsWith('\1') ? Pass
                                                                       : Warning);
        }
    }
}

} // namespace netguard
