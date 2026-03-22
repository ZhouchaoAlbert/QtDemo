#ifndef SWITCHBUTTON_H
#define SWITCHBUTTON_H

#include <QWidget>
#include <QPropertyAnimation>

class SwitchButton : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double position READ position WRITE setPosition)

public:
    explicit SwitchButton(QWidget *parent = nullptr);

    bool isChecked() const { return m_checked; }
    void setChecked(bool checked);

    QSize sizeHint() const override { return {56, 28}; }
    QSize minimumSizeHint() const override { return {48, 24}; }

signals:
    void toggled(bool checked);

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;

private:
    double position() const { return m_pos; }
    void setPosition(double p) { m_pos = p; update(); }

    bool   m_checked = false;
    double m_pos     = 0.0;
    QPropertyAnimation *m_anim = nullptr;
};

#endif // SWITCHBUTTON_H
