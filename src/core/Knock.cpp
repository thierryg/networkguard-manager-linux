#include "core/Knock.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMessageAuthenticationCode>
#include <QProcess>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QTimer>
#include <QtEndian>

#include <grp.h>
#include <pwd.h>
#include <sys/stat.h>
#include <unistd.h>

namespace netguard {
namespace {

std::unexpected<Error> invalid(const QString& message)
{
    return fail(ErrorCode::InvalidArgument, message);
}

QByteArray signature(const QByteArray& content, const QByteArray& secret, int port)
{
    return QMessageAuthenticationCode::hash("networkguard-knock:" + QByteArray::number(port) + ':' +
                                                content,
                                            secret, QCryptographicHash::Sha256);
}

/// Compares in constant time, so the duration reveals nothing.
bool equal(const QByteArray& a, const QByteArray& b)
{
    if (a.size() != b.size()) {
        return false;
    }
    unsigned difference = 0;
    for (qsizetype i = 0; i < a.size(); ++i) {
        difference |= static_cast<unsigned>(static_cast<unsigned char>(a[i]) ^
                                            static_cast<unsigned char>(b[i]));
    }
    return difference == 0;
}

} // namespace

Status validateProgram(const QString& path)
{
    if (!path.startsWith(QLatin1Char('/')) || path != QDir::cleanPath(path)) {
        return invalid(QStringLiteral("The program needs an absolute path."));
    }
    struct stat information
    {
    };
    if (::stat(QFile::encodeName(path).constData(), &information) != 0 ||
        !S_ISREG(information.st_mode) || !(information.st_mode & 0111)) {
        return fail(ErrorCode::NotFound, QStringLiteral("%1 is not an executable file.").arg(path));
    }
    // Every directory of the path counts: its owner could replace the program.
    for (QString item = QFileInfo(path).canonicalFilePath();; item = QFileInfo(item).path()) {
        if (::stat(QFile::encodeName(item).constData(), &information) != 0 ||
            information.st_uid != 0 ||
            ((information.st_mode & 0022) && !(information.st_mode & S_ISVTX))) {
            return fail(
                ErrorCode::Denied,
                QStringLiteral("Only root must be able to modify the program and its directories."),
                item);
        }
        if (item == QLatin1String("/")) {
            break;
        }
    }
    return {};
}

Status validateKnock(const KnockSequence& sequence)
{
    if (sequence.name.trimmed().isEmpty() || sequence.name.size() > 60) {
        return invalid(QStringLiteral("The sequence needs a name of at most 60 characters."));
    }
    static const QRegularExpression stepFormat(QStringLiteral("^(tcp|udp):([1-9][0-9]{0,4})$"));
    QList<int> ports;
    for (const auto& step : sequence.steps) {
        const auto match = stepFormat.match(step);
        if (!match.hasMatch() || match.captured(2).toInt() > 65535) {
            return invalid(QStringLiteral("\"%1\" is not a step. Write for example tcp:7000.")
                               .arg(step.left(40)));
        }
        ports.append(match.captured(2).toInt());
    }
    if (sequence.signedPacket) {
        if (sequence.steps.size() != 1 ||
            !sequence.steps.first().startsWith(QLatin1String("udp:"))) {
            return invalid(QStringLiteral("A signed packet uses exactly one UDP port."));
        }
        if (QByteArray::fromHex(sequence.secret.toLatin1()).size() < 32) {
            return invalid(QStringLiteral("The key of the signed packet needs 32 bytes."));
        }
    } else {
        if (sequence.steps.size() < 3 || sequence.steps.size() > 10) {
            return invalid(QStringLiteral("A sequence needs between 3 and 10 steps."));
        }
        if (std::ranges::is_sorted(ports) || std::ranges::is_sorted(ports, std::greater{})) {
            return invalid(QStringLiteral("The ports must not be in ascending or descending order: "
                                          "a port scan would open the access."));
        }
    }
    if (sequence.windowSeconds < 1 || sequence.windowSeconds > 300 || sequence.openSeconds < 5 ||
        sequence.openSeconds > 86400 || sequence.openPort < 0 || sequence.openPort > 65535) {
        return invalid(QStringLiteral("A duration or a port is out of range."));
    }
    if (sequence.openPort > 0 && sequence.openProtocol != Protocol::Tcp &&
        sequence.openProtocol != Protocol::Udp) {
        return invalid(QStringLiteral("The port to open needs the protocol TCP or UDP."));
    }
    if (sequence.openPort == 0 && sequence.program.isEmpty()) {
        return invalid(QStringLiteral("Choose a port to open, a program to start, or both."));
    }
    if (!sequence.program.isEmpty()) {
        if (!::getpwnam(sequence.account.toLocal8Bit().constData())) {
            return fail(ErrorCode::NotFound,
                        QStringLiteral("The account %1 does not exist.").arg(sequence.account));
        }
        return validateProgram(sequence.program);
    }
    return {};
}

QByteArray SignedKnock::create(const QByteArray& secret, int port, qint64 time,
                               const QByteArray& random)
{
    QByteArray content(8, '\0');
    qToBigEndian(time, content.data());
    if (random.size() == 16) {
        content += random;
    } else {
        std::array<quint32, 4> values{};
        QRandomGenerator::system()->fillRange(values.data(), static_cast<qsizetype>(values.size()));
        content.append(reinterpret_cast<const char*>(values.data()), 16);
    }
    return content + signature(content, secret, port);
}

bool SignedKnock::verify(const QByteArray& packet, const QByteArray& secret, int port, qint64 now)
{
    if (packet.size() != kSize || secret.isEmpty()) {
        return false;
    }
    const QByteArray content = packet.left(24);
    const auto time = qFromBigEndian<qint64>(content.constData());
    return equal(packet.mid(24), signature(content, secret, port)) &&
           time >= now - kToleranceSeconds && time <= now + kToleranceSeconds;
}

QString SignedKnock::newSecret()
{
    std::array<quint32, 8> values{};
    QRandomGenerator::system()->fillRange(values.data(), static_cast<qsizetype>(values.size()));
    return QString::fromLatin1(
        QByteArray(reinterpret_cast<const char*>(values.data()), 32).toHex());
}

void KnockEngine::setSequences(const QList<KnockSequence>& sequences)
{
    m_sequences.clear();
    std::ranges::copy_if(sequences, std::back_inserter(m_sequences), &KnockSequence::enabled);
    m_progress.clear();
}

QStringList KnockEngine::steps() const
{
    QStringList result;
    for (const auto& sequence : m_sequences) {
        if (!sequence.signedPacket) {
            result += sequence.steps;
        }
    }
    result.removeDuplicates();
    return result;
}

QList<int> KnockEngine::signedPorts() const
{
    QList<int> result;
    for (const auto& sequence : m_sequences) {
        if (sequence.signedPacket) {
            result.append(sequence.steps.value(0).section(QLatin1Char(':'), 1).toInt());
        }
    }
    return result;
}

std::optional<KnockSequence> KnockEngine::knock(const QString& source, const QString& step,
                                                qint64 now)
{
    if (m_progress.size() > 4096) {
        m_progress.clear(); // Forged sources must not fill the memory.
    }
    std::optional<KnockSequence> completed;
    for (const auto& sequence : m_sequences) {
        if (sequence.signedPacket) {
            continue;
        }
        auto& progress = m_progress[{source, sequence.id}];
        if (progress.step > 0 && now - progress.started > sequence.windowSeconds * 1000LL) {
            progress = {};
        }
        // TCP sends the same packet again when nobody answers.
        if (progress.step > 0 && step == sequence.steps.at(progress.step - 1) &&
            step != sequence.steps.at(progress.step)) {
            continue;
        }
        if (step == sequence.steps.at(progress.step)) {
            if (progress.step++ == 0) {
                progress.started = now;
            }
        } else {
            progress = step == sequence.steps.first() ? Progress{1, now} : Progress{};
        }
        if (progress.step == sequence.steps.size()) {
            progress = {};
            completed = sequence;
        }
    }
    return completed;
}

std::optional<KnockSequence> KnockEngine::signedPacket(const QByteArray& data, int port, qint64 now)
{
    m_used.removeIf([now](const auto& item) {
        return now - item.value() > 3 * SignedKnock::kToleranceSeconds;
    });
    for (const auto& sequence : m_sequences) {
        if (sequence.signedPacket &&
            sequence.steps.value(0) == QStringLiteral("udp:%1").arg(port) &&
            SignedKnock::verify(data, QByteArray::fromHex(sequence.secret.toLatin1()), port, now) &&
            !m_used.contains(data)) {
            m_used.insert(data, now);
            return sequence;
        }
    }
    return std::nullopt;
}

void KnockEngine::reset(const QString& source)
{
    m_progress.removeIf([&source](const auto& item) { return item.key().first == source; });
}

Status runKnockProgram(const KnockSequence& sequence, const QString& source, QObject* parent)
{
    // Verified again: the file can have changed since the sequence was saved.
    if (const auto status = validateProgram(sequence.program); !status) {
        return status;
    }
    auto* process = new QProcess(parent);
    if (::geteuid() == 0) {
        const auto* account = ::getpwnam(sequence.account.toLocal8Bit().constData());
        if (!account) {
            process->deleteLater();
            return fail(ErrorCode::NotFound,
                        QStringLiteral("The account %1 does not exist.").arg(sequence.account));
        }
        const uid_t uid = account->pw_uid;
        const gid_t gid = account->pw_gid;
        process->setChildProcessModifier([uid, gid] {
            // Only functions that are safe between fork() and exec().
            if (::setgroups(0, nullptr) != 0 || ::setresgid(gid, gid, gid) != 0 ||
                ::setresuid(uid, uid, uid) != 0) {
                ::_exit(126);
            }
        });
    }
    QProcessEnvironment environment;
    environment.insert(QStringLiteral("PATH"), QStringLiteral("/usr/sbin:/usr/bin:/sbin:/bin"));
    environment.insert(QStringLiteral("KNOCK_SOURCE"), source);
    environment.insert(QStringLiteral("KNOCK_NAME"), sequence.name);
    process->setProcessEnvironment(environment);
    process->setWorkingDirectory(QStringLiteral("/"));
    process->setStandardInputFile(QProcess::nullDevice());
    process->setStandardOutputFile(QProcess::nullDevice());
    process->setStandardErrorFile(QProcess::nullDevice());
    QObject::connect(process, &QProcess::finished, process, &QObject::deleteLater);
    QTimer::singleShot(std::chrono::minutes{10}, process, [process] { process->kill(); });
    process->start(sequence.program, sequence.arguments);
    if (!process->waitForStarted(3000)) {
        const QString problem = process->errorString();
        process->deleteLater();
        return fail(ErrorCode::Process,
                    QStringLiteral("%1 could not be started.").arg(sequence.program), problem);
    }
    return {};
}

} // namespace netguard
