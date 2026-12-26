/// @file SshNotice.h
/// Messages that SSH shows before and after the login.
#pragma once

#include "core/ProcessRunner.h"

#include <memory>

namespace netguard {

/// Uses files of its own when the system reads a directory of configuration, else a
/// marked block in the existing file. Everything can be removed.
class SshNotice
{
public:
    explicit SshNotice(std::shared_ptr<const IProcessRunner> runner, QString root = {})
        : m_runner(std::move(runner)), m_root(std::move(root))
    {
    }

    /// Writes both texts. sshd is only reloaded after it accepted its configuration.
    [[nodiscard]] Status apply(const QString& before, const QString& after) const;
    [[nodiscard]] Status remove() const;
    [[nodiscard]] bool isApplied() const;

private:
    [[nodiscard]] QString text(const QString& path) const;
    [[nodiscard]] Status write(const QString& path, const QString& content) const;
    [[nodiscard]] bool readsMotdDirectory() const;
    [[nodiscard]] Status setBlock(const QString& path, const QString& content, bool atTop) const;
    [[nodiscard]] Status reload() const;

    std::shared_ptr<const IProcessRunner> m_runner;
    QString m_root;
};

/// Runs the OpenSSH server for a verification. When it starts on demand, as on recent
/// Ubuntu systems, the directory that it needs does not exist before the first login.
[[nodiscard]] Result<ProcessOutput> runSshd(const IProcessRunner& runner, const QString& program,
                                            const QStringList& arguments, const QString& root = {});

} // namespace netguard
