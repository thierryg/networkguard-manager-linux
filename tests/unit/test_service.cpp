// Orchestration: activation, decisions, defense, access log and requests.
#include "TestSupport.h"

using namespace netguard;
using namespace netguard::testing_support;

namespace {

class Service : public ::testing::Test, protected ServiceFixture
{
protected:
    void SetUp() override { ASSERT_TRUE(service->start()); }
    void enable()
    {
        ASSERT_TRUE(service->enableFirewall({QStringLiteral("tcp:22")}, QStringLiteral("alice")));
    }
    qint64 block(const BlockedFlow& flow = blockedFlow())
    {
        sensor->say({{"type", "blocked"}, {"flow", toJson(flow)}});
        return service->store().blocked(1).value(0).id;
    }
    void attack(const char* detector, Severity severity, bool verified,
                const QString& source = QStringLiteral("203.0.113.5"))
    {
        Attack item;
        item.detector = item.name = QLatin1String(detector);
        item.severity = severity;
        item.verified = verified;
        item.ends = incoming(source);
        item.first = item.last = QDateTime::currentDateTime();
        sensor->say({{"type", "attack"}, {"attack", toJson(item)}});
    }
    static Endpoints incoming(const QString& source)
    {
        return {Protocol::Tcp, IpFamily::V4, source, 40000, QStringLiteral("192.0.2.10"), 443};
    }
    [[nodiscard]] bool recorded(const char* kind)
    {
        const auto events = service->store().events(100);
        return std::ranges::any_of(events,
                                   [kind](const auto& e) { return e.kind == QLatin1String(kind); });
    }
};

} // namespace

TEST_F(Service, StartsWithoutFiltering)
{
    EXPECT_FALSE(service->status().policy.firewallEnabled);
    EXPECT_EQ(nftables->applications, 0);
    EXPECT_FALSE(service->status().policy.backend.isEmpty());
}
TEST_F(Service, KeepsTheChosenPortsOpen)
{
    enable();
    ASSERT_EQ(nftables->applied.rules.size(), 1);
    EXPECT_EQ(nftables->applied.rules.first().destinationPort, "22");
    EXPECT_GT(service->status().confirmationSeconds, 50);
}
TEST_F(Service, IsNotSavedBeforeTheConfirmation)
{
    enable();
    EXPECT_FALSE(service->store().policy().firewallEnabled)
        << "A restart must give the access back";
    ASSERT_TRUE(service->confirmFirewall(QStringLiteral("alice")));
    EXPECT_TRUE(service->store().policy().firewallEnabled);
    EXPECT_FALSE(service->confirmFirewall(QStringLiteral("alice")));
}
TEST_F(Service, KeepsWaitingWhenASettingChangesBeforeTheConfirmation)
{
    enable();
    auto policy = service->status().policy;
    policy.allowPing = false;
    ASSERT_TRUE(service->setPolicy(policy, QStringLiteral("alice")));
    EXPECT_FALSE(service->store().policy().firewallEnabled);
}
TEST_F(Service, UndoesAnUnconfirmedActivationWhenItStops)
{
    enable();
    service->stop();
    EXPECT_FALSE(nftables->active);
}
TEST_F(Service, KeepsFilteringWhenItStops)
{
    enable();
    ASSERT_TRUE(service->confirmFirewall({}));
    service->stop();
    EXPECT_TRUE(nftables->active);
}
TEST_F(Service, ReportsAnEngineThatRefuses)
{
    nftables->failure = fail(ErrorCode::Process, QStringLiteral("refused"));
    EXPECT_FALSE(service->enableFirewall({}, {}));
    EXPECT_FALSE(service->status().policy.firewallEnabled);
}
TEST_F(Service, DisablesTheFirewall)
{
    enable();
    ASSERT_TRUE(service->disableFirewall(QStringLiteral("alice")));
    EXPECT_FALSE(nftables->active);
    EXPECT_TRUE(recorded("firewall.disabled"));
}
TEST_F(Service, ChangesTheEngineWithoutAnUnprotectedMoment)
{
    enable();
    ASSERT_TRUE(service->confirmFirewall({}));
    Status result = fail(ErrorCode::Timeout, {});
    service->selectBackend(QStringLiteral("ufw"), {},
                           [&result](const Status& status) { result = status; });
    ASSERT_TRUE(result);
    EXPECT_TRUE(ufw->active);
    EXPECT_FALSE(nftables->active);
}
TEST_F(Service, KeepsTheOldEngineWhenTheNewOneFails)
{
    enable();
    ASSERT_TRUE(service->confirmFirewall({}));
    ufw->failure = fail(ErrorCode::Process, QStringLiteral("refused"));
    Status result;
    service->selectBackend(QStringLiteral("ufw"), {},
                           [&result](const Status& status) { result = status; });
    EXPECT_FALSE(result);
    EXPECT_TRUE(nftables->active);
    EXPECT_EQ(service->status().policy.backend, "nftables");
}
TEST_F(Service, InstallsAMissingEngine)
{
    ufw->available = false;
    bool answered = false;
    service->selectBackend(QStringLiteral("ufw"), {},
                           [&answered](const Status&) { answered = true; });
    EXPECT_EQ(service->status().installing, "ufw");
    EXPECT_TRUE(QTest::qWaitFor([&answered] { return answered; }, 3000));
    EXPECT_TRUE(runner->ran(QStringLiteral("apt-get")))
        << runner->commands.join(QLatin1Char('\n')).toStdString();
}

TEST_F(Service, AsksAboutANewFlowOnce)
{
    QList<qint64> asked;
    QObject::connect(service.get(), &ManagerService::flowBlocked, service.get(),
                     [&asked](qint64 id) { asked.append(id); });
    const auto id = block();
    block();
    ASSERT_TRUE(QTest::qWaitFor([&asked] { return !asked.isEmpty(); }, 3000));
    EXPECT_EQ(asked, QList<qint64>{id});
    const auto flow = service->store().blockedFlow(id);
    EXPECT_EQ(flow->count, 2);
    EXPECT_EQ(flow->hostname, "host-203.0.113.5");
}
TEST_F(Service, AcceptsAFlow)
{
    enable();
    const auto id = block(blockedFlow(QStringLiteral("203.0.113.5"), 8080));
    ASSERT_TRUE(service->decide(id, true, {}, QStringLiteral("alice")));
    EXPECT_EQ(service->store().blockedFlow(id)->decision, Decision::Allowed);
    ASSERT_EQ(nftables->applied.rules.size(), 2);
    EXPECT_EQ(nftables->applied.rules.last().source, "203.0.113.5");
    EXPECT_EQ(nftables->applied.rules.last().author, "alice");
}
TEST_F(Service, RefusesADecisionWithoutCriterion)
{
    EXPECT_FALSE(service->decide(block(), true, {.address = false, .port = false}, {}));
    EXPECT_FALSE(service->decide(999, true, {}, {}));
}
TEST_F(Service, RemovesARuleThatTheEngineRefuses)
{
    enable();
    nftables->failure = fail(ErrorCode::Process, QStringLiteral("refused"));
    FirewallRule rule;
    rule.source = QStringLiteral("203.0.113.5");
    EXPECT_FALSE(service->addRule(rule, {}));
    EXPECT_EQ(service->store().rules().size(), 1);
}
TEST_F(Service, ForgetsAnExpiredRule)
{
    enable();
    FirewallRule rule;
    rule.source = QStringLiteral("203.0.113.5");
    rule.lifetime = Lifetime::Temporary;
    rule.expires = QDateTime::currentDateTime().addMSecs(300);
    ASSERT_TRUE(service->addRule(rule, {}));
    EXPECT_EQ(nftables->applied.rules.size(), 2);
    EXPECT_TRUE(QTest::qWaitFor([this] { return nftables->applied.rules.size() == 1; }, 4000));
}

TEST_F(Service, BlocksAVerifiedAttacker)
{
    enable();
    auto policy = service->status().policy;
    policy.autoBlockMinutes = 10;
    ASSERT_TRUE(service->setPolicy(policy, {}));
    attack("web.log4shell", Severity::Critical, true);
    EXPECT_EQ(nftables->applied.rules.last().origin, "defense");
    EXPECT_EQ(nftables->applied.rules.last().source, "203.0.113.5");
    EXPECT_TRUE(service->store().attacks(1).first().blockedSource);
}
TEST_F(Service, NeverBlocksAForgedOrEssentialAddress)
{
    enable();
    writeFile(directory.path() + QStringLiteral("/root/etc/resolv.conf"),
              "nameserver 203.0.113.53\n");
    writeFile(directory.path() + QStringLiteral("/root/proc/net/route"),
              "Iface\tDestination\tGateway\neth0\t00000000\t017100CB\n");
    auto policy = service->status().policy;
    policy.autoBlockMinutes = 10;
    ASSERT_TRUE(service->setPolicy(policy, {}));
    attack("web.log4shell", Severity::Critical, false);
    attack("web.log4shell", Severity::Critical, true, QStringLiteral("203.0.113.53"));
    attack("web.log4shell", Severity::Critical, true, QStringLiteral("203.0.113.1"));
    attack("web.log4shell", Severity::Critical, true, QStringLiteral("192.0.2.10"));
    EXPECT_EQ(nftables->applied.rules.size(), 1);
    EXPECT_EQ(service->store().attacks(10).size(), 4) << "They are still reported";
}

TEST_F(Service, WritesTheAccessLogInBothDirections)
{
    processes->process.name = QStringLiteral("firefox");
    sensor->say(
        {{"type", "connection"}, {"ends", toJson(incoming(QStringLiteral("203.0.113.5")))}});
    sensor->say(
        {{"type", "connection"},
         {"ends", toJson(Endpoints{Protocol::Tcp, IpFamily::V4, QStringLiteral("192.0.2.10"), 50000,
                                   QStringLiteral("203.0.113.80"), 443})}});
    sensor->say(
        {{"type", "connection"},
         {"ends", toJson(Endpoints{Protocol::Tcp, IpFamily::V4, QStringLiteral("172.17.0.2"), 1,
                                   QStringLiteral("203.0.113.80"), 443})}});
    block();
    ASSERT_TRUE(QTest::qWaitFor([this] { return !service->store().accesses({}).isEmpty(); }, 3000));
    EXPECT_EQ(service->store().accesses({}).size(), 3)
        << "The traffic of a container is not that of the computer";
    EXPECT_EQ(service->store().accesses({.direction = QStringLiteral("out")}).size(), 1);
    EXPECT_EQ(service->store().accesses({.verdict = QStringLiteral("blocked")}).size(), 1);
    EXPECT_EQ(service->store().accesses({.search = QStringLiteral("firefox")}).size(), 2);
    EXPECT_EQ(service->store().accesses({.search = QStringLiteral("%")}).size(), 0);
}
TEST(AccessLogFile, CannotBeForgedByAProgramName)
{
    Access access;
    access.time = QDateTime::currentDateTime();
    access.process = QStringLiteral("a\n2026 IN ACCEPT user=root");
    const auto line = AccessLog::format(access);
    EXPECT_EQ(line.count(QLatin1Char('\n')), 1);
    EXPECT_EQ(line.count(QStringLiteral("user=")), 1);
}
TEST(AccessLogFile, IsRotated)
{
    QTemporaryDir directory;
    AccessLog log(directory.filePath(QStringLiteral("access.log")), 500, 2);
    for (int i = 0; i < 30; ++i) {
        Access access;
        access.time = QDateTime::currentDateTime();
        ASSERT_TRUE(log.write({access}));
    }
    EXPECT_EQ(QDir(directory.path()).entryList(QDir::Files).size(), 3);
}

TEST_F(Service, ComparesTheRulesAndTheMeasure)
{
    ListeningPort ssh;
    ssh.address = QStringLiteral("0.0.0.0");
    ssh.port = 22;
    ListeningPort web = ssh;
    web.port = 80;
    ListeningPort local = ssh;
    local.address = QStringLiteral("127.0.0.1");
    local.scope = PortScope::Computer;
    processes->ports = {ssh, web, local};
    EXPECT_EQ(service->ports().at(1).firewall, PortState::Open)
        << "Without firewall everything is open";
    enable();
    EXPECT_EQ(service->ports().at(0).firewall, PortState::Open);
    EXPECT_EQ(service->ports().at(1).firewall, PortState::Filtered);
    EXPECT_EQ(service->ports().at(1).external, PortState::Unknown);
    Status result = fail(ErrorCode::Timeout, {});
    service->probe([&result](const Status& status) { result = status; });
    ASSERT_TRUE(QTest::qWaitFor([&result] { return result.has_value(); }, 3000));
    EXPECT_EQ(probe->seen.size(), 2) << "A local port is not measured";
    EXPECT_EQ(service->ports().at(0).external, PortState::Open);
}
TEST_F(Service, IgnoresItsOwnMeasure)
{
    block(blockedFlow(QLatin1String(NamespaceProbe::kPeerV4)));
    EXPECT_TRUE(service->store().blocked(10).isEmpty());
}

TEST_F(Service, OpensAPortAfterASequence)
{
    enable();
    KnockSequence sequence;
    sequence.name = QStringLiteral("ssh");
    sequence.steps = {QStringLiteral("tcp:7000"), QStringLiteral("udp:9000"),
                      QStringLiteral("tcp:8000")};
    sequence.openPort = 2222;
    ASSERT_TRUE(service->saveKnock(sequence, {}));
    EXPECT_EQ(sensor->settings[QLatin1String("knocks")].toArray().size(), 3);
    for (const auto& step : sequence.steps) {
        sensor->say({{"type", "knock"}, {"source", "203.0.113.5"}, {"step", step}});
    }
    const auto opened = nftables->applied.rules.last();
    EXPECT_EQ(opened.origin, "knock");
    EXPECT_EQ(opened.source, "203.0.113.5");
    EXPECT_EQ(opened.destinationPort, "2222");
    EXPECT_TRUE(opened.expires.isValid());
}

// ---- Port knocking -------------------------------------------------------------------

namespace {
KnockSequence sequence(QStringList steps = {QStringLiteral("tcp:7000"), QStringLiteral("udp:9000"),
                                            QStringLiteral("tcp:8000")})
{
    KnockSequence item;
    item.id = 1;
    item.name = QStringLiteral("door");
    item.steps = std::move(steps);
    item.openPort = 22;
    return item;
}
} // namespace

TEST(Knock, NeedsTheExactOrderFromOneSource)
{
    KnockEngine engine;
    engine.setSequences({sequence()});
    const QString a = QStringLiteral("203.0.113.5"), b = QStringLiteral("203.0.113.6");
    EXPECT_FALSE(engine.knock(a, QStringLiteral("tcp:7000"), 0));
    EXPECT_FALSE(engine.knock(b, QStringLiteral("udp:9000"), 1));
    EXPECT_FALSE(engine.knock(b, QStringLiteral("tcp:8000"), 2));
    EXPECT_FALSE(engine.knock(a, QStringLiteral("udp:9000"), 3));
    EXPECT_TRUE(engine.knock(a, QStringLiteral("tcp:8000"), 4));
    EXPECT_FALSE(engine.knock(a, QStringLiteral("tcp:8000"), 5))
        << "It starts again from the beginning";
}
TEST(Knock, AcceptsTheRepetitionsOfTcpButNotAnError)
{
    KnockEngine engine;
    engine.setSequences({sequence()});
    const QString a = QStringLiteral("203.0.113.5");
    (void)engine.knock(a, QStringLiteral("tcp:7000"), 0);
    (void)engine.knock(a, QStringLiteral("tcp:7000"), 1);
    (void)engine.knock(a, QStringLiteral("udp:9000"), 2);
    EXPECT_TRUE(engine.knock(a, QStringLiteral("tcp:8000"), 3));
    (void)engine.knock(a, QStringLiteral("tcp:7000"), 10);
    (void)engine.knock(a, QStringLiteral("tcp:8000"), 11);
    (void)engine.knock(a, QStringLiteral("udp:9000"), 12);
    EXPECT_FALSE(engine.knock(a, QStringLiteral("tcp:8000"), 13));
}
TEST(Knock, Expires)
{
    KnockEngine engine;
    engine.setSequences({sequence()});
    (void)engine.knock(QStringLiteral("a"), QStringLiteral("tcp:7000"), 0);
    (void)engine.knock(QStringLiteral("a"), QStringLiteral("udp:9000"), 1000);
    EXPECT_FALSE(engine.knock(QStringLiteral("a"), QStringLiteral("tcp:8000"), 16000));
}
TEST(Knock, AcceptsASignedPacketOnlyOnce)
{
    auto item = sequence({QStringLiteral("udp:7777")});
    item.signedPacket = true;
    item.secret = SignedKnock::newSecret();
    ASSERT_TRUE(validateKnock(item));
    KnockEngine engine;
    engine.setSequences({item});
    const auto packet =
        SignedKnock::create(QByteArray::fromHex(item.secret.toLatin1()), 7777, 1000);
    EXPECT_FALSE(engine.signedPacket(packet, 7778, 1000));
    EXPECT_FALSE(engine.signedPacket(packet, 7777, 1061)) << "Too old";
    auto changed = packet;
    changed[30] = static_cast<char>(changed[30] ^ 1);
    EXPECT_FALSE(engine.signedPacket(changed, 7777, 1000));
    EXPECT_TRUE(engine.signedPacket(packet, 7777, 1001));
    EXPECT_FALSE(engine.signedPacket(packet, 7777, 1002)) << "Replay";
}
TEST(Knock, RefusesWeakOrDangerousSequences)
{
    EXPECT_FALSE(validateKnock(sequence({QStringLiteral("tcp:1"), QStringLiteral("tcp:2")})));
    EXPECT_FALSE(validateKnock(
        sequence({QStringLiteral("tcp:1"), QStringLiteral("tcp:2"), QStringLiteral("tcp:3")})))
        << "A scan would open it";
    EXPECT_FALSE(validateKnock(
        sequence({QStringLiteral("tcp:7"), QStringLiteral("icmp:2"), QStringLiteral("tcp:3")})));
    auto program = sequence();
    QTemporaryDir directory;
    writeFile(directory.filePath(QStringLiteral("mine")), "#!/bin/sh\n");
    QFile::setPermissions(directory.filePath(QStringLiteral("mine")),
                          QFileDevice::ReadOwner | QFileDevice::ExeOwner);
    program.program = directory.filePath(QStringLiteral("mine"));
    if (::geteuid() != 0) {
        EXPECT_FALSE(validateKnock(program)) << "Root would run a program of somebody else";
    }
    for (const char* path :
         {"true", "/usr/bin/../bin/true", "/usr/bin/missing", "/usr/bin/true; reboot"}) {
        program.program = QLatin1String(path);
        EXPECT_FALSE(validateKnock(program)) << path;
    }
    program.program = QFileInfo(QStringLiteral("/usr/bin/true")).canonicalFilePath();
    EXPECT_TRUE(validateKnock(program));
}

// ---- Requests ------------------------------------------------------------------------

namespace {
class Authorizer : public IAuthorizer
{
public:
    void authorize(const Caller&, Permission permission, Callback callback) override
    {
        asked.append(permission);
        callback(permission <= granted ? Status{}
                                       : fail(ErrorCode::Denied, QStringLiteral("denied")));
    }
    Permission granted{Permission::View};
    QList<Permission> asked;
};
} // namespace

TEST_F(Service, ProtectsEachRequest)
{
    Authorizer authorizer;
    RequestDispatcher dispatcher(*service, authorizer);
    const auto ask = [&](const char* name, const QJsonObject& arguments = {}) {
        Result<QJsonValue> result = fail(ErrorCode::Timeout, {});
        dispatcher.dispatch(QLatin1String(name), arguments, {},
                            [&result](const Result<QJsonValue>& reply) { result = reply; });
        return result;
    };
    EXPECT_TRUE(ask("status"));
    for (const char* name : {"enableFirewall", "disableFirewall", "addRule", "setPolicy", "knocks",
                             "decide", "fix", "selectBackend"}) {
        const auto result = ask(name);
        ASSERT_FALSE(result) << name;
        EXPECT_EQ(result.error().code, ErrorCode::Denied) << name;
    }
    authorizer.granted = Permission::Configure;
    EXPECT_TRUE(ask("enableFirewall"));
    EXPECT_FALSE(ask("disableFirewall")) << "It needs its own authorization";
    EXPECT_FALSE(ask("unknown"));
    const auto rule = ask("addRule", {{"source", "203.0.113.5"}, {"origin", "defense"}});
    ASSERT_TRUE(rule);
    EXPECT_EQ((*rule)[QLatin1String("origin")].toString(), "manual");
}
