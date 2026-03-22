#include "starratingwidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QtMath>

StarRatingWidget::StarRatingWidget(QWidget *parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    setCursor(Qt::PointingHandCursor);
    setFixedHeight(28);
    setMinimumWidth(m_maxStars * 28);
}

void StarRatingWidget::setRating(int rating)
{
    if (m_rating == rating) return;
    m_rating = qBound(0, rating, m_maxStars);
    emit ratingChanged(m_rating);
    update();
}

int StarRatingWidget::starAtPosition(int x) const
{
    double starWidth = width() / static_cast<double>(m_maxStars);
    return qBound(0, static_cast<int>(x / starWidth) + 1, m_maxStars);
}

void StarRatingWidget::mousePressEvent(QMouseEvent *e)
{
    if (m_readOnly) return;
    int star = starAtPosition(e->x());
    setRating(star == m_rating ? 0 : star);
}

void StarRatingWidget::mouseMoveEvent(QMouseEvent *e)
{
    if (m_readOnly) return;
    m_hoverStar = starAtPosition(e->x());
    update();
}

void StarRatingWidget::leaveEvent(QEvent *)
{
    m_hoverStar = -1;
    update();
}

void StarRatingWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    double starWidth = width() / static_cast<double>(m_maxStars);
    double starSize = qMin(starWidth, static_cast<double>(height())) * 0.8;

    for (int i = 0; i < m_maxStars; ++i) {
        double cx = starWidth * i + starWidth / 2.0;
        double cy = height() / 2.0;

        QPainterPath starPath;
        for (int j = 0; j < 5; ++j) {
            double outerAngle = -M_PI / 2.0 + j * 2 * M_PI / 5.0;
            double innerAngle = outerAngle + M_PI / 5.0;
            double outerR = starSize / 2.0;
            double innerR = outerR * 0.4;

            QPointF outerPt(cx + outerR * qCos(outerAngle),
                            cy + outerR * qSin(outerAngle));
            QPointF innerPt(cx + innerR * qCos(innerAngle),
                            cy + innerR * qSin(innerAngle));

            if (j == 0) starPath.moveTo(outerPt);
            else        starPath.lineTo(outerPt);
            starPath.lineTo(innerPt);
        }
        starPath.closeSubpath();

        bool filled = (i < m_rating);
        bool hovered = (m_hoverStar > 0 && i < m_hoverStar);

        if (hovered) {
            p.setBrush(QColor(249, 226, 175, 200));
            p.setPen(QPen(QColor(249, 226, 175), 1));
        } else if (filled) {
            p.setBrush(QColor(249, 226, 175));
            p.setPen(QPen(QColor(249, 226, 175), 1));
        } else {
            p.setBrush(Qt::NoBrush);
            p.setPen(QPen(QColor(88, 91, 112), 1.5));
        }

        p.drawPath(starPath);
    }
}
