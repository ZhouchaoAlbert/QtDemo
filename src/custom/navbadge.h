#ifndef NAVBADGE_H
#define NAVBADGE_H

#include <QWidget>

class NavBadge : public QWidget
{
    Q_OBJECT
public:
    explicit NavBadge(QWidget *parent = nullptr);

    void setValue(int val);
    void setColor(const QColor &c) { m_color = c; update(); }

    QSize sizeHint() const override { return {24, 24}; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    int m_value = 0;
    QColor m_color{243, 139, 168};
};

#endif // NAVBADGE_H
