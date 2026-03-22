#ifndef DISPLAYPAGE_H
#define DISPLAYPAGE_H

#include <QWidget>

class DisplayPage : public QWidget
{
    Q_OBJECT
public:
    explicit DisplayPage(QWidget *parent = nullptr);

private:
    void setupUi();
};

#endif // DISPLAYPAGE_H
