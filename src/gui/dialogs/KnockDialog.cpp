#include "gui/dialogs/KnockDialog.h"

#include "core/Knock.h"
#include "gui/Texts.h"
#include "gui/widgets/Widgets.h"

#include <QCheckBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSpinBox>

namespace netguard {

namespace {
/// Random ports, never in order.
QString randomSteps()
{
    auto* random = QRandomGenerator::system();
    QStringList steps;
    QList<int> ports;
    do {
        ports.clear();
        for (int i = 0; i < 4; ++i) {
            ports.append(random->bounded(10000, 60000));
        }
    } while (std::ranges::is_sorted(ports) || std::ranges::is_sorted(ports, std::greater{}));
    for (const int port : ports) {
        steps.append((random->bounded(2) ? QStringLiteral("tcp:") : QStringLiteral("udp:")) +
                     QString::number(port));
    }
    return steps.join(QStringLiteral(", "));
}
} // namespace

KnockDialog::KnockDialog(const KnockSequence& sequence, QWidget* parent)
    : QDialog(parent), m_original(sequence), m_name(new QLineEdit(sequence.name)),
      m_steps(new QLineEdit(sequence.steps.join(QStringLiteral(", ")))),
      m_secret(new QLineEdit(sequence.secret)), m_program(new QLineEdit(sequence.program)),
      m_arguments(new QLineEdit(sequence.arguments.join(QLatin1Char(' ')))),
      m_account(new QLineEdit(sequence.account)), m_method(new CalmComboBox),
      m_protocol(new CalmComboBox), m_window(new QSpinBox), m_port(new QSpinBox),
      m_duration(new QSpinBox), m_enabled(new QCheckBox(tr("Enabled"))), m_help(mutedLabel({}))
{
    setWindowTitle(sequence.id > 0 ? tr("Edit the sequence") : tr("Add a sequence"));
    setMinimumWidth(560);
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    auto* recognition = new Card(tr("Recognition"));
    auto* form = new QFormLayout;
    form->setHorizontalSpacing(20);
    form->setRowWrapPolicy(QFormLayout::WrapLongRows);
    m_method->addItem(tr("Sequence of ports"), false);
    m_method->addItem(tr("Signed packet"), true);
    m_method->setCurrentIndex(sequence.signedPacket ? 1 : 0);
    auto* steps = new QHBoxLayout;
    m_steps->setPlaceholderText(QStringLiteral("tcp:7000, udp:9000, tcp:8000"));
    steps->addWidget(m_steps, 1);
    auto* random = new QPushButton(tr("Random"));
    random->setAutoDefault(false);
    connect(random, &QPushButton::clicked, this, [this] {
        m_steps->setText(m_method->currentData().toBool()
                             ? randomSteps()
                                   .section(QLatin1Char(','), 0, 0)
                                   .replace(QStringLiteral("tcp"), QStringLiteral("udp"))
                             : randomSteps());
    });
    steps->addWidget(random);
    m_window->setRange(1, 300);
    m_window->setValue(sequence.windowSeconds);
    m_window->setSuffix(tr(" seconds"));
    form->addRow(tr("Name"), m_name);
    form->addRow(tr("Method"), m_method);
    form->addRow(tr("Steps"), steps);
    form->addRow(tr("Maximum duration"), m_window);
    form->addRow(tr("Key"), m_secret);
    recognition->body()->addLayout(form);
    recognition->body()->addWidget(m_help);
    recognition->body()->addWidget(m_enabled);
    m_enabled->setChecked(sequence.enabled);
    layout->addWidget(recognition);

    auto* action = new Card(tr("Action"));
    auto* actions = new QFormLayout;
    actions->setHorizontalSpacing(20);
    actions->setRowWrapPolicy(QFormLayout::WrapLongRows);
    m_port->setRange(0, 65535);
    m_port->setValue(sequence.openPort);
    m_port->setSpecialValueText(tr("None"));
    m_protocol->addItem(QStringLiteral("TCP"), static_cast<int>(Protocol::Tcp));
    m_protocol->addItem(QStringLiteral("UDP"), static_cast<int>(Protocol::Udp));
    m_protocol->setCurrentIndex(sequence.openProtocol == Protocol::Udp ? 1 : 0);
    m_duration->setRange(5, 86400);
    m_duration->setValue(sequence.openSeconds);
    m_duration->setSuffix(tr(" seconds"));
    m_program->setPlaceholderText(tr("None. For example /usr/local/sbin/my-script"));
    actions->addRow(tr("Port to open for the sender"), m_port);
    actions->addRow(tr("Protocol"), m_protocol);
    actions->addRow(tr("Open during"), m_duration);
    actions->addRow(tr("Program to start"), m_program);
    actions->addRow(tr("Arguments"), m_arguments);
    actions->addRow(tr("With the account"), m_account);
    action->body()->addLayout(actions);
    action->body()->addWidget(mutedLabel(
        tr("The program and its directories must belong to root. It starts without a shell, and "
           "receives the address of the sender in the variable KNOCK_SOURCE.")));
    layout->addWidget(action);
    auto* row = new QHBoxLayout;
    auto* cancel = new QPushButton(tr("Cancel"));
    auto* save = primaryButton(tr("Save"));
    save->setDefault(true);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(save, &QPushButton::clicked, this, [this] {
        auto checked = this->sequence();
        checked.program.clear(); // Only the service can verify the program.
        if (checked.openPort == 0 && !m_program->text().trimmed().isEmpty()) {
            checked.openPort = 1;
        }
        if (const auto status = validateKnock(checked); !status) {
            showError(this, status.error());
            return;
        }
        accept();
    });
    row->addStretch();
    row->addWidget(cancel);
    row->addWidget(save);
    layout->addLayout(row);
    connect(m_method, &QComboBox::activated, this, &KnockDialog::update);
    update();
}

void KnockDialog::update()
{
    const bool isSigned = m_method->currentData().toBool();
    m_secret->setEnabled(isSigned);
    m_window->setEnabled(!isSigned);
    if (isSigned && m_secret->text().isEmpty()) {
        m_secret->setText(SignedKnock::newSecret());
    }
    m_help->setText(isSigned
                        ? tr("One UDP port. Copy the key in a private file of the other computer, "
                             "then run: networkguard-manager-cli knock HOST udp:PORT --secret-file "
                             "FILE. Both clocks must agree.")
                        : tr("Between 3 and 10 ports, not in order. From the other computer: "
                             "networkguard-manager-cli knock HOST tcp:7000,udp:9000,tcp:8000"));
}

KnockSequence KnockDialog::sequence() const
{
    auto result = m_original;
    result.name = m_name->text().trimmed();
    result.enabled = m_enabled->isChecked();
    result.signedPacket = m_method->currentData().toBool();
    static const QRegularExpression separators(QStringLiteral("[,;\\s]+"));
    result.steps = m_steps->text().toLower().split(separators, Qt::SkipEmptyParts);
    result.secret = result.signedPacket ? m_secret->text().trimmed() : QString();
    result.windowSeconds = m_window->value();
    result.openPort = m_port->value();
    result.openProtocol = static_cast<Protocol>(m_protocol->currentData().toInt());
    result.openSeconds = m_duration->value();
    result.program = m_program->text().trimmed();
    result.arguments = m_arguments->text().split(QLatin1Char(' '), Qt::SkipEmptyParts);
    result.account = m_account->text().trimmed();
    return result;
}

} // namespace netguard
