/// @file test_gui.cpp
/// The interface with a real service on a simulated computer.
#include "DemoService.h"
#include "gui/Languages.h"
#include "gui/MainWindow.h"
#include "gui/Preferences.h"
#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/TrayController.h"
#include "gui/dialogs/AboutDialog.h"
#include "gui/dialogs/FirewallDialog.h"
#include "gui/dialogs/FlowDialog.h"
#include "gui/dialogs/KnockDialog.h"
#include "gui/dialogs/RuleDialog.h"
#include "gui/pages/DashboardPage.h"
#include "gui/pages/SettingsPage.h"
#include "gui/widgets/TrafficChart.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QRadioButton>
#include <QSpinBox>
#include <QTabWidget>

using namespace netguard;
using namespace netguard::testing_support;

namespace {

void settle()
{
    QTest::qWait(90); // The notifications of the service are grouped during 60 ms.
}

struct GuiFixture
{
    explicit GuiFixture(bool populated = true)
    {
        if (populated) {
            demo.populate();
        }
        context = std::make_unique<AppContext>(*demo.client);
        window = std::make_unique<MainWindow>(*context);
        window->resize(1280, 860);
        window->show();
        context->refresh();
        settle();
    }
    template <typename T> T* find(const char* page, const char* name) const
    {
        return window->page(QLatin1String(page))->findChild<T*>(QLatin1String(name));
    }
    [[nodiscard]] BlockedFlow flow(int port) const
    {
        for (const auto& item : demo.fixture.service->store().blocked(50)) {
            if (item.ends.destinationPort == port) {
                return *demo.fixture.service->store().blockedFlow(item.id); // With its content.
            }
        }
        return {};
    }

    DemoService demo;
    std::unique_ptr<AppContext> context;
    std::unique_ptr<MainWindow> window;
};

/// Answers the next message box with a button that has this role.
void answerNextBox(QMessageBox::ButtonRole role, QString* text = nullptr)
{
    QTimer::singleShot(20, qApp, [role, text] {
        auto* box = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        ASSERT_TRUE(box);
        if (text) {
            *text = box->text();
        }
        for (auto* button : box->buttons()) {
            if (box->buttonRole(button) == role) {
                button->click();
                return;
            }
        }
        box->close();
    });
}

QString allText(const QWidget& widget)
{
    QStringList texts;
    for (const auto* label : widget.findChildren<QLabel*>()) {
        texts.append(label->text());
    }
    return texts.join(QLatin1Char('\n'));
}

} // namespace

TEST(Window, EveryPageOpensAtEverySize)
{
    GuiFixture gui;
    EXPECT_EQ(gui.window->pageIds().size(), 9);
    for (const int width : {1280, 760, 460}) {
        gui.window->resize(width, 700);
        for (const auto& id : gui.window->pageIds()) {
            gui.window->showPage(id);
            QCoreApplication::processEvents();
            EXPECT_EQ(gui.window->currentPage(), id);
            EXPECT_LE(gui.window->width(), width) << id.toStdString() << " is too wide";
        }
    }
}

TEST(Window, UnknownPageIsIgnored)
{
    GuiFixture gui(false);
    gui.window->showPage(QStringLiteral("nothing"));
    EXPECT_EQ(gui.window->currentPage(), QLatin1String("dashboard"));
}

TEST(Dashboard, WarnsWithoutFirewallAndWithoutService)
{
    GuiFixture gui(false);
    EXPECT_EQ(posture(*gui.context).level, Severity::High);
    gui.demo.fixture.service->enableFirewall({}, QStringLiteral("root")).value();
    gui.demo.fixture.service->confirmFirewall(QStringLiteral("root")).value();
    settle();
    EXPECT_EQ(posture(*gui.context).level, Severity::Info);
    gui.demo.client->setAvailable(false);
    EXPECT_EQ(posture(*gui.context).level, Severity::High);
}

TEST(Dashboard, NamesTheOtherFirewall)
{
    GuiFixture gui(false);
    gui.demo.fixture.ufw->elsewhere = true;
    EXPECT_TRUE(QTest::qWaitFor(
        [&] {
            gui.context->refresh();
            QTest::qWait(80);
            return !gui.context->status().otherFirewall.isEmpty();
        },
        8000));
    EXPECT_TRUE(posture(*gui.context).details.contains(QLatin1String("UFW")));
}

TEST(FlowDialog, ShowsWhatTheUserNeedsToDecide)
{
    GuiFixture gui;
    FlowDialog dialog(*gui.context, gui.flow(3389));
    const QString text = allText(dialog);
    for (const char* expected :
         {"203.0.113.80", "host-203.0.113.80", "TCP, IPv4", "Windows", "Layer 4", "eth0"}) {
        EXPECT_TRUE(text.contains(QLatin1String(expected))) << expected << " in\n"
                                                            << text.toStdString();
    }
}

TEST(FlowDialog, AcceptCreatesAPreciseRule)
{
    GuiFixture gui;
    FlowDialog dialog(*gui.context, gui.flow(23));
    dialog.findChild<QPushButton*>(QStringLiteral("allow"))->click();
    EXPECT_EQ(dialog.result(), QDialog::Accepted);
    const auto rules = gui.demo.fixture.service->store().rules();
    ASSERT_EQ(rules.size(), 1);
    EXPECT_EQ(rules[0].action, RuleAction::Allow);
    EXPECT_EQ(rules[0].source, QLatin1String("203.0.113.61"));
    EXPECT_EQ(rules[0].destinationPort, QLatin1String("23"));
    EXPECT_EQ(gui.flow(23).decision, Decision::Allowed);
}

TEST(FlowDialog, RefuseCreatesABlockingRuleWithALimit)
{
    GuiFixture gui;
    FlowDialog dialog(*gui.context, gui.flow(4444));
    dialog.findChild<QComboBox*>()->setCurrentIndex(3);
    dialog.findChild<QPushButton*>(QStringLiteral("block"))->click();
    const auto rules = gui.demo.fixture.service->store().rules();
    ASSERT_EQ(rules.size(), 1);
    EXPECT_NE(rules[0].action, RuleAction::Allow);
    EXPECT_EQ(rules[0].direction, Direction::Out);
    EXPECT_EQ(rules[0].lifetime, Lifetime::Temporary);
    EXPECT_LE(std::abs(QDateTime::currentDateTime().secsTo(rules[0].expires) - 3600), 5);
}

TEST(FlowDialog, NeverProposesARuleThatAcceptsEverything)
{
    GuiFixture gui;
    FlowDialog dialog(*gui.context, gui.flow(23));
    for (auto* box : dialog.findChildren<QCheckBox*>()) {
        box->setChecked(false);
    }
    EXPECT_FALSE(dialog.findChild<QPushButton*>(QStringLiteral("allow"))->isEnabled());
}

TEST(FlowDialog, IntrospectionShowsTheLayersAndTheContent)
{
    GuiFixture gui;
    FlowDialog dialog(*gui.context, gui.flow(5060));
    auto* view = dialog.findChild<QPlainTextEdit*>();
    EXPECT_FALSE(view->isVisibleTo(&dialog));
    dialog.findChild<QPushButton*>(QStringLiteral("moreInformation"))->click();
    EXPECT_TRUE(view->isVisibleTo(&dialog));
    EXPECT_TRUE(view->toPlainText().contains(QLatin1String("IPv4")));
    EXPECT_TRUE(view->toPlainText().contains(QLatin1String("OPTIONS sip:")) ||
                view->toPlainText().contains(QLatin1String("4f 50 54 49 4f 4e 53")))
        << view->toPlainText().toStdString();
}

TEST(FlowDialog, HexDumpKeepsUnreadableBytesHarmless)
{
    const auto text = FlowDialog::hexDump(QByteArray("AB\0\x1b[31m<b>", 11));
    EXPECT_TRUE(text.startsWith(QLatin1String("0000  41 42 00 1b")));
    EXPECT_TRUE(text.contains(QLatin1String("AB..[31m<b>")));
}

TEST(Firewall, ActivationKeepsSshAndAsksForAConfirmation)
{
    GuiFixture gui;
    FirewallDialog dialog(*gui.context);
    EXPECT_TRUE(dialog.findChild<QCheckBox*>(QStringLiteral("keep-tcp:22"))->isChecked());
    EXPECT_FALSE(dialog.findChild<QCheckBox*>(QStringLiteral("keep-tcp:6379"))->isChecked());
    EXPECT_FALSE(dialog.findChild<QCheckBox*>(QStringLiteral("keep-tcp:631")))
        << "Not reachable from the network";
    dialog.findChild<QPushButton*>(QStringLiteral("activate"))->click();
    settle();
    EXPECT_TRUE(gui.demo.fixture.nftables->active);
    auto* confirm = gui.window->findChild<QPushButton*>(QStringLiteral("confirmFirewall"));
    EXPECT_TRUE(confirm->isVisible());
    confirm->click();
    settle();
    EXPECT_FALSE(confirm->isVisible());
    EXPECT_TRUE(gui.demo.fixture.service->status().policy.firewallEnabled);
}

TEST(Firewall, DisablingNeedsAConfirmation)
{
    GuiFixture gui;
    gui.demo.fixture.service->enableFirewall({}, QStringLiteral("root")).value();
    gui.demo.fixture.service->confirmFirewall(QStringLiteral("root")).value();
    settle();
    answerNextBox(QMessageBox::RejectRole);
    gui.window->toggleFirewall();
    EXPECT_TRUE(gui.demo.fixture.nftables->active);
    answerNextBox(QMessageBox::DestructiveRole);
    gui.window->toggleFirewall();
    EXPECT_FALSE(gui.demo.fixture.nftables->active);
}

TEST(Rules, MissingEngineIsInstalledAfterAConfirmation)
{
    GuiFixture gui;
    gui.window->showPage(QStringLiteral("rules"));
    settle();
    auto* choice = gui.find<QRadioButton>("rules", "engine-firewalld");
    ASSERT_TRUE(choice);
    answerNextBox(QMessageBox::NoRole);
    choice->click();
    EXPECT_EQ(gui.demo.client->count(QStringLiteral("selectBackend")), 0);
    gui.demo.client->answers[QStringLiteral("selectBackend")] = true;
    answerNextBox(QMessageBox::YesRole);
    gui.find<QRadioButton>("rules", "engine-firewalld")->click();
    EXPECT_EQ(
        gui.demo.client->last(QStringLiteral("selectBackend"))[QLatin1String("backend")].toString(),
        QLatin1String("firewalld"));
}

TEST(Rules, DialogBuildsTheRule)
{
    RuleDialog dialog(RuleAction::Block);
    const auto edits = dialog.findChildren<QLineEdit*>();
    ASSERT_GE(edits.size(), 5);
    edits[0]->setText(QStringLiteral("203.0.113.0/24"));
    edits[1]->setText(QStringLiteral("443"));
    const auto rule = normalizeRule(dialog.rule());
    ASSERT_TRUE(rule);
    EXPECT_EQ(rule->action, RuleAction::Block);
    EXPECT_EQ(rule->source, QLatin1String("203.0.113.0/24"));
    EXPECT_EQ(rule->destinationPort, QLatin1String("443"));
}

TEST(Threats, AttackerCanBeBlocked)
{
    GuiFixture gui;
    gui.window->showPage(QStringLiteral("threats"));
    settle();
    auto* page = gui.window->page(QStringLiteral("threats"));
    auto* table = page->findChild<DataTable*>(QStringLiteral("attacks"));
    EXPECT_EQ(table->rowCount(), 5);
    for (const auto& attack : gui.demo.fixture.service->store().attacks(10)) {
        if (attack.detector == QLatin1String("web.log4shell")) {
            table->selectKey(attack.id);
        }
    }
    EXPECT_TRUE(allText(*page).contains(QLatin1String("CVE-2021-44228")));
    for (auto* button : page->findChildren<QPushButton*>()) {
        if (button->text().contains(QLatin1String("24"))) {
            button->click();
        }
    }
    const auto rules = gui.demo.fixture.service->store().rules();
    ASSERT_EQ(rules.size(), 1);
    EXPECT_EQ(rules[0].source, QLatin1String("203.0.113.90"));
}

TEST(Table, KeepsTheSelectionAndFilters)
{
    DataTable table({{QStringLiteral("Name")}}, QStringLiteral("Empty"));
    const auto rows = [](const QStringList& names) {
        QList<Row> result;
        for (const auto& name : names) {
            result.append({name, {{name}}});
        }
        return result;
    };
    table.setRows(rows({QStringLiteral("a"), QStringLiteral("b"), QStringLiteral("c")}));
    table.selectKey(QStringLiteral("b"));
    table.setRows(rows({QStringLiteral("x"), QStringLiteral("a"), QStringLiteral("b")}));
    EXPECT_EQ(table.currentKey().toString(), QLatin1String("b"));
    table.setFilter(QStringLiteral("X"));
    EXPECT_EQ(table.visibleRowCount(), 1);
    table.setRows({});
    EXPECT_FALSE(table.currentKey().isValid());
}

TEST(Knock, DialogValidatesTheSteps)
{
    KnockSequence sequence;
    sequence.name = QStringLiteral("SSH");
    sequence.steps =
        QStringList{QStringLiteral("tcp:1"), QStringLiteral("tcp:2"), QStringLiteral("tcp:3")};
    sequence.openPort = 22;
    KnockDialog dialog(sequence);
    EXPECT_EQ(dialog.sequence().steps.size(), 3);
    QPushButton* save = nullptr;
    for (auto* button : dialog.findChildren<QPushButton*>()) {
        save = button->isDefault() ? button : save;
    }
    ASSERT_TRUE(save);
    dialog.show();
    QString message;
    answerNextBox(QMessageBox::AcceptRole, &message);
    save->click();
    EXPECT_TRUE(message.contains(QLatin1String("order"))) << message.toStdString();
    EXPECT_EQ(dialog.result(), 0);
}

TEST(Knock, SignedPacketReceivesAKey)
{
    KnockDialog dialog({});
    auto* method = dialog.findChildren<QComboBox*>().first();
    method->setCurrentIndex(1);
    emit method->activated(1);
    EXPECT_TRUE(dialog.sequence().signedPacket);
    EXPECT_GE(dialog.sequence().secret.size(), 64);
}

TEST(Settings, ChangesAreSavedOnlyOnDemand)
{
    GuiFixture gui;
    gui.window->showPage(QStringLiteral("settings"));
    auto* save = gui.find<QPushButton>("settings", "saveSettings");
    EXPECT_FALSE(save->isVisible());
    auto* minutes = gui.window->page(QStringLiteral("settings"))->findChildren<QSpinBox*>().at(1);
    minutes->setValue(30);
    EXPECT_TRUE(save->isVisible());
    EXPECT_EQ(gui.demo.fixture.service->status().policy.autoBlockMinutes, 0);
    gui.context->refresh();
    settle();
    EXPECT_EQ(minutes->value(), 30) << "A refresh must not erase the entries";
    save->click();
    EXPECT_EQ(gui.demo.fixture.service->status().policy.autoBlockMinutes, 30);
    EXPECT_FALSE(save->isVisible());
}

TEST(Computer, CorrectionShowsItsFileFirst)
{
    GuiFixture gui;
    gui.demo.client->answers[QStringLiteral("audit")] =
        toJsonArray(QList<HostCheck>{{QStringLiteral("usb.rare-drivers"),
                                      QStringLiteral("usb"),
                                      CheckState::Warning,
                                      {},
                                      {},
                                      QStringLiteral("usb-modules"),
                                      false}});
    gui.demo.client->answers[QStringLiteral("fix")] = true;
    gui.window->showPage(QStringLiteral("computer"));
    settle();
    auto* button = gui.find<QPushButton>("computer", "fix-usb-modules");
    ASSERT_TRUE(button);
    answerNextBox(QMessageBox::RejectRole);
    button->click();
    EXPECT_EQ(gui.demo.client->count(QStringLiteral("fix")), 0);
    answerNextBox(QMessageBox::ApplyRole);
    button->click();
    EXPECT_EQ(gui.demo.client->count(QStringLiteral("fix")), 1);
}

TEST(Texts, EveryCheckAndEventOfTheServiceHasWords)
{
    GuiFixture gui(false);
    for (const auto& check : gui.demo.fixture.service->audit()) {
        EXPECT_NE(Texts::checkTitle(check.id), check.id) << check.id.toStdString();
        EXPECT_FALSE(Texts::checkExplanation(check.id).isEmpty()) << check.id.toStdString();
        if (!check.fix.isEmpty()) {
            EXPECT_NE(Texts::fixDescription(check.fix), check.fix) << check.fix.toStdString();
        }
    }
    for (const auto& engine : gui.context->status().backends) {
        EXPECT_FALSE(Texts::backendDescription(engine.id).isEmpty()) << engine.id.toStdString();
    }
    for (const auto& kind : Texts::eventKinds()) {
        EXPECT_NE(Texts::event(kind), kind);
    }
}

TEST(Languages, EveryLanguageLoads)
{
    ASSERT_EQ(Languages::all().size(), 12);
    QSet<QString> words;
    for (const auto& language : Languages::all()) {
        Languages::apply(language.code);
        EXPECT_EQ(Languages::current(), language.code);
        words.insert(Texts::direction(Direction::Out));
        GuiFixture gui;
        gui.window->resize(460, 700);
        for (const auto& id : gui.window->pageIds()) {
            gui.window->showPage(id);
            QCoreApplication::processEvents();
            EXPECT_LE(gui.window->width(), 460)
                << language.code.toStdString() << ' ' << id.toStdString();
        }
    }
    EXPECT_GE(words.size(), 10);
    Languages::apply(QStringLiteral("en"));
}

TEST(Tray, IconAndNotifications)
{
    QApplication::setWindowIcon(
        QIcon(QStringLiteral(":/networkguard-manager/icons/networkguard-manager.svg")));
    EXPECT_NE(TrayController::stateIcon(Severity::High).pixmap(64).toImage(),
              TrayController::stateIcon(Severity::Info).pixmap(64).toImage());
    Event event;
    EXPECT_FALSE(TrayController::isNotable(event));
    event.severity = Severity::High;
    EXPECT_TRUE(TrayController::isNotable(event));
}

TEST(Tray, OpensOneWindowDuringAStorm)
{
    GuiFixture gui(false);
    TrayController tray(*gui.context, *gui.window);
    for (int port = 2000; port < 2040; ++port) {
        gui.demo.refuse(ip("203.0.113.5", "192.0.2.10", 6, tcpSegment(40000, port)));
    }
    QTest::qWait(900); // The service first waits for the name of the source.
    int dialogs = 0;
    for (auto* widget : QApplication::topLevelWidgets()) {
        dialogs += qobject_cast<FlowDialog*>(widget) && widget->isVisible();
    }
    EXPECT_EQ(dialogs, 1);
}

TEST(About, ShowsLicenseAndProject)
{
    AboutDialog dialog;
    EXPECT_TRUE(
        dialog.findChild<QPlainTextEdit*>()->toPlainText().contains(QLatin1String("MIT License")));
    EXPECT_TRUE(dialog.findChild<QLabel*>(QStringLiteral("projectLink"))
                    ->text()
                    .contains(QLatin1String("github.com/thierryg/networkguard-manager-linux")));
}

TEST(Chart, DrawsWithAndWithoutSamples)
{
    TrafficChart chart;
    chart.resize(400, 180);
    const auto empty = chart.grab().toImage();
    chart.setSamples({{1000, 500}, {50'000, 2000}, {10, 0}});
    EXPECT_NE(chart.grab().toImage(), empty);
}
