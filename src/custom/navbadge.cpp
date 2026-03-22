#include "navbadge.h"
#include <QPainter>

NavBadge::NavBadge(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(24, 24);
}

void NavBadge::setValue(int val)
{
    m_value = val;
    setVisible(val > 0);
    update();
}

void NavBadge::paintEvent(QPaintEvent *)
{
    if (m_value <= 0) return;

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.setPen(Qt::NoPen);
    p.setBrush(m_color);
    p.drawEllipse(rect().adjusted(1, 1, -1, -1));

    QFont f = font();
    f.setPixelSize(11);
    f.setBold(true);
    p.setFont(f);
    p.setPen(QColor(30, 30, 46));

    QString text = m_value > 99 ? "99+" : QString::number(m_value);
    p.drawText(rect(), Qt::AlignCenter, text);
}
