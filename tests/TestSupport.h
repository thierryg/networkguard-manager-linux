/// @file TestSupport.h
/// Fixtures and doubles shared by the test suites.
#pragma once

#include "core/ManagerService.h"
#include "core/Requests.h"

#include <QCoreApplication>
#include <QTemporaryDir>
#include <QTest>

#include <gmock/gmock.h>

#include <ostream>

// Readable values in the messages of GoogleTest.
inline void PrintTo(const QString& text, std::ostream* stream)
{
    *stream << '"' << text.toStdString() << '"';
}

namespace netguard {

inline void PrintTo(const Error& error, std::ostream* stream)
{
    *stream << error.fullText().toStdString();
}

namespace testing_support {

using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

inline QByteArray readFile(const QString& path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}
inline void writeFile(const QString& path, const QByteArray& content)
{
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile file(path);
    ASSERT_TRUE(file.open(QIODevice::WriteOnly)) << path.toStdString();
    file.write(content);
}

/// GoogleMock double of the process port.
class MockProcessRunner : public IProcessRunner
{
public:
    MOCK_METHOD(Result<ProcessOutput>, run, (const ProcessRequest&), (const, override));
    MOCK_METHOD(QString, findExecutable, (const QString&), (const, override));
};

/// Records the commands. The answers are chosen by the beginning of the command.
class FakeRunner : public IProcessRunner
{
public:
    Result<ProcessOutput> run(const ProcessRequest& request) const override
    {
        const QString command =
            (QStringList{request.program} + request.arguments).join(QLatin1Char(' '));
        commands.append(command);
        inputs.append(QString::fromUtf8(request.input));
        for (auto it = answers.cbegin(); it != answers.cend(); ++it) {
            if (command.startsWith(it.key())) {
                return *it;
            }
        }
        return ProcessOutput{};
    }
    QString findExecutable(const QString& name) const override
    {
        return missing.contains(name) ? QString() : QStringLiteral("/usr/bin/") + name;
    }
    [[nodiscard]] bool ran(const QString& text) const { return !commands.filter(text).isEmpty(); }

    QMap<QString, ProcessOutput> answers;
    QStringList missing;
    mutable QStringList commands;
    mutable QStringList inputs;
};

/// Engine that only remembers what it received.
class FakeBackend : public IFirewallBackend
{
public:
    explicit FakeBackend(QString identifier) : name(std::move(identifier)) {}
    QString id() const override { return name; }
    bool isAvailable() const override { return available; }
    bool supportsAudit() const override { return audit; }
    bool isActiveElsewhere() const override { return elsewhere; }
    Status supports(const FirewallRule&) const override { return support; }
    Result<QString> preview(const RuleSet& set) const override
    {
        return QStringLiteral("%1 rules").arg(set.rules.size());
    }
    Status apply(const RuleSet& set) override
    {
        if (!failure) {
            return failure;
        }
        applied = set;
        ++applications;
        active = true;
        return {};
    }
    Status clear() override
    {
        active = false;
        return {};
    }

    QString name;
    bool available{true}, audit{true}, elsewhere{false}, active{false};
    int applications{0};
    Status support, failure;
    RuleSet applied;
};

class FakeSensor : public ISensorLink
{
public:
    void start(const QJsonObject&) override { ready = true; }
    void configure(const QJsonObject& json) override { settings = json; }
    void restart() override { ++restarts; }
    void stop() override { ready = false; }
    bool isReady() const override { return ready; }
    void say(const QJsonObject& message) { emit messageReceived(message); }

    bool ready{false};
    int restarts{0};
    QJsonObject settings;
};

class FakeProcesses : public IProcessTable
{
public:
    QList<ListeningPort> listening() override { return ports; }
    QList<Connection> connections() override { return open; }
    ProcessInfo owner(Direction, const Endpoints&) override { return process; }

    QList<ListeningPort> ports;
    QList<Connection> open;
    ProcessInfo process;
};

class FakeProbe : public IExposureProbe
{
public:
    Result<QList<ProbeTarget>> run(const QList<ProbeTarget>& targets) override
    {
        seen = targets;
        if (!failure) {
            return std::unexpected(failure.error());
        }
        auto result = targets;
        for (auto& target : result) {
            target.state = closed.contains(target.port) ? PortState::Filtered : state;
        }
        return result;
    }
    QList<ProbeTarget> seen;
    PortState state{PortState::Open};
    QList<int> closed; ///< Ports that the simulated firewall stops.
    Status failure;
};

/// Service whose surroundings are all simulated.
struct ServiceFixture
{
    /// `everyEngine` also offers the engines that the unit tests do not need.
    explicit ServiceFixture(bool everyEngine = false)
    {
        ServiceParts parts;
        parts.store = std::move(*Store::open(QStringLiteral(":memory:")));
        parts.runner = runner;
        std::vector<std::unique_ptr<IFirewallBackend>> engines;
        for (auto** engine : {&nftables, &ufw}) {
            auto created = std::make_unique<FakeBackend>(
                engine == &nftables ? QStringLiteral("nftables") : QStringLiteral("ufw"));
            *engine = created.get();
            engines.push_back(std::move(created));
        }
        ufw->audit = false;
        for (const char* id : {"iptables", "firewalld", "ebpf"}) {
            if (everyEngine) {
                engines.push_back(std::make_unique<FakeBackend>(QLatin1String(id)));
                static_cast<FakeBackend*>(engines.back().get())->available =
                    QLatin1String(id) == QLatin1String("iptables");
            }
        }
        SystemInfo system;
        system.id = QStringLiteral("debian");
        system.family = QStringLiteral("debian");
        parts.firewalls = std::make_unique<FirewallCatalog>(std::move(engines), system, runner);
        parts.sensor = std::unique_ptr<ISensorLink>(sensor = new FakeSensor);
        parts.processes = std::unique_ptr<IProcessTable>(processes = new FakeProcesses);
        parts.probe = probe;
        parts.stateDirectory = directory.path();
        parts.root = directory.path() + QStringLiteral("/root");
        parts.updater.workDirectory = directory.path();
        parts.localAddresses = [] { return QSet<QString>{QStringLiteral("192.0.2.10")}; };
        parts.resolver = [](const QString& address,
                            const std::function<void(const QString&)>& done) {
            done(QStringLiteral("host-") + address);
        };
        service = std::make_unique<ManagerService>(std::move(parts));
    }

    QTemporaryDir directory;
    std::shared_ptr<FakeRunner> runner = std::make_shared<FakeRunner>();
    std::shared_ptr<FakeProbe> probe = std::make_shared<FakeProbe>();
    FakeBackend* nftables{nullptr};
    FakeBackend* ufw{nullptr};
    FakeSensor* sensor{nullptr};
    FakeProcesses* processes{nullptr};
    std::unique_ptr<ManagerService> service;
};

inline BlockedFlow blockedFlow(const QString& source = QStringLiteral("203.0.113.5"), int port = 22,
                               Protocol protocol = Protocol::Tcp)
{
    BlockedFlow flow;
    flow.ends = {protocol,
                 source.contains(QLatin1Char(':')) ? IpFamily::V6 : IpFamily::V4,
                 source,
                 40000,
                 QStringLiteral("192.0.2.10"),
                 port};
    flow.first = flow.last = QDateTime::currentDateTime();
    return flow;
}

} // namespace testing_support
} // namespace netguard
