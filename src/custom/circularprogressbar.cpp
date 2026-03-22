#include "circularprogressbar.h"
#include <QPainter>

CircularProgressBar::CircularProgressBar(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(80, 80);
}

void CircularProgressBar::setValue(double v)
{
    v = qBound(m_min, v, m_max);
    if (qFuzzyCompare(m_value, v)) return;
    m_value = v;
    update();
}

void CircularProgressBar::setRange(double min, double max)
{
    m_min = min;
    m_max = max;
    m_value = qBound(m_min, m_value, m_max);
    update();
}

void CircularProgressBar::animateTo(double target)
{
    if (!m_anim) {
        m_anim = new QPropertyAnimation(this, "value", this);
        m_anim->setDuration(600);
        m_anim->setEasingCurve(QEasingCurve::OutCubic);
    }
    m_anim->stop();
    m_anim->setStartValue(m_value);
    m_anim->setEndValue(qBound(m_min, target, m_max));
    m_anim->start();
}

void CircularProgressBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    int side = qMin(width(), height());
    QRectF rect((width() - side) / 2.0 + m_lineWidth,
                (height() - side) / 2.0 + m_lineWidth,
                side - 2.0 * m_lineWidth,
                side - 2.0 * m_lineWidth);

    double ratio = (m_value - m_min) / (m_max - m_min);
    int startAngle = 90 * 16;
    int spanAngle  = -static_cast<int>(ratio * 360 * 16);

    // Track
    QPen trackPen(QColor(49, 50, 68), m_lineWidth, Qt::SolidLine, Qt::RoundCap);
    p.setPen(trackPen);
    p.drawArc(rect, 0, 360 * 16);

    // Value arc
    QPen valuePen(m_color, m_lineWidth, Qt::SolidLine, Qt::RoundCap);
    p.setPen(valuePen);
    p.drawArc(rect, startAngle, spanAngle);

    // Text
    p.setPen(QColor(205, 214, 244));
    QFont f = font();
    f.setPixelSize(side / 5);
    f.setBold(true);
    p.setFont(f);
    p.drawText(rect, Qt::AlignCenter, QString::number(qRound(ratio * 100)) + "%");
}
