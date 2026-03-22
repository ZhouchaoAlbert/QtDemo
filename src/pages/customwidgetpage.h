#ifndef CUSTOMWIDGETPAGE_H
#define CUSTOMWIDGETPAGE_H

#include <QWidget>

class CustomWidgetPage : public QWidget
{
    Q_OBJECT
public:
    explicit CustomWidgetPage(QWidget *parent = nullptr);

private:
    void setupUi();
};

#endif // CUSTOMWIDGETPAGE_H
