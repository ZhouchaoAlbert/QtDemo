#ifndef INPUTPAGE_H
#define INPUTPAGE_H

#include <QWidget>

class InputPage : public QWidget
{
    Q_OBJECT
public:
    explicit InputPage(QWidget *parent = nullptr);

private:
    void setupUi();
};

#endif // INPUTPAGE_H
