#ifndef CIRCULARPROGRESSBAR_H
#define CIRCULARPROGRESSBAR_H

#include <QWidget>
#include <QPropertyAnimation>

class CircularProgressBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double value READ value WRITE setValue)

public:
    explicit CircularProgressBar(QWidget *parent = nullptr);

    double value() const { return m_value; }
    void setValue(double v);
    void setRange(double min, double max);
    void setColor(const QColor &c) { m_color = c; update(); }
    void setLineWidth(int w) { m_lineWidth = w; update(); }

    void animateTo(double target);

    QSize sizeHint() const override { return {120, 120}; }
    QSize minimumSizeHint() const override { return {80, 80}; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    double m_value = 0;
    double m_min = 0;
    double m_max = 100;
    QColor m_color{137, 180, 250};
    int m_lineWidth = 8;
    QPropertyAnimation *m_anim = nullptr;
};

#endif // CIRCULARPROGRESSBAR_H
