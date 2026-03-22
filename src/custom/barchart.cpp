#include "barchart.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

BarChart::BarChart(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(200, 140);
}

void BarChart::setData(const QVector<BarData> &data)
{
    m_data = data;
    update();
}

void BarChart::paintEvent(QPaintEvent *)
{
    if (m_data.isEmpty()) return;

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const int leftMargin = 50;
    const int rightMargin = 20;
    const int topMargin = m_title.isEmpty() ? 20 : 40;
    const int bottomMargin = 40;

    QRectF chartArea(leftMargin, topMargin,
                     width() - leftMargin - rightMargin,
                     height() - topMargin - bottomMargin);

    // Title
    if (!m_title.isEmpty()) {
        QFont f = font();
        f.setPixelSize(14);
        f.setBold(true);
        p.setFont(f);
        p.setPen(QColor(205, 214, 244));
        p.drawText(QRectF(0, 4, width(), 28), Qt::AlignCenter, m_title);
    }

    double maxVal = 0;
    for (auto &d : m_data) maxVal = qMax(maxVal, d.value);
    maxVal = qCeil(maxVal / 10.0) * 10;
    if (maxVal < 1) maxVal = 1;

    // Grid lines & Y labels
    QFont f = font();
    f.setPixelSize(10);
    p.setFont(f);
    int gridCount = 5;
    for (int i = 0; i <= gridCount; ++i) {
        double y = chartArea.bottom() - chartArea.height() * i / gridCount;
        double val = maxVal * i / gridCount;

        p.setPen(QPen(QColor(49, 50, 68), 1));
        p.drawLine(QPointF(chartArea.left(), y), QPointF(chartArea.right(), y));

        p.setPen(QColor(166, 173, 200));
        p.drawText(QRectF(0, y - 8, leftMargin - 6, 16),
                   Qt::AlignRight | Qt::AlignVCenter,
                   QString::number(val, 'f', 0));
    }

    // Bars
    double barSpacing = chartArea.width() / m_data.size();
    double barWidth = barSpacing * 0.6;

    for (int i = 0; i < m_data.size(); ++i) {
        double barHeight = chartArea.height() * m_data[i].value / maxVal;
        double x = chartArea.left() + barSpacing * i + (barSpacing - barWidth) / 2;
        double y = chartArea.bottom() - barHeight;

        QLinearGradient grad(x, y, x, chartArea.bottom());
        QColor c = m_data[i].color;
        grad.setColorAt(0, c);
        c.setAlpha(120);
        grad.setColorAt(1, c);

        QPainterPath barPath;
        barPath.addRoundedRect(QRectF(x, y, barWidth, barHeight), 4, 4);
        p.fillPath(barPath, grad);

        // Value on top
        p.setPen(QColor(205, 214, 244));
        f.setPixelSize(10);
        f.setBold(true);
        p.setFont(f);
        p.drawText(QRectF(x, y - 18, barWidth, 16),
                   Qt::AlignCenter,
                   QString::number(m_data[i].value, 'f', 0));

        // Label at bottom
        f.setBold(false);
        f.setPixelSize(10);
        p.setFont(f);
        p.setPen(QColor(166, 173, 200));
        p.drawText(QRectF(x - 4, chartArea.bottom() + 4, barWidth + 8, 20),
                   Qt::AlignCenter, m_data[i].label);
    }
}
