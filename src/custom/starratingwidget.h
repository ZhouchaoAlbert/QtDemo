#ifndef STARRATINGWIDGET_H
#define STARRATINGWIDGET_H

#include <QWidget>

class StarRatingWidget : public QWidget
{
    Q_OBJECT
public:
    explicit StarRatingWidget(QWidget *parent = nullptr);

    int rating() const { return m_rating; }
    void setRating(int rating);
    void setMaxStars(int max) { m_maxStars = max; update(); }
    void setReadOnly(bool ro) { m_readOnly = ro; }

    QSize sizeHint() const override { return {m_maxStars * 28, 28}; }

signals:
    void ratingChanged(int);

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void leaveEvent(QEvent *) override;

private:
    int starAtPosition(int x) const;

    int m_rating    = 0;
    int m_hoverStar = -1;
    int m_maxStars  = 5;
    bool m_readOnly = false;
};

#endif // STARRATINGWIDGET_H
