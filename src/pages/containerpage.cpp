#include "containerpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QTabWidget>
#include <QToolBox>
#include <QStackedWidget>
#include <QSplitter>
#include <QScrollArea>
#include <QPushButton>
#include <QFrame>
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QTextEdit>

ContainerPage::ContainerPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void ContainerPage::setupUi()
{
    auto *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(24, 16, 24, 16);

    auto *title = new QLabel(QString("容器控件 Containers"));
    title->setProperty("class", "pageTitle");
    auto *subtitle = new QLabel(QString("QGroupBox、QTabWidget、QToolBox、QSplitter、QMdiArea 等"));
    subtitle->setProperty("class", "pageSubtitle");
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    // --- QTabWidget ---
    auto *grpTab = new QGroupBox(QString("QTabWidget 标签页"));
    auto *tabLayout = new QVBoxLayout(grpTab);

    auto *tabWidget = new QTabWidget;
    for (int i = 1; i <= 4; ++i) {
        auto *page = new QWidget;
        auto *pl = new QVBoxLayout(page);
        pl->addWidget(new QLabel(QString("标签页 %1 的内容区域").arg(i)));
        pl->addStretch();
        tabWidget->addTab(page, QString("标签 %1").arg(i));
    }
    tabWidget->setTabsClosable(true);
    tabWidget->setMovable(true);
    tabWidget->setMaximumHeight(150);
    tabLayout->addWidget(tabWidget);

    mainLayout->addWidget(grpTab);

    // --- QToolBox ---
    auto *grpToolBox = new QGroupBox(QString("QToolBox 工具箱"));
    auto *toolBoxLayout = new QVBoxLayout(grpToolBox);

    auto *toolBox = new QToolBox;
    toolBox->setMaximumHeight(200);

    auto *tbPage1 = new QWidget;
    auto *tb1Layout = new QVBoxLayout(tbPage1);
    tb1Layout->addWidget(new QLabel(QString("通用设置项目内容...")));
    tb1Layout->addStretch();
    toolBox->addItem(tbPage1, QString("通用设置"));

    auto *tbPage2 = new QWidget;
    auto *tb2Layout = new QVBoxLayout(tbPage2);
    tb2Layout->addWidget(new QLabel(QString("高级设置项目内容...")));
    tb2Layout->addStretch();
    toolBox->addItem(tbPage2, QString("高级设置"));

    auto *tbPage3 = new QWidget;
    auto *tb3Layout = new QVBoxLayout(tbPage3);
    tb3Layout->addWidget(new QLabel(QString("关于信息...")));
    tb3Layout->addStretch();
    toolBox->addItem(tbPage3, QString("关于"));

    toolBoxLayout->addWidget(toolBox);
    mainLayout->addWidget(grpToolBox);

    // --- QSplitter ---
    auto *grpSplit = new QGroupBox(QString("QSplitter 分割器"));
    auto *splitLayout = new QVBoxLayout(grpSplit);

    auto *splitter = new QSplitter(Qt::Horizontal);
    splitter->setMaximumHeight(120);

    auto *leftWidget = new QFrame;
    leftWidget->setStyleSheet("background-color: #313244; border-radius: 6px;");
    auto *ll = new QVBoxLayout(leftWidget);
    ll->addWidget(new QLabel(QString("左面板")));

    auto *midWidget = new QFrame;
    midWidget->setStyleSheet("background-color: #45475a; border-radius: 6px;");
    auto *ml = new QVBoxLayout(midWidget);
    ml->addWidget(new QLabel(QString("中间面板")));

    auto *rightWidget = new QFrame;
    rightWidget->setStyleSheet("background-color: #313244; border-radius: 6px;");
    auto *rl = new QVBoxLayout(rightWidget);
    rl->addWidget(new QLabel(QString("右面板")));

    splitter->addWidget(leftWidget);
    splitter->addWidget(midWidget);
    splitter->addWidget(rightWidget);

    splitLayout->addWidget(new QLabel(QString("拖动分割线调整面板大小：")));
    splitLayout->addWidget(splitter);
    mainLayout->addWidget(grpSplit);

    // --- QMdiArea ---
    auto *grpMdi = new QGroupBox(QString("QMdiArea 多文档区域"));
    auto *mdiLayout = new QVBoxLayout(grpMdi);

    auto *mdiArea = new QMdiArea;
    mdiArea->setMaximumHeight(250);

    for (int i = 1; i <= 3; ++i) {
        auto *subWindow = new QMdiSubWindow;
        auto *editor = new QTextEdit;
        editor->setPlaceholderText(QString("子窗口 %1 编辑区").arg(i));
        subWindow->setWidget(editor);
        subWindow->setWindowTitle(QString("文档 %1").arg(i));
        mdiArea->addSubWindow(subWindow);
        subWindow->resize(250, 160);
    }

    mdiArea->cascadeSubWindows();
    mdiLayout->addWidget(mdiArea);
    mainLayout->addWidget(grpMdi);

    // --- QGroupBox 变体 ---
    auto *grpVariants = new QGroupBox(QString("QGroupBox 变体"));
    auto *varLayout = new QHBoxLayout(grpVariants);

    auto *grpCheckable = new QGroupBox(QString("可勾选分组"));
    grpCheckable->setCheckable(true);
    grpCheckable->setChecked(true);
    auto *gcl = new QVBoxLayout(grpCheckable);
    gcl->addWidget(new QLabel(QString("取消勾选可隐藏内容")));

    auto *grpFlat = new QGroupBox(QString("扁平分组"));
    grpFlat->setFlat(true);
    auto *gfl = new QVBoxLayout(grpFlat);
    gfl->addWidget(new QLabel(QString("Flat 样式分组框")));

    varLayout->addWidget(grpCheckable);
    varLayout->addWidget(grpFlat);
    mainLayout->addWidget(grpVariants);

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
