/// @file AccessLog.h
/// Text file with one line for each connection, in both directions.
#pragma once

#include "core/Result.h"
#include "core/Types.h"

namespace netguard {

/// Readable by the usual tools and by log collectors. The files are rotated here,
/// so that no external configuration is necessary.
class AccessLog
{
public:
    explicit AccessLog(QString path = {}, qint64 maximumSize = 10 * 1024 * 1024, int files = 5)
        : m_path(std::move(path)), m_maximumSize(maximumSize), m_files(files)
    {
    }

    [[nodiscard]] Status write(const QList<Access>& accesses);
    [[nodiscard]] static QString format(const Access& access);
    [[nodiscard]] const QString& path() const { return m_path; }

private:
    void rotate() const;
    QString m_path;
    qint64 m_maximumSize;
    int m_files;
};

} // namespace netguard
