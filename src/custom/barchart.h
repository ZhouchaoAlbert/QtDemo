#ifndef BARCHART_H
#define BARCHART_H

#include <QWidget>
#include <QVector>

struct BarData {
    QString label;
    double  value;
    QColor  color;
};

class BarChart : public QWidget
{
    Q_OBJECT
public:
    explicit BarChart(QWidget *parent = nullptr);

    void setData(const QVector<BarData> &data);
    void setTitle(const QString &title) { m_title = title; update(); }

    QSize sizeHint() const override { return {400, 220}; }
    QSize minimumSizeHint() const override { return {200, 140}; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QVector<BarData> m_data;
    QString m_title;
};

#endif // BARCHART_H
