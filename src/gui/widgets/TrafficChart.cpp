#include "gui/widgets/TrafficChart.h"

#include "gui/Theme.h"
#include "gui/widgets/Widgets.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>

#include <cmath>

namespace netguard {

namespace {
/// Rounds up to 1, 2 or 5 times a power of ten, for a readable scale.
double niceMaximum(double value)
{
    const double power = std::pow(10, std::floor(std::log10(std::max(value, 1000.0))));
    for (const double step : {1.0, 2.0, 5.0, 10.0}) {
        if (value <= step * power) {
            return step * power;
        }
    }
    return value;
}
} // namespace

QString rateText(double bytesPerSecond)
{
    return QObject::tr("%1/s").arg(sizeText(static_cast<qint64>(bytesPerSecond)));
}

TrafficChart::TrafficChart(QWidget* parent) : QWidget(parent)
{
    setMinimumHeight(170);
    setMouseTracking(true);
    setAccessibleName(tr("Network traffic of the last two minutes"));
}

void TrafficChart::setSamples(const QList<TrafficSample>& samples)
{
    m_samples = samples;
    if (!samples.isEmpty()) {
        setAccessibleDescription(
            tr("Received: %1, sent: %2")
                .arg(rateText(samples.last().received), rateText(samples.last().sent)));
    }
    update();
}

void TrafficChart::mouseMoveEvent(QMouseEvent* event)
{
    m_hovered = std::clamp(
        static_cast<int>((1 - event->position().x() / std::max(1, width())) * (kSeconds - 1) + 0.5),
        0, kSeconds - 1);
    update();
}
void TrafficChart::leaveEvent(QEvent*)
{
    m_hovered = -1;
    update();
}

void TrafficChart::paintEvent(QPaintEvent*)
{
    const auto& colors = Theme::colors();
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const int text = fontMetrics().height();
    const QRectF area(0, text + 10, width(), height() - text - 14);
    double maximum = 0;
    for (const auto& sample : m_samples) {
        maximum = std::max({maximum, sample.received, sample.sent});
    }
    maximum = niceMaximum(maximum);
    const double middle = area.center().y();
    const double scale = area.height() / 2 / maximum;
    const auto x = [&](qsizetype i) {
        return area.right() -
               static_cast<double>(m_samples.size() - 1 - i) * area.width() / (kSeconds - 1);
    };

    // Recessive grid: the center line and the maximum on both sides.
    painter.setPen(QPen(colors.border, 1));
    for (const double y : {area.top(), middle, area.bottom()}) {
        painter.drawLine(QPointF(0, y), QPointF(width(), y));
    }
    for (const bool in : {true, false}) {
        if (m_samples.size() < 2) {
            break;
        }
        const QColor color = in ? colors.info : colors.accent;
        QPainterPath line;
        for (qsizetype i = 0; i < m_samples.size(); ++i) {
            const QPointF point(
                x(i), middle + (in ? -m_samples.at(i).received : m_samples.at(i).sent) * scale);
            i == 0 ? line.moveTo(point) : line.lineTo(point);
        }
        QPainterPath fill = line;
        fill.lineTo(x(m_samples.size() - 1), middle);
        fill.lineTo(x(0), middle);
        fill.closeSubpath();
        QColor light = color;
        light.setAlpha(45);
        painter.fillPath(fill, light);
        painter.setPen(QPen(color, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawPath(line);
    }

    // The legend carries the values, so the reader does not need the scale.
    const qsizetype index =
        m_hovered >= 0 ? m_samples.size() - 1 - m_hovered : m_samples.size() - 1;
    const TrafficSample sample = m_samples.value(index);
    double left = 0;
    for (const auto& [color, label] :
         {std::pair{colors.info, tr("Received: %1").arg(rateText(sample.received))},
          std::pair{colors.accent, tr("Sent: %1").arg(rateText(sample.sent))}}) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(color);
        painter.drawRoundedRect(QRectF(left, text / 2.0 - 4, 10, 10), 2, 2);
        painter.setPen(colors.text);
        painter.drawText(QPointF(left + 16, text - 3), label);
        left += 16 + fontMetrics().horizontalAdvance(label) + 20;
    }
    painter.setPen(colors.muted);
    const QString top = m_hovered >= 0 && index >= 0 ? tr("%1 s ago").arg(m_hovered)
                                                     : tr("maximum %1").arg(rateText(maximum));
    painter.drawText(QRectF(0, 0, width(), text), Qt::AlignRight | Qt::AlignVCenter, top);
    if (m_hovered >= 0 && index >= 0) {
        painter.setPen(QPen(colors.muted, 1, Qt::DashLine));
        painter.drawLine(QPointF(x(index), area.top()), QPointF(x(index), area.bottom()));
    }
}

} // namespace netguard
