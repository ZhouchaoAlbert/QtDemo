#include "colorpickerwidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QConicalGradient>
#include <QRadialGradient>
#include <QtMath>
#include<QPainterPath>
ColorPickerWidget::ColorPickerWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(180, 180);
    setCursor(Qt::CrossCursor);
}

void ColorPickerWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    int side = qMin(width(), height());
    double cx = width() / 2.0;
    double cy = height() / 2.0;
    double outerR = side / 2.0 - 4;
    double innerR = outerR - 24;

    // Hue ring
    QConicalGradient hueGrad(cx, cy, 0);
    for (int i = 0; i <= 360; i += 10) {
        hueGrad.setColorAt(i / 360.0, QColor::fromHsv(i, 255, 255));
    }

    QPainterPath ringPath;
    ringPath.addEllipse(QPointF(cx, cy), outerR, outerR);
    QPainterPath inner;
    inner.addEllipse(QPointF(cx, cy), innerR, innerR);
    ringPath -= inner;

    p.setPen(Qt::NoPen);
    p.setBrush(hueGrad);
    p.drawPath(ringPath);

    // Inner saturation/brightness square
    double sqSize = innerR * 1.2;
    QRectF sqRect(cx - sqSize / 2, cy - sqSize / 2, sqSize, sqSize);

    QLinearGradient whiteGrad(sqRect.topLeft(), sqRect.topRight());
    whiteGrad.setColorAt(0, Qt::white);
    whiteGrad.setColorAt(1, QColor::fromHsv(m_selectedColor.hsvHue() >= 0 ? m_selectedColor.hsvHue() : 0, 255, 255));
    p.fillRect(sqRect, whiteGrad);

    QLinearGradient blackGrad(sqRect.topLeft(), sqRect.bottomLeft());
    blackGrad.setColorAt(0, QColor(0, 0, 0, 0));
    blackGrad.setColorAt(1, Qt::black);
    p.fillRect(sqRect, blackGrad);

    // Selected color indicator at bottom
    QRectF previewRect(cx - 20, height() - 4, 40, 4);
    p.setBrush(m_selectedColor);
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(previewRect, 2, 2);
}

void ColorPickerWidget::mousePressEvent(QMouseEvent *e)
{
    pickColor(e->pos());
}

void ColorPickerWidget::mouseMoveEvent(QMouseEvent *e)
{
    if (e->buttons() & Qt::LeftButton)
        pickColor(e->pos());
}

void ColorPickerWidget::pickColor(const QPoint &pos)
{
    double cx = width() / 2.0;
    double cy = height() / 2.0;
    double dx = pos.x() - cx;
    double dy = pos.y() - cy;
    double angle = qAtan2(-dy, dx);
    if (angle < 0) angle += 2 * M_PI;
    int hue = static_cast<int>(angle * 180.0 / M_PI) % 360;

    double dist = qSqrt(dx * dx + dy * dy);
    int side = qMin(width(), height());
    double outerR = side / 2.0 - 4;
    int sat = qBound(0, static_cast<int>(dist / outerR * 255), 255);

    m_selectedColor = QColor::fromHsv(hue, sat, 255);
    emit colorSelected(m_selectedColor);
    update();
}
