#ifndef CONTAINERPAGE_H
#define CONTAINERPAGE_H

#include <QWidget>

class ContainerPage : public QWidget
{
    Q_OBJECT
public:
    explicit ContainerPage(QWidget *parent = nullptr);

private:
    void setupUi();
};

#endif // CONTAINERPAGE_H
