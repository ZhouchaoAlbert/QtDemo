#ifndef ITEMVIEWPAGE_H
#define ITEMVIEWPAGE_H

#include <QWidget>

class ItemViewPage : public QWidget
{
    Q_OBJECT
public:
    explicit ItemViewPage(QWidget *parent = nullptr);

private:
    void setupUi();
};

#endif // ITEMVIEWPAGE_H
