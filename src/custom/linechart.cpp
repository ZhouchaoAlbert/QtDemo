#include "linechart.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>
#include <cstdlib>

LineChart::LineChart(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(200, 120);
}

void LineChart::addPoint(double value)
{
    m_points.append(value);
    if (m_points.size() > m_maxPoints)
        m_points.removeFirst();
    update();
}

void LineChart::setAutoScroll(bool on)
{
    m_autoScroll = on;
    if (on) {
        connect(&m_timer, &QTimer::timeout, [this]() {
            double val = 50 + 30 * qSin(m_points.size() * 0.15)
                       + (rand() % 20 - 10);
            addPoint(val);
        });
        m_timer.start(100);
    } else {
        m_timer.stop();
    }
}

void LineChart::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const int leftMargin = 40;
    const int rightMargin = 10;
    const int topMargin = m_title.isEmpty() ? 10 : 30;
    const int bottomMargin = 20;

    QRectF chartArea(leftMargin, topMargin,
                     width() - leftMargin - rightMargin,
                     height() - topMargin - bottomMargin);

    // Background
    p.fillRect(chartArea, QColor(24, 24, 37));

    // Title
    if (!m_title.isEmpty()) {
        QFont f = font();
        f.setPixelSize(13);
        f.setBold(true);
        p.setFont(f);
        p.setPen(QColor(205, 214, 244));
        p.drawText(QRectF(0, 4, width(), 22), Qt::AlignCenter, m_title);
    }

    if (m_points.size() < 2) return;

    double minVal = *std::min_element(m_points.begin(), m_points.end());
    double maxVal = *std::max_element(m_points.begin(), m_points.end());
    if (qFuzzyCompare(minVal, maxVal)) { minVal -= 1; maxVal += 1; }
    double range = maxVal - minVal;
    minVal -= range * 0.1;
    maxVal += range * 0.1;
    range = maxVal - minVal;

    // Grid
    p.setPen(QPen(QColor(49, 50, 68), 1));
    QFont f = font();
    f.setPixelSize(9);
    p.setFont(f);
    for (int i = 0; i <= 4; ++i) {
        double y = chartArea.bottom() - chartArea.height() * i / 4;
        p.setPen(QPen(QColor(49, 50, 68), 1));
        p.drawLine(QPointF(chartArea.left(), y), QPointF(chartArea.right(), y));
        double val = minVal + range * i / 4;
        p.setPen(QColor(166, 173, 200));
        p.drawText(QRectF(0, y - 6, leftMargin - 4, 12),
                   Qt::AlignRight | Qt::AlignVCenter,
                   QString::number(val, 'f', 0));
    }

    // Build path
    QPainterPath linePath;
    double xStep = chartArea.width() / (m_maxPoints - 1);

    int startIdx = qMax(0, m_points.size() - m_maxPoints);
    for (int i = startIdx; i < m_points.size(); ++i) {
        double x = chartArea.left() + (i - startIdx) * xStep;
        double y = chartArea.bottom() - (m_points[i] - minVal) / range * chartArea.height();
        if (i == startIdx) linePath.moveTo(x, y);
        else               linePath.lineTo(x, y);
    }

    // Fill under line
    QPainterPath fillPath = linePath;
    double lastX = chartArea.left() + (m_points.size() - 1 - startIdx) * xStep;
    double firstX = chartArea.left();
    fillPath.lineTo(lastX, chartArea.bottom());
    fillPath.lineTo(firstX, chartArea.bottom());
    fillPath.closeSubpath();

    QLinearGradient fillGrad(0, chartArea.top(), 0, chartArea.bottom());
    QColor fc = m_color;
    fc.setAlpha(60);
    fillGrad.setColorAt(0, fc);
    fc.setAlpha(5);
    fillGrad.setColorAt(1, fc);
    p.fillPath(fillPath, fillGrad);

    // Draw line
    p.setPen(QPen(m_color, 2));
    p.setBrush(Qt::NoBrush);
    p.drawPath(linePath);

    // Last point dot
    if (!m_points.isEmpty()) {
        double lx = chartArea.left() + (m_points.size() - 1 - startIdx) * xStep;
        double ly = chartArea.bottom() - (m_points.last() - minVal) / range * chartArea.height();
        p.setPen(Qt::NoPen);
        p.setBrush(m_color);
        p.drawEllipse(QPointF(lx, ly), 4, 4);
        QColor glow = m_color;
        glow.setAlpha(60);
        p.setBrush(glow);
        p.drawEllipse(QPointF(lx, ly), 7, 7);
    }
}
