#include "gui/pages/SettingsPage.h"

#include "gui/Languages.h"
#include "gui/Preferences.h"
#include "gui/Theme.h"

#include <QCheckBox>
#include <QCoreApplication>
#include <QFormLayout>
#include <QPlainTextEdit>
#include <QSpinBox>

namespace netguard {
namespace {

class CalmSpinBox final : public QSpinBox
{
public:
    using QSpinBox::QSpinBox;

protected:
    void wheelEvent(QWheelEvent* event) override { event->ignore(); }
};

QFormLayout* createForm()
{
    auto* form = new QFormLayout;
    form->setRowWrapPolicy(QFormLayout::WrapLongRows);
    form->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
    form->setHorizontalSpacing(20);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    return form;
}

} // namespace

SettingsPage::SettingsPage(AppContext& context, QWidget* parent)
    : ScrollPage(tr("Settings"), tr("Observation, updates, SSH notice and appearance."), parent),
      m_context(context)
{
    m_actions = new Card;
    auto* row = new QHBoxLayout;
    row->addWidget(textLabel(tr("Some settings were changed.")), 1);
    auto* cancel = new QPushButton(tr("Cancel the changes"));
    auto* save = primaryButton(tr("Save"));
    save->setObjectName(QStringLiteral("saveSettings"));
    row->addWidget(cancel);
    row->addWidget(save);
    static_cast<Card*>(m_actions)->body()->addLayout(row);
    m_actions->hide();
    connect(save, &QPushButton::clicked, this, &SettingsPage::save);
    connect(cancel, &QPushButton::clicked, this, [this] { showPolicy(m_context.status().policy); });
    body()->addWidget(m_actions);
    body()->addWidget(createObservation());
    body()->addWidget(createVulnerabilities());
    body()->addWidget(createNotice());
    body()->addWidget(createInterface());
    body()->addStretch();
    connect(&context, &AppContext::statusChanged, this, [this] {
        if (!m_edited) {
            showPolicy(m_context.status().policy);
        }
    });
    if (context.isLoaded()) {
        showPolicy(context.status().policy);
    }
}

QCheckBox* SettingsPage::addFlag(Card* card, const QString& label, const QString& toolTip,
                                 bool Policy::*field)
{
    auto* box = new QCheckBox(label);
    box->setToolTip(toolTip);
    m_flags.append({field, box});
    card->body()->addWidget(box);
    connect(box, &QCheckBox::clicked, this, &SettingsPage::onEdited);
    return box;
}

QSpinBox* SettingsPage::addNumber(Card* card, const QString& label, const QString& suffix,
                                  int minimum, int maximum, const QString& zero, int Policy::*field)
{
    auto* box = new CalmSpinBox;
    box->setRange(minimum, maximum);
    box->setSuffix(suffix);
    if (!zero.isEmpty()) {
        box->setSpecialValueText(zero);
    }
    m_numbers.append({field, box});
    auto* form = createForm();
    form->addRow(label, box);
    card->body()->addLayout(form);
    connect(box, &QSpinBox::valueChanged, this, &SettingsPage::onEdited);
    return box;
}

QWidget* SettingsPage::createObservation()
{
    auto* card = new Card(tr("Observation and defense"));
    (void)addFlag(card, tr("Examine the content of the unencrypted connections"),
                  tr("Recognizes the attacks against web servers and other services. Nothing is "
                     "recorded except the attacks."),
                  &Policy::deepInspection);
    (void)addFlag(card, tr("Look up the names of the remote computers"),
                  tr("The name server of the network receives these questions"),
                  &Policy::resolveNames);
    (void)addFlag(card, tr("Record the accesses in both directions"),
                  tr("Also written in /var/log/networkguard-manager/access.log"),
                  &Policy::accessLog);
    (void)addNumber(card, tr("Keep the history during"), tr(" days"), 1, 3650, {},
                    &Policy::retentionDays);
    (void)addNumber(card, tr("Block the source of a serious attack during"), tr(" minutes"), 0,
                    10080, tr("Never"), &Policy::autoBlockMinutes);
    card->body()->addWidget(
        mutedLabel(tr("Only an address that completed a connection is blocked, because the others "
                      "can be forged. The router and the name servers are never blocked.")));
    return card;
}

QWidget* SettingsPage::createVulnerabilities()
{
    auto* card = new Card(tr("Vulnerabilities"),
                          tr("Sources: CISA for the attacks in progress, FIRST for the "
                             "probabilities, and OSV or the package manager for your packages."));
    (void)addNumber(card, tr("Update every"), tr(" hours"), 0, 720, tr("Never"),
                    &Policy::cveUpdateHours);
    (void)addFlag(card, tr("Compare the installed packages with the vulnerabilities"),
                  tr("On Debian, Ubuntu, Mint, Rocky and Alma, the names and versions of the "
                     "network packages are sent to osv.dev"),
                  &Policy::onlineVulnerabilities);
    return card;
}

QWidget* SettingsPage::createNotice()
{
    auto* card =
        new Card(tr("SSH notice"),
                 tr("Tells the people who connect that this computer is monitored and protected in "
                    "real time. The notice disappears when the service stops, so it stays true."));
    (void)addFlag(card, tr("Show the notice"), {}, &Policy::sshNotice);
    const auto addText = [&](const QString& label) {
        card->body()->addWidget(textLabel(label));
        auto* edit = new QPlainTextEdit;
        edit->setFixedHeight(74);
        connect(edit, &QPlainTextEdit::textChanged, this, &SettingsPage::onEdited);
        card->body()->addWidget(edit);
        return edit;
    };
    m_before = addText(tr("Before the login"));
    m_after = addText(tr("After the login"));
    return card;
}

QWidget* SettingsPage::createInterface()
{
    auto* card = new Card(tr("Appearance"));
    auto* form = createForm();
    auto* language = new CalmComboBox;
    language->setObjectName(QStringLiteral("language"));
    for (const auto& item : Languages::all()) {
        language->addItem(item.name, item.code);
    }
    language->setCurrentIndex(language->findData(Languages::current()));
    connect(language, &QComboBox::activated, this, [this, language] {
        auto preferences = Preferences::load();
        preferences.language = language->currentData().toString();
        preferences.save();
        emit languageChanged();
    });
    form->addRow(tr("Language"), language);
    auto* theme = new CalmComboBox;
    theme->addItems({tr("Like the system"), tr("Light"), tr("Dark")});
    theme->setCurrentIndex(static_cast<int>(Theme::savedMode()));
    connect(theme, &QComboBox::activated, this, [this](int index) {
        Theme::saveMode(static_cast<ThemeMode>(index));
        emit themeChanged();
    });
    form->addRow(tr("Theme"), theme);
    card->body()->addLayout(form);

    const auto preferences = Preferences::load();
    const auto addOption = [&](const QString& label, bool checked, auto change) {
        auto* box = new QCheckBox(label);
        box->setChecked(checked);
        connect(box, &QCheckBox::toggled, this, change);
        card->body()->addWidget(box);
        return box;
    };
    addOption(tr("Notify me of the events"), preferences.notifications, [this](bool checked) {
        auto changed = Preferences::load();
        changed.notifications = checked;
        changed.save();
        emit preferencesChanged();
    });
    addOption(tr("Open a window for each new blocked flow"), preferences.askAboutFlows,
              [this](bool checked) {
                  auto changed = Preferences::load();
                  changed.askAboutFlows = checked;
                  changed.save();
                  emit preferencesChanged();
              });
    addOption(tr("Keep running in the tray when the window is closed"), preferences.closeToTray,
              [this](bool checked) {
                  auto changed = Preferences::load();
                  changed.closeToTray = checked;
                  changed.save();
                  emit preferencesChanged();
              });
    auto* autostart = addOption(
        tr("Start the tray icon when I log in"), Autostart::isEnabled(), [this](bool checked) {
            if (const auto done =
                    Autostart::setEnabled(checked, QCoreApplication::applicationFilePath());
                !done) {
                showError(this, done.error());
            }
        });
    autostart->setToolTip(tr("Without it, nobody asks you about a blocked flow until you open this "
                             "window. It stays blocked."));
    return card;
}

void SettingsPage::showPolicy(const Policy& policy)
{
    m_loading = true;
    for (const auto& [field, box] : m_flags) {
        box->setChecked(policy.*field);
    }
    for (const auto& [field, box] : m_numbers) {
        box->setValue(policy.*field);
    }
    for (const auto& [edit, text] :
         {std::pair{m_before, policy.noticeBefore}, std::pair{m_after, policy.noticeAfter}}) {
        if (edit->toPlainText() != text) {
            edit->setPlainText(text);
        }
    }
    m_loading = false;
    m_edited = false;
    m_actions->hide();
}

Policy SettingsPage::editedPolicy() const
{
    Policy policy = m_context.status().policy;
    for (const auto& [field, box] : m_flags) {
        policy.*field = box->isChecked();
    }
    for (const auto& [field, box] : m_numbers) {
        policy.*field = box->value();
    }
    policy.noticeBefore = m_before->toPlainText();
    policy.noticeAfter = m_after->toPlainText();
    return policy;
}

void SettingsPage::onEdited()
{
    if (!m_loading) {
        m_edited = toJson(editedPolicy()) != toJson(m_context.status().policy);
        m_actions->setVisible(m_edited);
    }
}

void SettingsPage::save()
{
    m_context.execute(QStringLiteral("setPolicy"), {{"policy", toJson(editedPolicy())}}, this,
                      [this](const auto&) {
                          m_edited = false;
                          m_actions->hide();
                          m_context.refresh();
                          emit messageRequested(tr("The settings are saved."));
                      });
}

} // namespace netguard
