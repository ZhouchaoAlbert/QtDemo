#include "thermometer.h"
#include <QPainter>
#include <QPainterPath>

Thermometer::Thermometer(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(50, 150);
}

void Thermometer::setValue(double v)
{
    v = qBound(m_min, v, m_max);
    if (qFuzzyCompare(m_value, v)) return;
    m_value = v;
    update();
}

void Thermometer::setRange(double min, double max)
{
    m_min = min;
    m_max = max;
    m_value = qBound(m_min, m_value, m_max);
    update();
}

void Thermometer::animateTo(double target)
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

void Thermometer::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    double w = width();
    double h = height();

    double bulbR = w * 0.35;
    double tubeW = w * 0.24;
    double tubeX = (w - tubeW) / 2.0;
    double bulbCy = h - bulbR - 4;
    double tubeTop = 20.0;
    double tubeH = bulbCy - bulbR * 0.5 - tubeTop;

    // Tube background
    QPainterPath tubePath;
    tubePath.addRoundedRect(QRectF(tubeX, tubeTop, tubeW, tubeH + bulbR * 0.5), tubeW / 2, tubeW / 2);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(49, 50, 68));
    p.drawPath(tubePath);

    // Bulb background
    p.drawEllipse(QPointF(w / 2.0, bulbCy), bulbR, bulbR);

    double ratio = (m_value - m_min) / (m_max - m_min);
    double fillH = tubeH * ratio;
    double fillTop = tubeTop + tubeH - fillH;

    // Temperature color
    QColor tempColor;
    if (m_value < 0)
        tempColor = QColor(116, 199, 236);
    else if (m_value < 25)
        tempColor = QColor(137, 180, 250);
    else if (m_value < 35)
        tempColor = QColor(249, 226, 175);
    else
        tempColor = QColor(243, 139, 168);

    // Fill tube
    QPainterPath fillPath;
    fillPath.addRoundedRect(QRectF(tubeX, fillTop, tubeW, tubeH - (fillTop - tubeTop) + bulbR * 0.5),
                            tubeW / 2, tubeW / 2);
    p.setBrush(tempColor);
    p.drawPath(fillPath);

    // Fill bulb
    p.setBrush(tempColor);
    p.drawEllipse(QPointF(w / 2.0, bulbCy), bulbR - 2, bulbR - 2);

    // Tick marks
    QFont f = font();
    f.setPixelSize(9);
    p.setFont(f);
    p.setPen(QColor(166, 173, 200));

    int tickCount = 7;
    for (int i = 0; i <= tickCount; ++i) {
        double y = tubeTop + tubeH - tubeH * i / tickCount;
        double val = m_min + (m_max - m_min) * i / tickCount;
        p.drawLine(QPointF(tubeX - 4, y), QPointF(tubeX, y));
        p.drawText(QRectF(0, y - 7, tubeX - 6, 14),
                   Qt::AlignRight | Qt::AlignVCenter,
                   QString::number(val, 'f', 0));
    }

    // Value text in bulb
    f.setPixelSize(12);
    f.setBold(true);
    p.setFont(f);
    p.setPen(QColor(30, 30, 46));
    p.drawText(QRectF(0, bulbCy - 10, w, 20), Qt::AlignCenter,
               QString::number(m_value, 'f', 1) + QString("°"));
}
