#include "loadingspinner.h"
#include <QPainter>
#include <QtMath>

LoadingSpinner::LoadingSpinner(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(48, 48);
    connect(&m_timer, &QTimer::timeout, [this]() {
        m_angle = (m_angle + 30) % 360;
        update();
    });
    m_timer.start(80);
}

void LoadingSpinner::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    double cx = width() / 2.0;
    double cy = height() / 2.0;
    double radius = qMin(cx, cy) - 6;

    for (int i = 0; i < m_dotCount; ++i) {
        double angle = qDegreesToRadians(m_angle + i * 360.0 / m_dotCount);
        double x = cx + radius * qCos(angle);
        double y = cy + radius * qSin(angle);

        double scale = 1.0 - static_cast<double>(i) / m_dotCount;
        double dotR = 3.0 * scale + 1.5;

        QColor c = m_color;
        c.setAlphaF(scale * 0.9 + 0.1);

        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(QPointF(x, y), dotR, dotR);
    }
}
