#include "switchbutton.h"
#include <QPainter>

SwitchButton::SwitchButton(QWidget *parent)
    : QWidget(parent)
{
    setCursor(Qt::PointingHandCursor);
    setFixedSize(56, 28);

    m_anim = new QPropertyAnimation(this, "position", this);
    m_anim->setDuration(200);
    m_anim->setEasingCurve(QEasingCurve::InOutCubic);
}

void SwitchButton::setChecked(bool checked)
{
    if (m_checked == checked) return;
    m_checked = checked;

    m_anim->stop();
    m_anim->setStartValue(m_pos);
    m_anim->setEndValue(m_checked ? 1.0 : 0.0);
    m_anim->start();

    emit toggled(m_checked);
}

void SwitchButton::mousePressEvent(QMouseEvent *)
{
    setChecked(!m_checked);
}

void SwitchButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    double w = width();
    double h = height();
    double radius = h / 2.0;

    QColor bgOff(69, 71, 90);
    QColor bgOn(137, 180, 250);
    QColor bg = bgOff;
    bg.setRedF(bgOff.redF() + (bgOn.redF() - bgOff.redF()) * m_pos);
    bg.setGreenF(bgOff.greenF() + (bgOn.greenF() - bgOff.greenF()) * m_pos);
    bg.setBlueF(bgOff.blueF() + (bgOn.blueF() - bgOff.blueF()) * m_pos);

    p.setPen(Qt::NoPen);
    p.setBrush(bg);
    p.drawRoundedRect(QRectF(0, 0, w, h), radius, radius);

    double handleR = h * 0.4;
    double margin  = (h - handleR * 2) / 2.0;
    double xStart  = margin + handleR;
    double xEnd    = w - margin - handleR;
    double cx      = xStart + (xEnd - xStart) * m_pos;
    double cy      = h / 2.0;

    // Handle shadow
    p.setBrush(QColor(0, 0, 0, 30));
    p.drawEllipse(QPointF(cx, cy + 1), handleR, handleR);

    // Handle
    p.setBrush(QColor(205, 214, 244));
    p.drawEllipse(QPointF(cx, cy), handleR, handleR);
}
