#ifndef LOADINGSPINNER_H
#define LOADINGSPINNER_H

#include <QWidget>
#include <QTimer>

class LoadingSpinner : public QWidget
{
    Q_OBJECT
public:
    explicit LoadingSpinner(QWidget *parent = nullptr);

    void setColor(const QColor &c) { m_color = c; }
    void setDotCount(int n) { m_dotCount = n; }

    QSize sizeHint() const override { return {48, 48}; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QColor m_color{137, 180, 250};
    int    m_dotCount = 8;
    int    m_angle    = 0;
    QTimer m_timer;
};

#endif // LOADINGSPINNER_H
