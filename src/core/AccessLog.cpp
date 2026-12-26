#include "core/AccessLog.h"

#include <QFile>

namespace netguard {

QString AccessLog::format(const Access& access)
{
    // The name of a program is chosen by its author: it cannot add a line or a field.
    const auto safe = [](QString text) {
        for (auto& c : text) {
            if (!c.isPrint() || c.isSpace() || c == QLatin1Char('"') || c == QLatin1Char('=')) {
                c = QLatin1Char('_');
            }
        }
        return text.isEmpty() ? QStringLiteral("-") : text;
    };
    return QStringLiteral("%1 %2 %3 proto=%4 src=%5 dst=%6 process=%7 user=%8\n")
        .arg(access.time.toUTC().toString(Qt::ISODateWithMs),
             access.direction == Direction::In ? QStringLiteral("IN ") : QStringLiteral("OUT"),
             access.accepted ? QStringLiteral("ACCEPT") : QStringLiteral("BLOCK "),
             enumName(access.ends.protocol),
             endpointText(access.ends.source, access.ends.sourcePort),
             endpointText(access.ends.destination, access.ends.destinationPort),
             safe(access.process), safe(access.user));
}

void AccessLog::rotate() const
{
    const auto name = [this](int number) {
        return number == 0 ? m_path : m_path + QLatin1Char('.') + QString::number(number);
    };
    QFile::remove(name(m_files));
    for (int i = m_files - 1; i >= 0; --i) {
        QFile::rename(name(i), name(i + 1));
    }
}

Status AccessLog::write(const QList<Access>& accesses)
{
    if (m_path.isEmpty() || accesses.isEmpty()) {
        return {};
    }
    QFile file(m_path);
    if (file.size() > m_maximumSize) {
        rotate();
    }
    QByteArray lines;
    for (const auto& access : accesses) {
        lines += format(access).toUtf8();
    }
    if (!file.open(QIODevice::Append) || file.write(lines) != lines.size()) {
        return fail(ErrorCode::Io, QStringLiteral("Cannot write %1.").arg(m_path),
                    file.errorString());
    }
    (void)file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                              QFileDevice::ReadGroup);
    return {};
}

} // namespace netguard
