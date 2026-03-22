#include "buttonpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QToolButton>
#include <QRadioButton>
#include <QCheckBox>
#include <QCommandLinkButton>
#include <QButtonGroup>
#include <QLabel>
#include <QMenu>
#include <QScrollArea>

ButtonPage::ButtonPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void ButtonPage::setupUi()
{
    auto *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(24, 16, 24, 16);

    auto *title = new QLabel(QString("按钮控件 Buttons"));
    title->setProperty("class", "pageTitle");
    auto *subtitle = new QLabel(QString("展示 QPushButton、QToolButton、QRadioButton、QCheckBox、QCommandLinkButton 等"));
    subtitle->setProperty("class", "pageSubtitle");
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    // --- QPushButton ---
    auto *grpPush = new QGroupBox(QString("QPushButton 普通按钮"));
    auto *pushLayout = new QGridLayout(grpPush);

    auto *btn1 = new QPushButton(QString("默认按钮"));
    auto *btn2 = new QPushButton(QString("主要按钮"));
    btn2->setObjectName("primaryBtn");
    auto *btn3 = new QPushButton(QString("成功按钮"));
    btn3->setObjectName("successBtn");
    auto *btn4 = new QPushButton(QString("危险按钮"));
    btn4->setObjectName("dangerBtn");
    auto *btn5 = new QPushButton(QString("警告按钮"));
    btn5->setObjectName("warningBtn");
    auto *btn6 = new QPushButton(QString("禁用按钮"));
    btn6->setEnabled(false);
    auto *btn7 = new QPushButton(QString("扁平按钮"));
    btn7->setFlat(true);

    auto *btnMenu = new QPushButton(QString("菜单按钮 ▾"));
    auto *menu = new QMenu(btnMenu);
    menu->addAction(QString("选项 A"));
    menu->addAction(QString("选项 B"));
    menu->addAction(QString("选项 C"));
    btnMenu->setMenu(menu);

    auto *btnCheckable = new QPushButton(QString("可切换按钮"));
    btnCheckable->setCheckable(true);

    pushLayout->addWidget(btn1, 0, 0);
    pushLayout->addWidget(btn2, 0, 1);
    pushLayout->addWidget(btn3, 0, 2);
    pushLayout->addWidget(btn4, 0, 3);
    pushLayout->addWidget(btn5, 1, 0);
    pushLayout->addWidget(btn6, 1, 1);
    pushLayout->addWidget(btn7, 1, 2);
    pushLayout->addWidget(btnMenu, 1, 3);
    pushLayout->addWidget(btnCheckable, 2, 0);

    mainLayout->addWidget(grpPush);

    // --- QToolButton ---
    auto *grpTool = new QGroupBox(QString("QToolButton 工具按钮"));
    auto *toolLayout = new QHBoxLayout(grpTool);

    auto *tb1 = new QToolButton;
    tb1->setText(QString("工具A"));
    tb1->setCheckable(true);
    auto *tb2 = new QToolButton;
    tb2->setText(QString("工具B"));
    tb2->setCheckable(true);
    auto *tb3 = new QToolButton;
    tb3->setText(QString("工具C"));
    tb3->setCheckable(true);
    tb3->setChecked(true);

    auto *tb4 = new QToolButton;
    tb4->setText(QString("弹出菜单 ▾"));
    tb4->setPopupMode(QToolButton::InstantPopup);
    auto *toolMenu = new QMenu(tb4);
    toolMenu->addAction(QString("动作 1"));
    toolMenu->addAction(QString("动作 2"));
    tb4->setMenu(toolMenu);

    toolLayout->addWidget(tb1);
    toolLayout->addWidget(tb2);
    toolLayout->addWidget(tb3);
    toolLayout->addWidget(tb4);
    toolLayout->addStretch();

    mainLayout->addWidget(grpTool);

    // --- QRadioButton ---
    auto *grpRadio = new QGroupBox(QString("QRadioButton 单选按钮"));
    auto *radioLayout = new QHBoxLayout(grpRadio);

    auto *rb1 = new QRadioButton(QString("选项 A"));
    auto *rb2 = new QRadioButton(QString("选项 B"));
    auto *rb3 = new QRadioButton(QString("选项 C"));
    rb1->setChecked(true);
    auto *rb4 = new QRadioButton(QString("禁用项"));
    rb4->setEnabled(false);

    radioLayout->addWidget(rb1);
    radioLayout->addWidget(rb2);
    radioLayout->addWidget(rb3);
    radioLayout->addWidget(rb4);
    radioLayout->addStretch();

    mainLayout->addWidget(grpRadio);

    // --- QCheckBox ---
    auto *grpCheck = new QGroupBox(QString("QCheckBox 复选框"));
    auto *checkLayout = new QHBoxLayout(grpCheck);

    auto *cb1 = new QCheckBox(QString("苹果"));
    cb1->setChecked(true);
    auto *cb2 = new QCheckBox(QString("香蕉"));
    auto *cb3 = new QCheckBox(QString("橙子"));
    auto *cb4 = new QCheckBox(QString("三态"));
    cb4->setTristate(true);
    cb4->setCheckState(Qt::PartiallyChecked);
    auto *cb5 = new QCheckBox(QString("禁用"));
    cb5->setEnabled(false);

    checkLayout->addWidget(cb1);
    checkLayout->addWidget(cb2);
    checkLayout->addWidget(cb3);
    checkLayout->addWidget(cb4);
    checkLayout->addWidget(cb5);
    checkLayout->addStretch();

    mainLayout->addWidget(grpCheck);

    // --- QCommandLinkButton ---
    auto *grpCmd = new QGroupBox(QString("QCommandLinkButton 命令链接按钮"));
    auto *cmdLayout = new QVBoxLayout(grpCmd);

    auto *cmd1 = new QCommandLinkButton(
        QString("打开项目"),
        QString("浏览并选择一个已有项目文件夹"));
    auto *cmd2 = new QCommandLinkButton(
        QString("创建新项目"),
        QString("使用向导创建一个全新的项目"));

    cmdLayout->addWidget(cmd1);
    cmdLayout->addWidget(cmd2);

    mainLayout->addWidget(grpCmd);
    mainLayout->addStretch();

    auto *scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    auto *container = new QWidget;
    container->setLayout(mainLayout);
    scrollArea->setWidget(container);

    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(scrollArea);
}
