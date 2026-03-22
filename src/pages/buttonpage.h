#ifndef BUTTONPAGE_H
#define BUTTONPAGE_H

#include <QWidget>

class ButtonPage : public QWidget
{
    Q_OBJECT
public:
    explicit ButtonPage(QWidget *parent = nullptr);

private:
    void setupUi();
};

#endif // BUTTONPAGE_H
