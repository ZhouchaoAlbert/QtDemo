#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QStackedWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void setupUi();
    void createPages();
    void addPage(const QString &title, QWidget *page);

    QListWidget  *m_navList    = nullptr;
    QStackedWidget *m_stack    = nullptr;
};

#endif // MAINWINDOW_H
