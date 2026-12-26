#include "core/Firewall.h"

#include <QFile>
#include <QFileInfo>

#include <pwd.h>

namespace netguard {

using namespace std::chrono_literals;

SystemInfo SystemInfo::detect(const QString& root)
{
    SystemInfo info;
    info.family = QStringLiteral("unknown");
    info.systemd = QFileInfo::exists(root + QStringLiteral("/run/systemd/system"));
    QFile file(root + QStringLiteral("/etc/os-release"));
    if (!file.open(QIODevice::ReadOnly)) {
        return info;
    }
    QHash<QString, QString> values;
    for (const auto& line : QString::fromUtf8(file.read(64 * 1024)).split(QLatin1Char('\n'))) {
        QString value = line.section(QLatin1Char('='), 1).trimmed();
        if (value.size() > 1 &&
            (value.startsWith(QLatin1Char('"')) || value.startsWith(QLatin1Char('\'')))) {
            value = value.mid(1, value.size() - 2);
        }
        values.insert(line.section(QLatin1Char('='), 0, 0).trimmed(), value);
    }
    info.id = values.value(QStringLiteral("ID"));
    info.name = values.value(QStringLiteral("PRETTY_NAME"));
    info.version = values.value(QStringLiteral("VERSION_ID"));
    info.codename = values.value(QStringLiteral("UBUNTU_CODENAME"),
                                 values.value(QStringLiteral("VERSION_CODENAME")));
    const QStringList names =
        QStringList{info.id} +
        values.value(QStringLiteral("ID_LIKE")).split(QLatin1Char(' '), Qt::SkipEmptyParts);
    for (const auto& name : names) {
        if (name == QLatin1String("debian") || name == QLatin1String("ubuntu") ||
            name == QLatin1String("linuxmint")) {
            info.family = QStringLiteral("debian");
        } else if (name == QLatin1String("fedora") || name == QLatin1String("rhel") ||
                   name == QLatin1String("centos")) {
            info.family = QStringLiteral("fedora");
        } else if (name == QLatin1String("gentoo")) {
            info.family = QStringLiteral("gentoo");
        } else {
            continue;
        }
        break;
    }
    return info;
}

Result<uint> accountId(const QString& name)
{
    std::array<char, 4096> buffer{};
    passwd storage{};
    passwd* account = nullptr;
    if (::getpwnam_r(name.toLocal8Bit().constData(), &storage, buffer.data(), buffer.size(),
                     &account) != 0 ||
        !account) {
        return fail(ErrorCode::NotFound,
                    QStringLiteral("The account %1 does not exist.").arg(name));
    }
    return account->pw_uid;
}

FirewallCatalog::FirewallCatalog(std::vector<std::unique_ptr<IFirewallBackend>> backends,
                                 SystemInfo system, std::shared_ptr<const IProcessRunner> runner)
    : m_backends(std::move(backends)), m_system(std::move(system)), m_runner(std::move(runner))
{
}

std::vector<std::unique_ptr<IFirewallBackend>>
FirewallCatalog::create(const std::shared_ptr<const IProcessRunner>& runner,
                        const QString& stateDirectory, const QString& objectFile)
{
    std::vector<std::unique_ptr<IFirewallBackend>> backends;
    backends.push_back(std::make_unique<NftablesBackend>(runner));
    backends.push_back(std::make_unique<IptablesBackend>(runner));
    backends.push_back(
        std::make_unique<UfwBackend>(runner, stateDirectory + QStringLiteral("/ufw.json")));
    backends.push_back(std::make_unique<FirewalldBackend>(runner));
    backends.push_back(std::make_unique<EbpfBackend>(objectFile));
    return backends;
}

IFirewallBackend* FirewallCatalog::find(const QString& id) const
{
    const auto it = std::ranges::find_if(
        m_backends, [&id](const auto& backend) { return backend->id() == id; });
    return it == m_backends.end() ? nullptr : it->get();
}

QString FirewallCatalog::recommended() const
{
    // Two programs that filter at the same time are hard to understand: an engine that
    // is already in use is the best choice.
    for (const char* id : {"ufw", "firewalld"}) {
        const auto* backend = find(QLatin1String(id));
        if (backend && backend->isAvailable() && backend->isActiveElsewhere()) {
            return QLatin1String(id);
        }
    }
    QStringList order{QStringLiteral("nftables"), QStringLiteral("iptables")};
    if (m_system.id == QLatin1String("ubuntu") || m_system.id == QLatin1String("linuxmint")) {
        order.prepend(QStringLiteral("ufw"));
    } else if (m_system.family == QLatin1String("fedora")) {
        order.prepend(QStringLiteral("firewalld"));
    }
    for (const auto& id : order) {
        const auto* backend = find(id);
        if (backend && backend->isAvailable()) {
            return id;
        }
    }
    return QStringLiteral("nftables");
}

QString FirewallCatalog::packageName(const QString& family, const QString& id)
{
    static const QSet<QString> packages{QStringLiteral("nftables"), QStringLiteral("iptables"),
                                        QStringLiteral("ufw"), QStringLiteral("firewalld")};
    if (!packages.contains(id)) {
        return {};
    }
    if (family == QLatin1String("gentoo")) {
        return QStringLiteral("net-firewall/") + id;
    }
    if (family == QLatin1String("fedora")) {
        return id == QLatin1String("iptables") ? QStringLiteral("iptables-nft") : id;
    }
    return family == QLatin1String("debian") ? id : QString();
}

QList<BackendInfo> FirewallCatalog::list(const QString& selected) const
{
    QList<BackendInfo> result;
    const QString best = recommended();
    for (const auto& backend : m_backends) {
        BackendInfo info;
        info.id = backend->id();
        info.available = backend->isAvailable();
        info.installable = !info.available && !packageName(m_system.family, info.id).isEmpty();
        info.recommended = info.id == best;
        info.selected = info.id == selected;
        info.activeElsewhere = info.available && backend->isActiveElsewhere();
        info.audit = backend->supportsAudit();
        if (!info.available && !info.installable) {
            info.problem = info.id == QLatin1String("ebpf") && !EbpfBackend::isBuilt()
                               ? QStringLiteral("not-built")
                               : QStringLiteral("not-supported");
        }
        result.append(info);
    }
    return result;
}

Status FirewallCatalog::install(const QString& id) const
{
    const QString package = packageName(m_system.family, id);
    if (package.isEmpty()) {
        return fail(ErrorCode::Unavailable,
                    QStringLiteral("This engine cannot be installed automatically."), id);
    }
    QStringList command;
    if (m_system.family == QLatin1String("debian")) {
        command = {QStringLiteral("env"),
                   QStringLiteral("DEBIAN_FRONTEND=noninteractive"),
                   QStringLiteral("apt-get"),
                   QStringLiteral("install"),
                   QStringLiteral("-y"),
                   QStringLiteral("--no-install-recommends"),
                   package};
    } else if (m_system.family == QLatin1String("fedora")) {
        command = {QStringLiteral("dnf"), QStringLiteral("install"), QStringLiteral("-y"), package};
    } else {
        command = {QStringLiteral("emerge"), QStringLiteral("--noreplace"),
                   QStringLiteral("--quiet-build"), package};
    }
    if (m_system.systemd) {
        // The package manager needs rights that the service gave up.
        command = QStringList{QStringLiteral("systemd-run"), QStringLiteral("--quiet"),
                              QStringLiteral("--wait"), QStringLiteral("--pipe"),
                              QStringLiteral("--collect")} +
                  command;
    }
    return toStatus(runChecked(
        *m_runner, {.program = command.takeFirst(), .arguments = command, .timeout = 30min}));
}

} // namespace netguard
