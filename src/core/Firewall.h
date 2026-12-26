/// @file Firewall.h
/// Filtering engines behind one interface (Strategy), and their creation (Factory).
#pragma once

#include "core/Policy.h"
#include "core/ProcessRunner.h"

#include <memory>
#include <vector>

namespace netguard {

/// Group of NFLOG that receives the refused packets, and prefixes that tell whether
/// a packet was really blocked.
inline constexpr int kLogGroup = 24;
inline constexpr auto kLogDropped = "networkguard:drop ";
inline constexpr auto kLogAudited = "networkguard:audit ";

/// Distribution of the computer, from /etc/os-release.
struct SystemInfo
{
    QString id{};
    QString name{};
    QString version{};
    QString codename{};
    QString family{}; ///< "debian", "fedora", "gentoo" or "unknown".
    bool systemd{false};

    [[nodiscard]] static SystemInfo detect(const QString& root = {});
};

/// State of an engine on this computer.
struct BackendInfo
{
    QString id{};
    bool available{false};   ///< Its programs are installed.
    bool installable{false}; ///< The service can install its package.
    bool recommended{false};
    bool selected{false};
    bool activeElsewhere{false}; ///< It already filters, without this program.
    bool audit{true};            ///< The audit mode is supported.
    QString problem{};

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("available", s.available);
        v("installable", s.installable);
        v("recommended", s.recommended);
        v("selected", s.selected);
        v("activeElsewhere", s.activeElsewhere);
        v("audit", s.audit);
        v("problem", s.problem);
    }
};

/// Engine that applies the rules. The implementations only touch objects that carry
/// the name of this program: the rules of the administrator are never modified.
class IFirewallBackend
{
public:
    virtual ~IFirewallBackend() = default;

    [[nodiscard]] virtual QString id() const = 0;
    [[nodiscard]] virtual bool isAvailable() const = 0;
    [[nodiscard]] virtual bool supportsAudit() const { return true; }
    /// True when the engine filters because somebody else configured it.
    [[nodiscard]] virtual bool isActiveElsewhere() const { return false; }
    /// Explains why a rule cannot be expressed with this engine.
    [[nodiscard]] virtual Status supports(const FirewallRule&) const { return {}; }

    /// Configuration that apply() would load, for the user.
    [[nodiscard]] virtual Result<QString> preview(const RuleSet& set) const = 0;
    /// Replaces the previous rules of this program. On failure, they are kept.
    [[nodiscard]] virtual Status apply(const RuleSet& set) = 0;
    /// Removes everything that apply() created. Succeeds when there is nothing.
    [[nodiscard]] virtual Status clear() = 0;
};

/// Tables of nftables, replaced in one transaction.
class NftablesBackend final : public IFirewallBackend
{
public:
    explicit NftablesBackend(std::shared_ptr<const IProcessRunner> runner)
        : m_runner(std::move(runner))
    {
    }
    [[nodiscard]] QString id() const override { return QStringLiteral("nftables"); }
    [[nodiscard]] bool isAvailable() const override;
    [[nodiscard]] Result<QString> preview(const RuleSet& set) const override;
    [[nodiscard]] Status apply(const RuleSet& set) override;
    [[nodiscard]] Status clear() override;

    /// Loads a table without any effect on the traffic. It makes the kernel follow the
    /// connections, which the access log needs even when the firewall is off.
    [[nodiscard]] Status enableTracking(bool enabled);

private:
    [[nodiscard]] Status load(const QString& script) const;
    std::shared_ptr<const IProcessRunner> m_runner;
};

/// Own chains of iptables and ip6tables, for older systems.
class IptablesBackend final : public IFirewallBackend
{
public:
    explicit IptablesBackend(std::shared_ptr<const IProcessRunner> runner)
        : m_runner(std::move(runner))
    {
    }
    [[nodiscard]] QString id() const override { return QStringLiteral("iptables"); }
    [[nodiscard]] bool isAvailable() const override;
    [[nodiscard]] Result<QString> preview(const RuleSet& set) const override;
    [[nodiscard]] Status apply(const RuleSet& set) override;
    [[nodiscard]] Status clear() override;

private:
    [[nodiscard]] static Result<QString> script(const RuleSet& set, IpFamily family);
    [[nodiscard]] bool hasJump(const QString& program, const QString& chain,
                               const QString& target) const;
    std::shared_ptr<const IProcessRunner> m_runner;
};

/// Rules of UFW, recognized by their comment. The previous state is restored.
class UfwBackend final : public IFirewallBackend
{
public:
    UfwBackend(std::shared_ptr<const IProcessRunner> runner, QString stateFile, QString root = {})
        : m_runner(std::move(runner)), m_stateFile(std::move(stateFile)), m_root(std::move(root))
    {
    }
    [[nodiscard]] QString id() const override { return QStringLiteral("ufw"); }
    [[nodiscard]] bool isAvailable() const override;
    [[nodiscard]] bool supportsAudit() const override { return false; }
    [[nodiscard]] bool isActiveElsewhere() const override;
    [[nodiscard]] Status supports(const FirewallRule& rule) const override;
    [[nodiscard]] Result<QString> preview(const RuleSet& set) const override;
    [[nodiscard]] Status apply(const RuleSet& set) override;
    [[nodiscard]] Status clear() override;

private:
    [[nodiscard]] QList<QStringList> commands(const RuleSet& set) const;
    [[nodiscard]] Status ufw(const QStringList& arguments) const;
    [[nodiscard]] bool isActive() const;
    [[nodiscard]] QJsonObject state() const;
    [[nodiscard]] Status saveState(const QJsonObject& state) const;
    std::shared_ptr<const IProcessRunner> m_runner;
    QString m_stateFile;
    QString m_root;
};

/// Two policies of firewalld, in files of their own.
class FirewalldBackend final : public IFirewallBackend
{
public:
    explicit FirewalldBackend(std::shared_ptr<const IProcessRunner> runner, QString root = {})
        : m_runner(std::move(runner)), m_root(std::move(root))
    {
    }
    [[nodiscard]] QString id() const override { return QStringLiteral("firewalld"); }
    [[nodiscard]] bool isAvailable() const override;
    [[nodiscard]] bool isActiveElsewhere() const override;
    [[nodiscard]] Status supports(const FirewallRule& rule) const override;
    [[nodiscard]] Result<QString> preview(const RuleSet& set) const override;
    [[nodiscard]] Status apply(const RuleSet& set) override;
    [[nodiscard]] Status clear() override;

private:
    [[nodiscard]] static QByteArray policyFile(const RuleSet& set, Direction direction);
    [[nodiscard]] QString path(Direction direction) const;
    [[nodiscard]] bool isRunning() const;
    std::shared_ptr<const IProcessRunner> m_runner;
    QString m_root;
};

/// Program in the kernel, attached to the root control group. Built only when clang
/// and libbpf were present at compilation.
class EbpfBackend final : public IFirewallBackend
{
public:
    explicit EbpfBackend(QString objectFile,
                         QString controlGroup = QStringLiteral("/sys/fs/cgroup"));
    [[nodiscard]] static bool isBuilt();
    [[nodiscard]] QString id() const override { return QStringLiteral("ebpf"); }
    [[nodiscard]] bool isAvailable() const override;
    [[nodiscard]] Status supports(const FirewallRule& rule) const override;
    [[nodiscard]] Result<QString> preview(const RuleSet& set) const override;
    [[nodiscard]] Status apply(const RuleSet& set) override;
    [[nodiscard]] Status clear() override;

    /// Directory where the maps stay reachable by the sensor.
    static constexpr auto kPinDirectory = "/sys/fs/bpf/networkguard";

private:
    QString m_objectFile;
    QString m_controlGroup;
};

/// Engines of this computer, and the choice between them.
class FirewallCatalog
{
public:
    FirewallCatalog(std::vector<std::unique_ptr<IFirewallBackend>> backends, SystemInfo system,
                    std::shared_ptr<const IProcessRunner> runner);

    /// Every engine, configured for the real system.
    [[nodiscard]] static std::vector<std::unique_ptr<IFirewallBackend>>
    create(const std::shared_ptr<const IProcessRunner>& runner, const QString& stateDirectory,
           const QString& objectFile);

    [[nodiscard]] IFirewallBackend* find(const QString& id) const;
    [[nodiscard]] QList<BackendInfo> list(const QString& selected) const;
    /// Engine already in use, else the usual one of the distribution.
    [[nodiscard]] QString recommended() const;
    /// Installs the package of an engine with the package manager of the distribution.
    [[nodiscard]] Status install(const QString& id) const;
    [[nodiscard]] static QString packageName(const QString& family, const QString& id);

private:
    std::vector<std::unique_ptr<IFirewallBackend>> m_backends;
    SystemInfo m_system;
    std::shared_ptr<const IProcessRunner> m_runner;
};

/// Numeric identifier of a local account.
[[nodiscard]] Result<uint> accountId(const QString& name);

} // namespace netguard
