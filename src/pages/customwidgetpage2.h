#ifndef CUSTOMWIDGETPAGE2_H
#define CUSTOMWIDGETPAGE2_H

#include <QWidget>

class CustomWidgetPage2 : public QWidget
{
    Q_OBJECT
public:
    explicit CustomWidgetPage2(QWidget *parent = nullptr);

private:
    void setupUi();
};

#endif // CUSTOMWIDGETPAGE2_H
