// Adapters: /proc, probe, corrections, SSH notice, storage and update.
#include "TestSupport.h"

#include <QTcpServer>
#include <QUdpSocket>

using namespace netguard;
using namespace netguard::testing_support;

namespace {
class Files : public ::testing::Test
{
protected:
    QString path(const char* name) const { return directory.path() + QLatin1String(name); }
    QTemporaryDir directory;
    std::shared_ptr<FakeRunner> runner = std::make_shared<FakeRunner>();
};
} // namespace

TEST_F(Files, ReadsTheSocketsOfTheKernel)
{
    writeFile(path("/proc/net/tcp"), "  sl  local_address rem_address   st tx_queue rx_queue tr "
                                     "tm->when retrnsmt   uid  timeout inode\n"
                                     "   0: 00000000:0016 00000000:0000 0A 00000000:00000000 "
                                     "00:00000000 00000000     0        0 111 1\n"
                                     "   1: 0100007F:1538 00000000:0000 0A 00000000:00000000 "
                                     "00:00000000 00000000     0        0 112 1\n"
                                     "   2: 0A0200C0:C350 507100CB:01BB 01 00000000:00000000 "
                                     "00:00000000 00000000     0        0 113 1\n");
    writeFile(
        path("/proc/net/tcp6"),
        "header\n   0: B80D0120000000000000000001000000:0050 00000000000000000000000000000000:0000 "
        "0A 00000000:00000000 00:00000000 00000000     0        0 114 1\n");
    writeFile(path("/proc/42/comm"), "sshd\n");
    QDir().mkpath(path("/proc/42/fd"));
    QFile::link(QStringLiteral("socket:[111]"), path("/proc/42/fd/3"));
    ProcTable table(directory.path());
    const auto ports = table.listening();
    ASSERT_EQ(ports.size(), 3);
    EXPECT_EQ(ports.at(0).port, 22);
    EXPECT_EQ(ports.at(0).process.name, "sshd");
    EXPECT_EQ(ports.at(0).scope, PortScope::Everywhere);
    EXPECT_EQ(ports.at(1).address, "2001:db8::1");
    EXPECT_EQ(ports.at(1).scope, PortScope::Interface);
    EXPECT_EQ(ports.at(2).scope, PortScope::Computer);
    const auto connections = table.connections();
    ASSERT_EQ(connections.size(), 1);
    EXPECT_EQ(connections.first().ends.source, "192.0.2.10");
    EXPECT_EQ(connections.first().ends.destination, "203.0.113.80");
    EXPECT_EQ(connections.first().ends.destinationPort, 443);
}
TEST(ProcTableReal, FindsThisProgram)
{
    QTcpServer server;
    ASSERT_TRUE(server.listen(QHostAddress::LocalHost));
    ProcTable table;
    const auto ports = table.listening();
    const auto mine = std::ranges::find_if(ports, [&server](const auto& p) {
        return p.port == server.serverPort() && p.protocol == Protocol::Tcp;
    });
    ASSERT_NE(mine, ports.end());
    EXPECT_EQ(mine->process.pid, QCoreApplication::applicationPid());
}
TEST(AssessPort, WarnsAboutInternalServices)
{
    ListeningPort port;
    port.port = 6379;
    EXPECT_EQ(assessPort(port).first, Severity::High);
    port.scope = PortScope::Computer;
    EXPECT_EQ(assessPort(port).first, Severity::Info);
}
TEST(AssessFlow, ExplainsTheRisk)
{
    auto announcement = blockedFlow(QStringLiteral("192.168.1.4"), 1900, Protocol::Udp);
    announcement.ends.destination = QStringLiteral("239.255.255.250");
    assessFlow(announcement, false);
    EXPECT_EQ(announcement.risk, Severity::Info);
    BlockedFlow out;
    out.direction = Direction::Out;
    out.ends = {Protocol::Tcp,
                IpFamily::V4,
                QStringLiteral("192.0.2.10"),
                1,
                QStringLiteral("8.8.8.8"),
                445};
    out.process.path = QStringLiteral("/tmp/x (deleted)");
    assessFlow(out, false);
    EXPECT_EQ(out.risk, Severity::High);
    EXPECT_TRUE(out.reasons.contains(QStringLiteral("temporary-program")) &&
                out.reasons.contains(QStringLiteral("internal-protocol-to-internet")));
}

TEST(Probe, DistinguishesTheStates)
{
    QTcpServer open;
    ASSERT_TRUE(open.listen(QHostAddress::LocalHost));
    quint16 closed = 0;
    {
        QTcpServer temporary;
        ASSERT_TRUE(temporary.listen(QHostAddress::LocalHost));
        closed = temporary.serverPort();
    }
    QUdpSocket silent;
    ASSERT_TRUE(silent.bind(QHostAddress::LocalHost));
    const QString local = QStringLiteral("127.0.0.1");
    QList<ProbeTarget> targets{{local, Protocol::Tcp, open.serverPort()},
                               {local, Protocol::Tcp, closed},
                               {local, Protocol::Udp, closed},
                               {local, Protocol::Udp, silent.localPort()}};
    probePorts(targets, std::chrono::milliseconds{300});
    EXPECT_EQ(targets.at(0).state, PortState::Open);
    EXPECT_EQ(targets.at(1).state, PortState::Closed);
    EXPECT_EQ(targets.at(2).state, PortState::Closed);
    EXPECT_EQ(targets.at(3).state, PortState::Filtered);
}
TEST_F(Files, AlwaysRemovesTheNamespaceOfTheProbe)
{
    runner->answers[QStringLiteral("ip -n networkguard-probe link set networkguard")] = {1, {}, {}};
    runner->answers[QStringLiteral("ip netns exec")] = {1, {}, "failed"};
    EXPECT_FALSE(NamespaceProbe(runner, QStringLiteral("/client"))
                     .run({{QStringLiteral("198.18.213.1"), Protocol::Tcp, 22}}));
    EXPECT_EQ(runner->commands.last(), "ip netns delete networkguard-probe");
}

TEST_F(Files, AppliesAndUndoesACorrection)
{
    writeFile(path("/proc/sys/net/ipv4/conf/all/accept_redirects"), "1\n");
    const HardeningActions actions(runner, path("/state"), directory.path());
    const QString id = QStringLiteral("network-settings");
    ASSERT_TRUE(actions.apply(id));
    EXPECT_TRUE(actions.isApplied(id));
    EXPECT_TRUE(readFile(directory.path() + HardeningActions::filePath(id))
                    .contains("accept_redirects = 0"));
    writeFile(path("/proc/sys/net/ipv4/conf/all/accept_redirects"), "0\n"); // Effect of sysctl.
    ASSERT_TRUE(actions.apply(id)) << "A second time must not forget the original value";
    ASSERT_TRUE(actions.revert(id));
    EXPECT_FALSE(actions.isApplied(id));
    EXPECT_EQ(readFile(path("/proc/sys/net/ipv4/conf/all/accept_redirects")).trimmed(), "1");
    EXPECT_FALSE(actions.apply(QStringLiteral("../../etc/passwd")));
}
TEST_F(Files, EvaluatesTheComputer)
{
    writeFile(path("/proc/sys/net/ipv4/tcp_syncookies"), "0\n");
    writeFile(path("/proc/sys/net/ipv4/conf/all/rp_filter"), "2\n");
    writeFile(path("/sys/bus/usb/devices/usb1/authorized_default"), "1\n");
    runner->answers[QStringLiteral("/usr/bin/sshd -T")] = {
        0, "port 22\npermitrootlogin yes\npasswordauthentication no\n", {}};
    const HardeningActions actions(runner, path("/state"), directory.path());
    const auto checks = HostAudit(runner, actions, directory.path()).run({.firewall = false});
    const auto state = [&checks](const char* id) {
        const auto found = std::ranges::find(checks, QLatin1String(id), &HostCheck::id);
        return found == checks.end() ? CheckState::Unknown : found->state;
    };
    EXPECT_EQ(state("network.firewall"), CheckState::Fail);
    EXPECT_EQ(state("network.syn-cookies"), CheckState::Warning);
    EXPECT_EQ(state("network.spoofing"), CheckState::Pass);
    EXPECT_EQ(state("network.redirects"), CheckState::NotApplicable);
    EXPECT_EQ(state("ssh.root-login"), CheckState::Fail);
    EXPECT_EQ(state("ssh.passwords"), CheckState::Pass);
    EXPECT_EQ(state("usb.new-devices"), CheckState::Warning);
    EXPECT_EQ(state("usb.rare-drivers"), CheckState::Warning);
}

TEST_F(Files, InstallsTheSshNoticeInSeparateFiles)
{
    writeFile(path("/etc/ssh/sshd_config"), "Include /etc/ssh/sshd_config.d/*.conf\nPort 22\n");
    writeFile(path("/etc/pam.d/sshd"), "session optional pam_motd.so\n");
    const SshNotice notice(runner, directory.path());
    ASSERT_TRUE(notice.apply(QStringLiteral("before"), QStringLiteral("after")));
    EXPECT_EQ(readFile(path("/etc/networkguard-manager/issue.net")), "before\n");
    EXPECT_EQ(readFile(path("/etc/motd.d/networkguard-manager")), "after\n");
    EXPECT_EQ(readFile(path("/etc/ssh/sshd_config")),
              "Include /etc/ssh/sshd_config.d/*.conf\nPort 22\n");
    EXPECT_TRUE(runner->ran(QStringLiteral("/usr/bin/sshd -t")));
    ASSERT_TRUE(notice.remove());
    EXPECT_FALSE(QFile::exists(path("/etc/motd.d/networkguard-manager")));
    EXPECT_FALSE(QFile::exists(path("/etc/ssh/sshd_config.d/10-networkguard-manager.conf")));
    EXPECT_FALSE(QFile::exists(path("/etc/networkguard-manager")));
}
TEST_F(Files, InstallsTheSshNoticeInExistingFilesOtherwise)
{
    writeFile(path("/etc/ssh/sshd_config"), "Port 22\nMatch User git\n  X11Forwarding no\n");
    writeFile(path("/etc/pam.d/sshd"), "session optional pam_motd.so motd=/run/motd.dynamic\n");
    writeFile(path("/etc/motd"), "Welcome\n");
    const SshNotice notice(runner, directory.path());
    ASSERT_TRUE(notice.apply(QStringLiteral("before"), QStringLiteral("after")));
    ASSERT_TRUE(notice.apply(QStringLiteral("before"), QStringLiteral("again")));
    EXPECT_TRUE(readFile(path("/etc/ssh/sshd_config")).startsWith("# BEGIN NetworkGuard"));
    EXPECT_EQ(readFile(path("/etc/motd")).count("BEGIN NetworkGuard"), 1);
    EXPECT_TRUE(readFile(path("/etc/motd")).contains("again"));
    ASSERT_TRUE(notice.remove());
    EXPECT_EQ(readFile(path("/etc/ssh/sshd_config")),
              "Port 22\nMatch User git\n  X11Forwarding no\n");
    EXPECT_EQ(readFile(path("/etc/motd")), "Welcome\n");
}
TEST_F(Files, NeverLeavesAConfigurationThatSshdRefuses)
{
    writeFile(path("/etc/ssh/sshd_config"), "Port 22\n");
    runner->answers[QStringLiteral("/usr/bin/sshd -t")] = {255, {}, "bad"};
    EXPECT_FALSE(
        SshNotice(runner, directory.path()).apply(QStringLiteral("a"), QStringLiteral("b")));
    EXPECT_EQ(readFile(path("/etc/ssh/sshd_config")), "Port 22\n");
    EXPECT_FALSE(runner->ran(QStringLiteral("reload")));
}

TEST_F(Files, KeepsTheDataAfterARestart)
{
    const QString file = path("/data.db");
    {
        auto store = std::move(*Store::open(file));
        Policy policy;
        policy.retentionDays = 7;
        ASSERT_TRUE(store->savePolicy(policy));
        FirewallRule rule;
        rule.comment = QStringLiteral("it's \"quoted\"");
        ASSERT_TRUE(store->addRule(rule));
    }
    auto store = std::move(*Store::open(file));
    EXPECT_EQ(store->policy().retentionDays, 7);
    ASSERT_EQ(store->rules().size(), 1);
    EXPECT_EQ(store->rules().first().comment, "it's \"quoted\"");
    EXPECT_FALSE(store->removeRule(999));
}
TEST(StoreHistory, IsPruned)
{
    auto store = std::move(*Store::open(QStringLiteral(":memory:")));
    Access old;
    old.time = QDateTime::currentDateTime().addDays(-40);
    Access recent;
    recent.time = QDateTime::currentDateTime();
    ASSERT_TRUE(store->addAccesses({old, recent}));
    ASSERT_TRUE(store->prune(QDateTime::currentDateTime().addDays(-30)));
    EXPECT_EQ(store->accesses({}).size(), 1);
}
TEST(StoreHistory, JoinsAnAttackThatContinues)
{
    auto store = std::move(*Store::open(QStringLiteral(":memory:")));
    Attack attack;
    attack.detector = QStringLiteral("scan.syn");
    attack.ends.source = QStringLiteral("203.0.113.5");
    attack.last = QDateTime::currentDateTime();
    ASSERT_TRUE(store->recordAttack(attack));
    attack.count = 9;
    const auto second = store->recordAttack(attack);
    EXPECT_EQ(second->count, 10);
    EXPECT_EQ(store->attacks(10).size(), 1);
    EXPECT_TRUE(
        store->isAttacker(QStringLiteral("203.0.113.5"), QDateTime::currentDateTime().addDays(-1)));
}
TEST(UpdaterSchedule, RetriesAfterAFailure)
{
    const auto now = QDateTime::currentDateTime();
    UpdateStatus status;
    EXPECT_TRUE(Updater::isDue(status, std::chrono::hours{24}, now));
    status.lastAttempt = now.addSecs(-60);
    EXPECT_FALSE(Updater::isDue(status, std::chrono::hours{24}, now));
    status.lastAttempt = now.addSecs(-4000);
    EXPECT_TRUE(Updater::isDue(status, std::chrono::hours{24}, now));
    status.lastSuccess = now.addSecs(-4000);
    EXPECT_FALSE(Updater::isDue(status, std::chrono::hours{24}, now));
}
TEST(PolicyLimits, RefusesValuesOutOfRange)
{
    EXPECT_TRUE(Policy{}.validate());
    Policy policy;
    policy.retentionDays = 0;
    EXPECT_FALSE(policy.validate());
    policy = {};
    policy.cveUpdateHours = -1;
    EXPECT_FALSE(policy.validate());
}
