#include "gui/pages/FlowRows.h"

#include "gui/Texts.h"
#include "gui/Theme.h"
#include "gui/widgets/Widgets.h"

namespace netguard {

namespace {
QString text(const char* source)
{
    return QCoreApplication::translate("netguard::FlowTable", source);
}
} // namespace

DataTable* createFlowTable()
{
    return new DataTable(
        {{text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Direction")), 110, 0},
         {text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Remote computer")), 180, 0},
         {text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Name")), 170, 3},
         {text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Protocol")), 90, 1},
         {text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Service")), 130, 0},
         {text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Program")), 100, 2},
         {text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Count")), 70, 3},
         {text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Risk")), 110, 1},
         {text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Last time")), 135, 2},
         {text(QT_TRANSLATE_NOOP("netguard::FlowTable", "Decision")), 100, 0}},
        text(QT_TRANSLATE_NOOP("netguard::FlowTable", "No blocked flow.")));
}

QString serviceText(const Endpoints& ends, const QString& application)
{
    const QString name =
        application.isEmpty() ? serviceName(ends.destinationPort, ends.protocol) : application;
    if (ends.destinationPort == 0) {
        return name.isEmpty() ? Texts::protocol(ends.protocol) : name;
    }
    return name.isEmpty() ? QString::number(ends.destinationPort)
                          : QStringLiteral("%1 (%2)").arg(name).arg(ends.destinationPort);
}

QList<Row> flowRows(const QList<BlockedFlow>& flows)
{
    const auto& colors = Theme::colors();
    QList<Row> rows;
    for (const auto& flow : flows) {
        QStringList reasons;
        for (const auto& reason : flow.reasons) {
            reasons.append(Texts::flowReason(reason));
        }
        rows.append({flow.id,
                     {{Texts::direction(flow.direction), Texts::directionIcon(flow.direction),
                       colors.muted},
                      {flow.remote()},
                      {flow.hostname},
                      {Texts::protocol(flow.ends.protocol)},
                      {serviceText(flow.ends, flow.application), {}, {}, flow.ends.destinationPort},
                      {flow.process.name, {}, {}, {}, flow.process.path},
                      {QString::number(flow.count), {}, {}, flow.count},
                      {Texts::severity(flow.risk), Texts::icon(flow.risk), Texts::color(flow.risk),
                       static_cast<int>(flow.risk), reasons.join(QLatin1Char('\n'))},
                      {timeText(flow.last), {}, {}, flow.last},
                      {Texts::decision(flow.decision),
                       flow.decision == Decision::Allowed   ? QStringLiteral("check")
                       : flow.decision == Decision::Blocked ? QStringLiteral("blocked")
                                                            : QStringLiteral("question"),
                       flow.decision == Decision::Allowed   ? colors.success
                       : flow.decision == Decision::Blocked ? colors.error
                                                            : colors.warning}}});
    }
    return rows;
}

} // namespace netguard
