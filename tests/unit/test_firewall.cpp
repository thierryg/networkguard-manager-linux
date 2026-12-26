// Rules, and what each engine makes of them.
#include "TestSupport.h"

using namespace netguard;
using namespace netguard::testing_support;

namespace {

FirewallRule rule(RuleAction action, Direction direction, Protocol protocol,
                  const char* source = "", const char* ports = "")
{
    FirewallRule result;
    result.action = action;
    result.direction = direction;
    result.protocol = protocol;
    result.source = QLatin1String(source);
    result.destinationPort = QLatin1String(ports);
    return *normalizeRule(result);
}
Endpoints incoming(const char* source, int port, Protocol protocol = Protocol::Tcp)
{
    return {protocol,
            QLatin1String(source).contains(QLatin1Char(':')) ? IpFamily::V6 : IpFamily::V4,
            QLatin1String(source),
            40000,
            QStringLiteral("192.0.2.10"),
            port};
}

} // namespace

TEST(Normalize, WritesNetworksInCanonicalForm)
{
    EXPECT_EQ(*normalizeNetwork(QStringLiteral("192.0.2.77/24")), "192.0.2.0/24");
    EXPECT_EQ(*normalizeNetwork(QStringLiteral(" 2001:DB8:0::1 ")), "2001:db8::1");
    EXPECT_EQ(*normalizeNetwork(QStringLiteral("192.0.2.5/32")), "192.0.2.5");
}
TEST(Normalize, WritesPortsInCanonicalForm)
{
    EXPECT_EQ(*normalizePorts(QStringLiteral(" 443, 80 ,8000-8010")), "443,80,8000-8010");
    for (const char* wrong : {"0", "65536", "9-3", "a", "80;reboot", "1-"}) {
        EXPECT_FALSE(normalizePorts(QLatin1String(wrong))) << wrong;
    }
}

/// Text that would change the meaning of a script if it reached one.
class Injection : public ::testing::TestWithParam<const char*>
{
};
TEST_P(Injection, IsRefusedInEveryField)
{
    const QString text = QLatin1String(GetParam());
    for (QString FirewallRule::*field :
         {&FirewallRule::source, &FirewallRule::destination, &FirewallRule::sourcePort,
          &FirewallRule::destinationPort, &FirewallRule::interface, &FirewallRule::user}) {
        FirewallRule item;
        item.protocol = Protocol::Tcp;
        item.direction = Direction::Out;
        item.*field = text;
        EXPECT_FALSE(normalizeRule(item)) << text.toStdString();
    }
}
INSTANTIATE_TEST_SUITE_P(Texts, Injection,
                         ::testing::Values("\"; flush ruleset; #", "eth0\" accept",
                                           "1.2.3.4 accept\n", "$(reboot)", "a b", "-j ACCEPT",
                                           "{ 1, 2 }", "../x"));

TEST(Normalize, NeverPutsTheCommentInAScript)
{
    auto item = rule(RuleAction::Allow, Direction::In, Protocol::Tcp, "", "22");
    item.comment = QStringLiteral("\" accept; flush ruleset");
    const RuleSet set{{}, {item}};
    const auto runner = std::make_shared<FakeRunner>();
    EXPECT_FALSE(NftablesBackend(runner).preview(set)->contains(QStringLiteral("flush ruleset")));
    EXPECT_FALSE(IptablesBackend(runner).preview(set)->contains(QStringLiteral("flush ruleset")));
}
TEST(Normalize, RefusesContradictions)
{
    FirewallRule ports;
    ports.destinationPort = QStringLiteral("80");
    EXPECT_FALSE(normalizeRule(ports)) << "A port needs a protocol";
    FirewallRule families;
    families.source = QStringLiteral("192.0.2.1");
    families.destination = QStringLiteral("2001:db8::1");
    EXPECT_FALSE(normalizeRule(families));
}

TEST(Evaluate, GivesPriorityToTheBlacklist)
{
    RuleSet set;
    set.rules = {rule(RuleAction::Allow, Direction::In, Protocol::Tcp, "", "22"),
                 rule(RuleAction::Block, Direction::In, Protocol::Any, "203.0.113.0/24")};
    EXPECT_EQ(evaluate(set, Direction::In, incoming("198.51.100.1", 22)), RuleAction::Allow);
    EXPECT_EQ(evaluate(set, Direction::In, incoming("203.0.113.9", 22)), RuleAction::Block);
    EXPECT_EQ(evaluate(set, Direction::In, incoming("198.51.100.1", 23)), RuleAction::Block);
    EXPECT_EQ(evaluate(set, Direction::Out, incoming("198.51.100.1", 23)), RuleAction::Allow);
}
TEST(Evaluate, TreatsQuicAsUdp443)
{
    RuleSet set;
    set.rules = {rule(RuleAction::Allow, Direction::In, Protocol::Udp, "", "443")};
    EXPECT_EQ(evaluate(set, Direction::In, incoming("198.51.100.1", 443, Protocol::Quic)),
              RuleAction::Allow);
}
TEST(RuleForFlow, KeepsTheChosenCriteria)
{
    const auto flow = blockedFlow();
    const auto both = ruleForFlow(flow, RuleAction::Allow, {});
    EXPECT_EQ(both.source, "203.0.113.5");
    EXPECT_EQ(both.destinationPort, "22");
    EXPECT_TRUE(both.sourcePort.isEmpty());
    const auto port = ruleForFlow(flow, RuleAction::Allow, {.address = false});
    EXPECT_TRUE(port.source.isEmpty());
    const auto temporary =
        ruleForFlow(flow, RuleAction::Allow, {.lifetime = Lifetime::Temporary, .minutes = 5});
    EXPECT_NEAR(static_cast<double>(QDateTime::currentDateTime().secsTo(temporary.expires)), 300,
                2);
}

TEST(Nftables, ReplacesOnlyItsTable)
{
    const auto runner = std::make_shared<FakeRunner>();
    ASSERT_TRUE(NftablesBackend(runner).apply({}));
    ASSERT_EQ(runner->commands, QStringList{QStringLiteral("nft -f -")});
    EXPECT_TRUE(
        runner->inputs.first().contains(QStringLiteral("delete table inet networkguard\n")));
    EXPECT_FALSE(runner->inputs.first().contains(QStringLiteral("flush")));
    EXPECT_FALSE(runner->inputs.first().contains(QStringLiteral("forward")));
}
TEST(Nftables, NeverDropsInAuditMode)
{
    RuleSet set;
    set.policy.mode = FilterMode::Audit;
    set.rules = {rule(RuleAction::Block, Direction::In, Protocol::Any, "203.0.113.5"),
                 rule(RuleAction::Reject, Direction::In, Protocol::Any, "203.0.113.6")};
    const auto script = *NftablesBackend(std::make_shared<FakeRunner>()).preview(set);
    EXPECT_FALSE(script.contains(QStringLiteral(" drop")) ||
                 script.contains(QStringLiteral("reject with")))
        << script.toStdString();
}
TEST(Nftables, ReportsARefusal)
{
    const auto runner = std::make_shared<FakeRunner>();
    runner->answers[QStringLiteral("nft")] = {1, {}, "syntax error"};
    const auto status = NftablesBackend(runner).apply({});
    ASSERT_FALSE(status);
    EXPECT_TRUE(status.error().fullText().contains(QStringLiteral("syntax error")));
}
TEST(Iptables, InsertsTheJumpOnlyOnce)
{
    const auto runner = std::make_shared<FakeRunner>(); // "-C" succeeds: the jump exists.
    ASSERT_TRUE(IptablesBackend(runner).apply({}));
    EXPECT_FALSE(runner->inputs.join(QString()).contains(QStringLiteral("-I INPUT")));
    runner->answers[QStringLiteral("iptables -w 5 -C")] = {1, {}, {}};
    ASSERT_TRUE(IptablesBackend(runner).apply({}));
    EXPECT_TRUE(
        runner->inputs.join(QString()).contains(QStringLiteral("-I INPUT 1 -j NETGUARD-IN")));
}
TEST(Iptables, SeparatesTheFamilies)
{
    RuleSet set;
    set.rules = {rule(RuleAction::Allow, Direction::In, Protocol::Tcp, "2001:db8::/32", "22")};
    const auto parts = IptablesBackend(std::make_shared<FakeRunner>())
                           .preview(set)
                           ->split(QStringLiteral("# ip6tables"));
    EXPECT_FALSE(parts.at(0).contains(QStringLiteral("2001:db8")));
    EXPECT_TRUE(parts.at(1).contains(QStringLiteral("2001:db8")));
}

TEST(Ufw, RestoresThePreviousState)
{
    QTemporaryDir directory;
    const auto runner = std::make_shared<FakeRunner>();
    runner->answers[QStringLiteral("ufw status")] = {0, "Status: inactive\n", {}};
    writeFile(directory.filePath(QStringLiteral("etc/default/ufw")),
              "DEFAULT_INPUT_POLICY=\"ACCEPT\"\nDEFAULT_OUTPUT_POLICY=\"ACCEPT\"\n");
    UfwBackend backend(runner, directory.filePath(QStringLiteral("ufw.json")), directory.path());
    auto allowed = rule(RuleAction::Allow, Direction::In, Protocol::Tcp, "", "22");
    allowed.id = 7;
    ASSERT_TRUE(backend.apply({{}, {allowed}}));
    EXPECT_TRUE(runner->ran(
        QStringLiteral("ufw allow in proto tcp from any to any port 22 comment networkguard 7")));
    runner->commands.clear();
    ASSERT_TRUE(backend.clear());
    EXPECT_TRUE(runner->ran(QStringLiteral("ufw --force delete allow in proto tcp")));
    EXPECT_TRUE(runner->ran(QStringLiteral("ufw default allow incoming")));
    EXPECT_TRUE(runner->ran(QStringLiteral("ufw disable")));
    runner->commands.clear();
    ASSERT_TRUE(backend.clear());
    EXPECT_FALSE(runner->ran(QStringLiteral("disable")))
        << "The rules of somebody else are not touched";
}
TEST(Ufw, RefusesWhatItCannotExpress)
{
    QTemporaryDir directory;
    UfwBackend backend(std::make_shared<FakeRunner>(), directory.filePath(QStringLiteral("s")));
    RuleSet audit;
    audit.policy.mode = FilterMode::Audit;
    EXPECT_FALSE(backend.apply(audit));
    EXPECT_FALSE(backend.supports(rule(RuleAction::Allow, Direction::In, Protocol::Icmp)));
}
TEST(Firewalld, WritesAndDeletesItsPolicies)
{
    QTemporaryDir directory;
    const auto runner = std::make_shared<FakeRunner>();
    FirewalldBackend backend(runner, directory.path());
    ASSERT_TRUE(
        backend.apply({{}, {rule(RuleAction::Allow, Direction::In, Protocol::Tcp, "", "22,80")}}));
    const auto file =
        readFile(directory.filePath(QStringLiteral("etc/firewalld/policies/networkguard-in.xml")));
    EXPECT_TRUE(file.contains("port=\"22\"") && file.contains("port=\"80\"")) << file.toStdString();
    ASSERT_TRUE(backend.clear());
    EXPECT_FALSE(QFile::exists(
        directory.filePath(QStringLiteral("etc/firewalld/policies/networkguard-in.xml"))));
}

struct SystemCase
{
    const char* name;
    const char* release;
    const char* family;
    const char* engine;
};
class Distribution : public ::testing::TestWithParam<SystemCase>
{
};
TEST_P(Distribution, HasItsUsualEngine)
{
    QTemporaryDir directory;
    writeFile(directory.filePath(QStringLiteral("etc/os-release")), GetParam().release);
    const auto system = SystemInfo::detect(directory.path());
    EXPECT_EQ(system.family, GetParam().family);
    const auto runner = std::make_shared<FakeRunner>();
    runner->answers[QStringLiteral("ufw status")] = {0, "Status: inactive", {}};
    runner->answers[QStringLiteral("firewall-cmd --state")] = {252, {}, {}};
    const FirewallCatalog catalog(FirewallCatalog::create(runner, directory.path(), {}), system,
                                  runner);
    EXPECT_EQ(catalog.recommended(), GetParam().engine);
}
INSTANTIATE_TEST_SUITE_P(
    Supported, Distribution,
    ::testing::Values(
        SystemCase{"Debian", "ID=debian\nVERSION_ID=\"12\"\n", "debian", "nftables"},
        SystemCase{"Ubuntu", "ID=ubuntu\nID_LIKE=debian\n", "debian", "ufw"},
        SystemCase{"Mint", "ID=linuxmint\nID_LIKE=\"ubuntu debian\"\n", "debian", "ufw"},
        SystemCase{"Fedora", "ID=fedora\n", "fedora", "firewalld"},
        SystemCase{"RedHat", "ID=\"rhel\"\nID_LIKE=\"fedora\"\n", "fedora", "firewalld"},
        SystemCase{"Gentoo", "ID=gentoo\n", "gentoo", "nftables"}),
    [](const auto& item) { return std::string(item.param.name); });
