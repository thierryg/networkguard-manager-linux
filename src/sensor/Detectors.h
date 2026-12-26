/// @file Detectors.h
/// Detection of attacks in a stream of packets.
#pragma once

#include "core/Result.h"
#include "sensor/Packet.h"

#include <QHash>
#include <QSet>

#include <deque>
#include <functional>
#include <memory>
#include <vector>

namespace netguard {

/// Description of an attack in data/catalog/attacks.json.
struct AttackInfo
{
    QString id{};
    QString name{};
    QStringList cves{};
    Severity severity{Severity::Medium};
    int osi{3};
    QString description{};

    static void describe(auto&& v, auto& s)
    {
        v("id", s.id);
        v("name", s.name);
        v("cves", s.cves);
        v("severity", s.severity);
        v("osi", s.osi);
        v("description", s.description);
    }
};

/// Content that betrays the use of a vulnerability. The patterns are text where
/// "|90 90|" stands for bytes in hexadecimal. Letters are compared without case.
struct Signature
{
    AttackInfo info{};
    Protocol protocol{Protocol::Tcp};
    QSet<int> ports{};       ///< Empty for any port.
    QList<QByteArray> all{}; ///< Every pattern must be present.
    QList<QByteArray> any{}; ///< At least one must be present, when there are some.
    bool percentDecoding{false};

    [[nodiscard]] bool matches(const Packet& packet, const QByteArray& lower,
                               const QByteArray& decoded) const;
};

/// Attacks that the program knows.
class SignatureCatalog
{
public:
    [[nodiscard]] static Result<SignatureCatalog> parse(const QByteArray& json);
    [[nodiscard]] AttackInfo info(const QString& id) const;
    [[nodiscard]] const std::vector<Signature>& signatures() const { return m_signatures; }
    [[nodiscard]] QList<AttackInfo> all() const { return m_infos.values(); }
    [[nodiscard]] static Result<QByteArray> parsePattern(const QString& text);

private:
    QHash<QString, AttackInfo> m_infos;
    std::vector<Signature> m_signatures;
};

/// Limits above which a repetition becomes an attack.
struct Thresholds
{
    int synPerSecond{200};
    int udpPerSecond{1000};
    int icmpPerSecond{100};
    int arpPerSecond{100};
    int scannedPorts{15};
    int sweptHosts{40};
    int loginsPerMinute{12};
    int longDnsNames{20};
};

/// Receives the identifier of the attack and what was observed.
using Report = std::function<void(const QString& id, const QString& evidence)>;

/// One family of attacks (Chain of responsibility: every detector sees every packet).
class IDetector
{
public:
    virtual ~IDetector() = default;
    /// `now` is a monotonic time in milliseconds.
    virtual void inspect(const Packet& packet, qint64 now, const Report& report) = 0;
};

/// Recognizes the senders whose address is real. Anybody can write a false source on a
/// packet, but only its owner receives the answer, and with it the random number that
/// the next packet has to repeat.
class Conversations
{
public:
    /// Fills Packet::conversation and Packet::newConversation.
    void inspect(Packet& packet);

private:
    struct State
    {
        std::uint32_t sequence{0};
        bool verified{false};
    };
    static constexpr qsizetype kMaximum = 16384;
    QHash<QPair<IpAddress, int>, State> m_states; ///< Remote address, then both ports.
};

/// Runs every detector and groups the repetitions.
class DetectionEngine
{
public:
    using Found = std::function<void(const Attack& attack)>;

    DetectionEngine(SignatureCatalog catalog, Thresholds thresholds, Found found);
    ~DetectionEngine();

    void inspect(Packet packet, qint64 now);
    /// Sends the attacks that are still counted.
    void flush(qint64 now, bool everything = false);

    /// Repetitions of an attack are sent together after this delay.
    static constexpr qint64 kGroupingMilliseconds = 5000;

private:
    struct Pending
    {
        Attack attack;
        qint64 since;
    };
    SignatureCatalog m_catalog;
    Found m_found;
    Conversations m_conversations;
    std::vector<std::unique_ptr<IDetector>> m_detectors;
    QHash<QString, Pending> m_pending;
};

} // namespace netguard
