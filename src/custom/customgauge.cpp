#include "customgauge.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

CustomGauge::CustomGauge(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(140, 140);
}

void CustomGauge::setValue(double v)
{
    v = qBound(m_min, v, m_max);
    if (qFuzzyCompare(m_value, v)) return;
    m_value = v;
    emit valueChanged(m_value);
    update();
}

void CustomGauge::setRange(double min, double max)
{
    m_min = min;
    m_max = max;
    m_value = qBound(m_min, m_value, m_max);
    update();
}

void CustomGauge::animateTo(double target)
{
    if (!m_anim) {
        m_anim = new QPropertyAnimation(this, "value", this);
        m_anim->setDuration(800);
        m_anim->setEasingCurve(QEasingCurve::OutCubic);
    }
    m_anim->stop();
    m_anim->setStartValue(m_value);
    m_anim->setEndValue(qBound(m_min, target, m_max));
    m_anim->start();
}

void CustomGauge::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    int side = qMin(width(), height());
    p.translate(width() / 2.0, height() / 2.0);
    p.scale(side / 240.0, side / 240.0);

    // Background arc (track)
    double startAngle = 225;
    double spanAngle  = -270;
    double ratio = (m_value - m_min) / (m_max - m_min);

    QPen trackPen(QColor(49, 50, 68), 12, Qt::SolidLine, Qt::RoundCap);
    p.setPen(trackPen);
    p.drawArc(QRectF(-95, -95, 190, 190), startAngle * 16, spanAngle * 16);

    // Value arc with gradient
    QConicalGradient gradient(0, 0, 225);
    gradient.setColorAt(0.0, QColor(137, 180, 250));
    gradient.setColorAt(0.5, QColor(116, 199, 236));
    gradient.setColorAt(1.0, QColor(166, 227, 161));

    QPen valuePen(QBrush(gradient), 12, Qt::SolidLine, Qt::RoundCap);
    p.setPen(valuePen);
    p.drawArc(QRectF(-95, -95, 190, 190), startAngle * 16, spanAngle * ratio * 16);

    // Tick marks
    p.setPen(QPen(QColor(88, 91, 112), 1));
    for (int i = 0; i <= 27; ++i) {
        double angle = qDegreesToRadians(225.0 - i * 10.0);
        double r1 = (i % 3 == 0) ? 78 : 82;
        double r2 = 88;
        p.drawLine(QPointF(r1 * qCos(angle), -r1 * qSin(angle)),
                   QPointF(r2 * qCos(angle), -r2 * qSin(angle)));
    }

    // Tick labels
    QFont f = font();
    f.setPixelSize(10);
    p.setFont(f);
    p.setPen(QColor(166, 173, 200));
    int labelCount = 10;
    for (int i = 0; i <= labelCount; ++i) {
        double angle = qDegreesToRadians(225.0 - i * 27.0);
        double r = 68;
        double val = m_min + (m_max - m_min) * i / labelCount;
        QString text = QString::number(val, 'f', 0);
        QPointF pos(r * qCos(angle), -r * qSin(angle));
        QRectF textRect(pos.x() - 15, pos.y() - 7, 30, 14);
        p.drawText(textRect, Qt::AlignCenter, text);
    }

    // Needle indicator dot
    double needleAngle = qDegreesToRadians(225.0 - ratio * 270.0);
    double needleR = 95;
    QPointF needlePos(needleR * qCos(needleAngle), -needleR * qSin(needleAngle));
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(137, 180, 250));
    p.drawEllipse(needlePos, 6, 6);
    p.setBrush(QColor(137, 180, 250, 80));
    p.drawEllipse(needlePos, 10, 10);

    // Center value text
    f.setPixelSize(32);
    f.setBold(true);
    p.setFont(f);
    p.setPen(QColor(205, 214, 244));
    p.drawText(QRectF(-60, -25, 120, 40), Qt::AlignCenter,
               QString::number(m_value, 'f', 1));

    // Unit
    f.setPixelSize(13);
    f.setBold(false);
    p.setFont(f);
    p.setPen(QColor(137, 180, 250));
    p.drawText(QRectF(-40, 15, 80, 20), Qt::AlignCenter, m_unit);

    // Title
    if (!m_title.isEmpty()) {
        f.setPixelSize(11);
        p.setFont(f);
        p.setPen(QColor(166, 173, 200));
        p.drawText(QRectF(-50, 35, 100, 16), Qt::AlignCenter, m_title);
    }
}
