#include "gui/pages/ComputerPage.h"

#include "core/HostAudit.h"
#include "gui/Texts.h"
#include "gui/Theme.h"

#include <QMessageBox>

namespace netguard {

ComputerPage::ComputerPage(AppContext& context, QWidget* parent)
    : ScrollPage(tr("Computer"),
                 tr("Resistance of the system to attacks by the network and by USB. Every "
                    "correction can be undone."),
                 parent),
      m_context(context)
{
    m_refresh = new QPushButton(tr("Check again"));
    m_refresh->setIcon(Theme::icon(QStringLiteral("refresh")));
    connect(m_refresh, &QPushButton::clicked, this, &ComputerPage::load);
    body()->addWidget(m_refresh, 0, Qt::AlignLeft);
    m_content = new QVBoxLayout;
    m_content->setSpacing(12);
    body()->addLayout(m_content);
    body()->addStretch();
}

void ComputerPage::showEvent(QShowEvent* event)
{
    ScrollPage::showEvent(event);
    load();
}

void ComputerPage::load()
{
    m_context.request(QStringLiteral("audit"), {}, this, [this](const Result<QJsonValue>& reply) {
        if (reply) {
            show(listFromJson<HostCheck>(*reply));
        }
    });
}

void ComputerPage::show(const QList<HostCheck>& checks)
{
    clearLayout(m_content);
    for (const auto& [group, title] :
         {std::pair{"network", tr("Network")}, std::pair{"usb", tr("USB")}}) {
        QList<HostCheck> items;
        std::ranges::copy_if(checks, std::back_inserter(items), [group](const auto& check) {
            return check.group == QLatin1String(group);
        });
        const auto order = [](const HostCheck& check) {
            return check.state == CheckState::Fail      ? 0
                   : check.state == CheckState::Warning ? 1
                   : check.state == CheckState::Unknown ? 2
                   : check.state == CheckState::Pass    ? 3
                                                        : 4;
        };
        std::ranges::stable_sort(items, {}, order);
        const auto passed = std::ranges::count(items, CheckState::Pass, &HostCheck::state);
        const auto concerned =
            items.size() - std::ranges::count(items, CheckState::NotApplicable, &HostCheck::state);
        auto* card = new Card(title, tr("%1 of %2 controls succeed").arg(passed).arg(concerned));
        for (const auto& check : std::as_const(items)) {
            auto* row = new QHBoxLayout;
            row->setSpacing(12);
            auto* icon = new QLabel;
            icon->setPixmap(tintedIcon(Texts::icon(check.state), Texts::color(check.state), 20,
                                       devicePixelRatioF()));
            icon->setToolTip(Texts::checkState(check.state));
            row->addWidget(icon, 0, Qt::AlignTop);
            auto* texts = new QVBoxLayout;
            texts->setSpacing(2);
            texts->addWidget(textLabel(QStringLiteral("%1: %2").arg(
                Texts::checkTitle(check.id), Texts::checkState(check.state))));
            if (check.state != CheckState::Pass && check.state != CheckState::NotApplicable) {
                texts->addWidget(mutedLabel(Texts::checkExplanation(check.id)));
                QStringList details;
                if (!check.value.isEmpty() && check.value != QLatin1String("0")) {
                    details.append(tr("Current state: %1").arg(check.value));
                }
                if (!check.command.isEmpty()) {
                    details.append(tr("Correction: %1").arg(check.command));
                }
                if (!details.isEmpty()) {
                    auto* label = mutedLabel(details.join(QLatin1Char('\n')));
                    label->setTextInteractionFlags(Qt::TextSelectableByMouse);
                    texts->addWidget(label);
                }
            }
            row->addLayout(texts, 1);
            const bool correctable =
                !check.fix.isEmpty() && (check.fixApplied || check.state == CheckState::Warning ||
                                         check.state == CheckState::Fail);
            if (correctable) {
                auto* button =
                    check.fixApplied ? new QPushButton(tr("Undo")) : primaryButton(tr("Correct…"));
                button->setObjectName(QStringLiteral("fix-") + check.fix);
                connect(
                    button, &QPushButton::clicked, this,
                    [this, fix = check.fix, apply = !check.fixApplied] {
                        if (apply) {
                            QMessageBox box(QMessageBox::Question, tr("Correct"),
                                            Texts::fixDescription(fix),
                                            QMessageBox::Apply | QMessageBox::Cancel, this);
                            box.setInformativeText(tr("This file will be created: %1")
                                                       .arg(HardeningActions::filePath(fix)));
                            box.setDetailedText(QString::fromUtf8(HardeningActions::content(fix)));
                            if (box.exec() != QMessageBox::Apply) {
                                return;
                            }
                        }
                        m_context.execute(QStringLiteral("fix"), {{"fix", fix}, {"apply", apply}},
                                          this, [this](const auto&) { load(); });
                    });
                row->addWidget(button, 0, Qt::AlignTop);
            }
            card->body()->addLayout(row);
        }
        m_content->addWidget(card);
    }
}

} // namespace netguard
