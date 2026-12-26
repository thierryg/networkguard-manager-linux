/// @file TrafficChart.h
#pragma once

#include "core/ManagerService.h"

#include <QWidget>

namespace netguard {

/// Received traffic above the line, sent traffic below it, for the last two minutes.
class TrafficChart final : public QWidget
{
    Q_OBJECT

public:
    explicit TrafficChart(QWidget* parent = nullptr);
    void setSamples(const QList<TrafficSample>& samples);
    [[nodiscard]] QSize sizeHint() const override { return {400, 190}; }

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    static constexpr int kSeconds = 120;
    QList<TrafficSample> m_samples;
    int m_hovered{-1}; ///< Age in seconds, or -1.
};

/// "1.2 MB/s"
[[nodiscard]] QString rateText(double bytesPerSecond);

} // namespace netguard
