#include "gui/dialogs/AboutDialog.h"

#include "gui/widgets/Widgets.h"

#include <QApplication>
#include <QDialogButtonBox>
#include <QFile>
#include <QPlainTextEdit>

namespace netguard {

AboutDialog::AboutDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("About NetworkGuard Manager"));
    resize(540, 520);
    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    auto* header = new QHBoxLayout;
    header->setSpacing(14);
    auto* icon = new QLabel;
    icon->setPixmap(QApplication::windowIcon().pixmap(64));
    header->addWidget(icon, 0, Qt::AlignTop);
    auto* texts = new QVBoxLayout;
    auto* name = textLabel(QStringLiteral("NetworkGuard Manager"));
    name->setObjectName(QStringLiteral("pageTitle"));
    texts->addWidget(name);
    texts->addWidget(mutedLabel(tr("Version %1").arg(QStringLiteral(NETGUARD_VERSION))));
    header->addLayout(texts, 1);
    layout->addLayout(header);
    layout->addWidget(textLabel(tr("Filters and observes the incoming and outgoing traffic of a "
                                   "Linux computer, detects attacks and hardens the system.")));
    auto* link =
        new QLabel(QStringLiteral("<a href=\"%1\">%1</a>").arg(QLatin1String(kProjectUrl)));
    link->setObjectName(QStringLiteral("projectLink"));
    link->setOpenExternalLinks(true);
    layout->addWidget(link);
    layout->addWidget(mutedLabel(tr("This program uses nftables, iptables, UFW, firewalld and "
                                    "eBPF. It is not affiliated with these projects.")));
    layout->addWidget(textLabel(tr("MIT license")));
    auto* license = new QPlainTextEdit;
    license->setReadOnly(true);
    if (QFile file(QStringLiteral(":/networkguard-manager/LICENSE"));
        file.open(QIODevice::ReadOnly)) {
        license->setPlainText(QString::fromUtf8(file.readAll()));
    }
    layout->addWidget(license, 1);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
}

} // namespace netguard
