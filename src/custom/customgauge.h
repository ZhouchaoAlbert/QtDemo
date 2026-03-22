#ifndef CUSTOMGAUGE_H
#define CUSTOMGAUGE_H

#include <QWidget>
#include <QPropertyAnimation>

class CustomGauge : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double value READ value WRITE setValue NOTIFY valueChanged)

public:
    explicit CustomGauge(QWidget *parent = nullptr);

    double value() const { return m_value; }
    void setValue(double v);

    void setRange(double min, double max);
    void setUnit(const QString &unit) { m_unit = unit; update(); }
    void setTitle(const QString &t) { m_title = t; update(); }

    void animateTo(double target);

    QSize sizeHint() const override { return {220, 220}; }
    QSize minimumSizeHint() const override { return {140, 140}; }

signals:
    void valueChanged(double);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    double m_value = 0;
    double m_min   = 0;
    double m_max   = 100;
    QString m_unit;
    QString m_title;
    QPropertyAnimation *m_anim = nullptr;
};

#endif // CUSTOMGAUGE_H
