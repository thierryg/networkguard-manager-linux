/// @file screenshots.cpp
/// Renders the images of the documentation: the real interface and the real service,
/// with a simulated network.
#include "DemoService.h"
#include "gui/Languages.h"
#include "gui/MainWindow.h"
#include "gui/Theme.h"
#include "gui/dialogs/AboutDialog.h"
#include "gui/dialogs/FirewallDialog.h"
#include "gui/dialogs/FlowDialog.h"
#include "gui/dialogs/KnockDialog.h"
#include "gui/pages/TrafficPage.h"

#include <QApplication>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QStandardPaths>
#include <QTabWidget>

using namespace netguard;
using namespace netguard::testing_support;

namespace {

QString g_output;

void save(QWidget& widget, const QString& name)
{
    QTest::qWait(130); // The notifications of the service are grouped.
    if (!widget.grab().save(QStringLiteral("%1/%2.png").arg(g_output, name))) {
        qFatal("Cannot write the image %s", qPrintable(name));
    }
}

QJsonValue demoAudit()
{
    using enum CheckState;
    const auto check = [](const char* id, CheckState state, const char* value = "",
                          const char* fix = "", bool applied = false, const char* command = "") {
        return HostCheck{QLatin1String(id),
                         QLatin1String(id).startsWith(QLatin1String("usb"))
                             ? QStringLiteral("usb")
                             : QStringLiteral("network"),
                         state,
                         QLatin1String(value),
                         QLatin1String(command),
                         QLatin1String(fix),
                         applied};
    };
    return toJsonArray(QList<HostCheck>{
        check("network.firewall", Pass, "nftables"), check("network.exposed-services", Pass, "0"),
        check("network.vulnerabilities", Warning, "4"), check("network.syn-cookies", Pass, "1"),
        check("network.redirects", Pass, "", "network-settings", true),
        check("network.spoofing", Pass),
        check("network.rare-protocols", Warning, "dccp, rds, tipc", "network-protocols"),
        check("network.forwarding", NotApplicable), check("ssh.root-login", Pass),
        check("ssh.passwords", Warning, "yes", "", false, "PasswordAuthentication no"),
        check("usb.usbguard", Fail, "", "", false, "apt install usbguard"),
        check("usb.new-devices", Warning), check("usb.rare-drivers", Warning, "21", "usb-modules"),
        check("usb.programs", Pass, "", "usb-mount-options", true), check("usb.iommu", Pass),
        check("usb.secure-boot", Pass)});
}

QJsonValue demoVulnerabilities()
{
    using enum Severity;
    return toJsonArray(QList<Vulnerability>{
        {QStringLiteral("CVE-2024-6387"), QStringLiteral("openssh"),
         QStringLiteral("1:9.2p1-2+deb12u2"), QStringLiteral("1:9.2p1-2+deb12u3"),
         QStringLiteral("Race condition in the signal handler of sshd (regreSSHion)"), High, 8.1,
         0.35, false, true},
        {QStringLiteral("CVE-2023-44487"), QStringLiteral("nginx"), QStringLiteral("1.22.1-9"),
         QStringLiteral("1.22.1-9+deb12u1"), QStringLiteral("HTTP/2 rapid reset denial of service"),
         High, 7.5, 0.94, true, true},
        {QStringLiteral("CVE-2023-38545"), QStringLiteral("curl"), QStringLiteral("7.88.1-10"),
         QStringLiteral("7.88.1-10+deb12u4"),
         QStringLiteral("Heap overflow in the SOCKS5 proxy handshake"), Critical, 9.8, 0.26, false,
         false},
        {QStringLiteral("CVE-2023-4911"), QStringLiteral("glibc"), QStringLiteral("2.36-9"),
         QStringLiteral("2.36-9+deb12u3"), QStringLiteral("Buffer overflow in the dynamic loader"),
         High, 7.8, 0.6, true, false}});
}

} // namespace

int main(int argc, char* argv[])
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("XDG_CURRENT_DESKTOP", "demo");
    QStandardPaths::setTestModeEnabled(true);
    QApplication application(argc, argv);
    QApplication::setOrganizationName(QStringLiteral("networkguard-manager-linux-demo"));
    QApplication::setApplicationName(QStringLiteral("demo"));
    g_output = QString::fromLocal8Bit(argc > 1 ? argv[1] : "docs/images");
    const QString onlyLanguage = QString::fromLocal8Bit(argc > 2 ? argv[2] : "en");
    QDir().mkpath(g_output);
    Theme::apply(application, ThemeMode::Light);
    Languages::apply(onlyLanguage);
    QApplication::setWindowIcon(
        QIcon(QStringLiteral(":/networkguard-manager/icons/networkguard-manager.svg")));

    DemoService demo;
    demo.client->answers[QStringLiteral("audit")] = demoAudit();
    demo.client->answers[QStringLiteral("vulnerabilities")] = demoVulnerabilities();
    auto& service = *demo.fixture.service;
    service
        .enableFirewall(
            {QStringLiteral("tcp:22"), QStringLiteral("tcp:80"), QStringLiteral("tcp:443")},
            QStringLiteral("alice"))
        .value();
    service.confirmFirewall(QStringLiteral("alice")).value();
    demo.populate();
    bool measured = false;
    service.probe([&measured](const Status&) { measured = true; });
    (void)QTest::qWaitFor([&measured] { return measured; });
    FirewallRule telemetry;
    telemetry.action = RuleAction::Block;
    telemetry.source = QStringLiteral("203.0.113.0/24");
    telemetry.comment = QStringLiteral("Scanner");
    (void)service.addRule(telemetry, QStringLiteral("alice")).value();
    (void)service.applyFix(QStringLiteral("network-settings"), true, QStringLiteral("alice"));
    KnockSequence knock;
    knock.name = QStringLiteral("Remote SSH");
    knock.steps = QStringList{QStringLiteral("tcp:41207"), QStringLiteral("udp:18833"),
                              QStringLiteral("tcp:52910"), QStringLiteral("tcp:23055")};
    knock.openPort = 22;
    knock = service.saveKnock(knock, QStringLiteral("alice")).value();

    auto status = service.status();
    status.vulnerabilityDate = QDateTime::currentDateTimeUtc().addSecs(-7200).toString(Qt::ISODate);
    status.update.lastSuccess = QDateTime::currentDateTime().addSecs(-7200);
    status.vulnerabilities = status.correctableVulnerabilities = 4;
    status.exploitedVulnerabilities = 2;
    demo.client->answers[QStringLiteral("status")] = toJson(status);

    AppContext context(*demo.client);
    MainWindow window(context);
    window.resize(1280, 860);
    window.show();
    context.refresh();
    QTest::qWait(200);

    const QString suffix =
        onlyLanguage == QLatin1String("en") ? QString() : QLatin1Char('-') + onlyLanguage;
    for (const auto& page : window.pageIds()) {
        window.showPage(page);
        if (page == QLatin1String("knocking")) {
            window.page(page)->findChildren<QPushButton*>().first()->click();
        }
        save(window, page + suffix);
    }
    if (!suffix.isEmpty()) {
        return 0;
    }
    window.showPage(QStringLiteral("traffic"));
    auto* traffic = static_cast<TrafficPage*>(window.page(QStringLiteral("traffic")));
    traffic->showTab(TrafficPage::Connections);
    save(window, QStringLiteral("connections"));
    traffic->showTab(TrafficPage::Accesses);
    save(window, QStringLiteral("access-log"));
    window.showPage(QStringLiteral("threats"));
    window.page(QStringLiteral("threats"))->findChild<QTabWidget*>()->setCurrentIndex(1);
    save(window, QStringLiteral("vulnerabilities"));
    window.showPage(QStringLiteral("rules"));
    auto* rules = static_cast<QScrollArea*>(window.page(QStringLiteral("rules")));
    QTest::qWait(150);
    rules->verticalScrollBar()->setValue(rules->verticalScrollBar()->maximum());
    save(window, QStringLiteral("engines"));

    for (const auto& flow : service.store().blocked(50)) {
        if (flow.ends.destinationPort == 5060 || flow.direction == Direction::Out) {
            FlowDialog dialog(context, *service.store().blockedFlow(flow.id));
            dialog.show();
            save(dialog, flow.direction == Direction::Out ? QStringLiteral("decision-outgoing")
                                                          : QStringLiteral("decision"));
            if (flow.direction == Direction::In) {
                dialog.setIntrospection(true);
                save(dialog, QStringLiteral("introspection"));
            }
        }
    }
    FirewallDialog firewall(context);
    firewall.show();
    save(firewall, QStringLiteral("activation"));
    KnockDialog sequence(knock);
    sequence.show();
    save(sequence, QStringLiteral("knock-edit"));
    AboutDialog about;
    about.show();
    save(about, QStringLiteral("about"));

    Theme::apply(application, ThemeMode::Dark);
    emit context.statusChanged();
    window.showPage(QStringLiteral("dashboard"));
    save(window, QStringLiteral("dashboard-dark"));
    window.resize(520, 860);
    save(window, QStringLiteral("dashboard-narrow"));
    return 0;
}
