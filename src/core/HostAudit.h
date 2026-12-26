/// @file HostAudit.h
/// Evaluation of the computer against attacks by the network and by USB, with
/// corrections that can be undone.
#pragma once

#include "core/ProcessRunner.h"
#include "core/Types.h"

#include <memory>

namespace netguard {

/// Facts that only the service knows.
struct AuditContext
{
    bool firewall{false};
    bool audit{false};
    int riskyPorts{0};
    int vulnerabilities{0};
    int exploitedVulnerabilities{0};
};

/// Corrections that the service can apply and undo. Each one writes a file of its own,
/// so the files of the distribution are never modified. The previous values of the
/// kernel are remembered, because deleting a file does not restore them.
class HardeningActions
{
public:
    HardeningActions(std::shared_ptr<const IProcessRunner> runner, QString stateDirectory,
                     QString root = {});

    [[nodiscard]] static QStringList ids();
    [[nodiscard]] bool isApplied(const QString& id) const;
    [[nodiscard]] Status apply(const QString& id) const;
    [[nodiscard]] Status revert(const QString& id) const;
    /// Content and path of the file of a correction, for a preview.
    [[nodiscard]] static QByteArray content(const QString& id);
    [[nodiscard]] static QString filePath(const QString& id);

private:
    [[nodiscard]] QString memoryPath(const QString& id) const;
    [[nodiscard]] QString sysctlPath(const QString& name) const;
    void activate(const QString& id) const;

    std::shared_ptr<const IProcessRunner> m_runner;
    QString m_state;
    QString m_root;
};

/// Reads the state of the system. Nothing is modified.
class HostAudit
{
public:
    HostAudit(std::shared_ptr<const IProcessRunner> runner, const HardeningActions& actions,
              QString root = {});
    [[nodiscard]] QList<HostCheck> run(const AuditContext& context) const;

private:
    void network(QList<HostCheck>& checks, const AuditContext& context) const;
    void usb(QList<HostCheck>& checks) const;
    [[nodiscard]] QString text(const QString& path) const;
    [[nodiscard]] bool exists(const QString& path) const;
    [[nodiscard]] bool serviceActive(const QString& name) const;

    std::shared_ptr<const IProcessRunner> m_runner;
    const HardeningActions& m_actions;
    QString m_root;
};

} // namespace netguard
