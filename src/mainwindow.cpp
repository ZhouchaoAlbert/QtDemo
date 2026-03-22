#include "mainwindow.h"
#include "buttonpage.h"
#include "inputpage.h"
#include "displaypage.h"
#include "containerpage.h"
#include "itemviewpage.h"
#include "dialogpage.h"
#include "customwidgetpage.h"
#include "customwidgetpage2.h"

#include <QSplitter>
#include <QLabel>
#include <QVBoxLayout>
#include <QApplication>
#include<QString>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QString("Qt 5.15 控件大全 Demo"));
    resize(1280, 800);
    setupUi();
    createPages();
}

void MainWindow::setupUi()
{
    m_navList = new QListWidget;
    m_navList->setObjectName("navList");
    m_navList->setFixedWidth(200);
    m_navList->setIconSize(QSize(20, 20));

    m_stack = new QStackedWidget;
    m_stack->setObjectName("contentStack");

    auto *splitter = new QSplitter(Qt::Horizontal);
    splitter->setChildrenCollapsible(false);
    splitter->addWidget(m_navList);
    splitter->addWidget(m_stack);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);

    setCentralWidget(splitter);

    connect(m_navList, &QListWidget::currentRowChanged,
            m_stack,   &QStackedWidget::setCurrentIndex);
}

void MainWindow::createPages()
{
    addPage(QString("按钮控件"),       new ButtonPage);
    addPage(QString("输入控件"),       new InputPage);
    addPage(QString("显示控件"),       new DisplayPage);
    addPage(QString("容器控件"),       new ContainerPage);
    addPage(QString("列表/树/表格"),   new ItemViewPage);
    addPage(QString("对话框"),         new DialogPage);
    addPage(QString("自绘控件 (一)"),  new CustomWidgetPage);
    addPage(QString("自绘控件 (二)"),  new CustomWidgetPage2);

    m_navList->setCurrentRow(0);
}

void MainWindow::addPage(const QString &title, QWidget *page)
{
    m_navList->addItem(title);
    m_stack->addWidget(page);
}
