#ifndef THERMOMETER_H
#define THERMOMETER_H

#include <QWidget>
#include <QPropertyAnimation>

class Thermometer : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double value READ value WRITE setValue)

public:
    explicit Thermometer(QWidget *parent = nullptr);

    double value() const { return m_value; }
    void setValue(double v);
    void setRange(double min, double max);
    void animateTo(double target);

    QSize sizeHint() const override { return {60, 220}; }
    QSize minimumSizeHint() const override { return {50, 150}; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    double m_value = 20;
    double m_min = -20;
    double m_max = 50;
    QPropertyAnimation *m_anim = nullptr;
};

#endif // THERMOMETER_H
