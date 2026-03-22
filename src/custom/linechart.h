#ifndef LINECHART_H
#define LINECHART_H

#include <QWidget>
#include <QVector>
#include <QTimer>

class LineChart : public QWidget
{
    Q_OBJECT
public:
    explicit LineChart(QWidget *parent = nullptr);

    void addPoint(double value);
    void setColor(const QColor &c) { m_color = c; }
    void setMaxPoints(int n) { m_maxPoints = n; }
    void setTitle(const QString &t) { m_title = t; }
    void setAutoScroll(bool on);

    QSize sizeHint() const override { return {400, 180}; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QVector<double> m_points;
    QColor m_color{137, 180, 250};
    int m_maxPoints = 60;
    QString m_title;
    QTimer m_timer;
    bool m_autoScroll = false;
};

#endif // LINECHART_H
