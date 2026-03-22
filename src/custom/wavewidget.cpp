#include "wavewidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

WaveWidget::WaveWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumHeight(80);
    connect(&m_timer, &QTimer::timeout, [this]() {
        m_phase += 0.05 * m_speed;
        if (m_phase > 2 * M_PI) m_phase -= 2 * M_PI;
        update();
    });
    m_timer.start(30);
}

void WaveWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    double w = width();
    double h = height();
    double cy = h / 2.0;

    // Draw multiple waves with different phases and alphas
    for (int wave = 0; wave < 3; ++wave) {
        QPainterPath path;
        double phaseOff = wave * 0.8;
        double ampScale = 1.0 - wave * 0.2;
        int alpha = 180 - wave * 50;

        QColor c = m_color;
        c.setAlpha(alpha);

        path.moveTo(0, cy);
        for (double x = 0; x <= w; x += 2) {
            double y = cy + m_amplitude * ampScale
                       * qSin(2 * M_PI * x / w * 2.0 + m_phase + phaseOff)
                       * qSin(M_PI * x / w);
            path.lineTo(x, y);
        }

        // Fill below wave
        QPainterPath fillPath = path;
        fillPath.lineTo(w, h);
        fillPath.lineTo(0, h);
        fillPath.closeSubpath();

        QColor fillColor = c;
        fillColor.setAlpha(alpha / 4);
        p.fillPath(fillPath, fillColor);

        p.setPen(QPen(c, 2));
        p.drawPath(path);
    }
}
