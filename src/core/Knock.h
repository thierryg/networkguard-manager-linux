/// @file Knock.h
/// Port knocking: recognition of the sequences and of the signed packets.
#pragma once

#include "core/ProcessRunner.h"
#include "core/Types.h"

#include <QSet>

namespace netguard {

/// Verifies a sequence before it is saved. The program must belong to root, because
/// it is started by the service.
[[nodiscard]] Status validateKnock(const KnockSequence& sequence);

/// Verifies that only root can modify a program.
[[nodiscard]] Status validateProgram(const QString& path);

/// Packet that opens an access without revealing a reusable sequence: time, random
/// number, then HMAC-SHA256 of both with the port.
class SignedKnock
{
public:
    static constexpr int kSize = 8 + 16 + 32;
    static constexpr qint64 kToleranceSeconds = 60;

    [[nodiscard]] static QByteArray create(const QByteArray& secret, int port, qint64 time,
                                           const QByteArray& random = {});
    [[nodiscard]] static bool verify(const QByteArray& packet, const QByteArray& secret, int port,
                                     qint64 now);
    /// New random key, in hexadecimal.
    [[nodiscard]] static QString newSecret();
};

/// Follows the progress of each remote computer (State).
class KnockEngine
{
public:
    void setSequences(const QList<KnockSequence>& sequences);
    [[nodiscard]] QStringList steps() const;
    [[nodiscard]] QList<int> signedPorts() const;

    /// Sequence that this packet completes, if any.
    [[nodiscard]] std::optional<KnockSequence> knock(const QString& source, const QString& step,
                                                     qint64 nowMilliseconds);
    [[nodiscard]] std::optional<KnockSequence> signedPacket(const QByteArray& data, int port,
                                                            qint64 nowSeconds);
    /// Forgets the progress of a computer, for example because it scans the ports.
    void reset(const QString& source);

private:
    struct Progress
    {
        qsizetype step{0};
        qint64 started{0};
    };
    QList<KnockSequence> m_sequences;
    QHash<QPair<QString, qint64>, Progress> m_progress;
    QHash<QByteArray, qint64> m_used; ///< Signed packets already accepted, against replay.
};

/// Starts the program of a sequence, without shell, with the rights of its account.
[[nodiscard]] Status runKnockProgram(const KnockSequence& sequence, const QString& source,
                                     QObject* parent);

} // namespace netguard
