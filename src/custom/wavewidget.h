#ifndef WAVEWIDGET_H
#define WAVEWIDGET_H

#include <QWidget>
#include <QTimer>

class WaveWidget : public QWidget
{
    Q_OBJECT
public:
    explicit WaveWidget(QWidget *parent = nullptr);

    void setColor(const QColor &c) { m_color = c; }
    void setAmplitude(double a) { m_amplitude = a; }
    void setSpeed(double s) { m_speed = s; }

    QSize sizeHint() const override { return {300, 100}; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QColor m_color{137, 180, 250};
    double m_amplitude = 20.0;
    double m_speed     = 2.0;
    double m_phase     = 0.0;
    QTimer m_timer;
};

#endif // WAVEWIDGET_H
