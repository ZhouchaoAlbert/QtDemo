#include "itemviewpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QListWidget>
#include <QTreeWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QScrollArea>

ItemViewPage::ItemViewPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void ItemViewPage::setupUi()
{
    auto *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(24, 16, 24, 16);

    auto *title = new QLabel(QString("列表/树/表格 Item Views"));
    title->setProperty("class", "pageTitle");
    auto *subtitle = new QLabel(QString("QListWidget、QTreeWidget、QTableWidget 等"));
    subtitle->setProperty("class", "pageSubtitle");
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    auto *topRow = new QHBoxLayout;

    // --- QListWidget ---
    auto *grpList = new QGroupBox(QString("QListWidget 列表"));
    auto *listLayout = new QVBoxLayout(grpList);

    auto *listWidget = new QListWidget;
    listWidget->setAlternatingRowColors(true);
    QStringList cities = {
        QString("北京"), QString("上海"), QString("广州"),
        QString("深圳"), QString("杭州"), QString("成都"),
        QString("武汉"), QString("南京"), QString("重庆"),
        QString("天津")
    };
    listWidget->addItems(cities);
    listWidget->setMaximumHeight(220);
    listWidget->setDragDropMode(QAbstractItemView::InternalMove);
    listLayout->addWidget(new QLabel(QString("支持拖拽排序：")));
    listLayout->addWidget(listWidget);

    topRow->addWidget(grpList);

    // --- QTreeWidget ---
    auto *grpTree = new QGroupBox(QString("QTreeWidget 树"));
    auto *treeLayout = new QVBoxLayout(grpTree);

    auto *treeWidget = new QTreeWidget;
    treeWidget->setHeaderLabels({QString("名称"), QString("类型")});
    treeWidget->setAlternatingRowColors(true);
    treeWidget->setMaximumHeight(220);

    auto *root1 = new QTreeWidgetItem(treeWidget, {QString("src"), QString("文件夹")});
    new QTreeWidgetItem(root1, {QString("main.cpp"), QString("C++ 源文件")});
    new QTreeWidgetItem(root1, {QString("mainwindow.h"), QString("头文件")});
    auto *pages = new QTreeWidgetItem(root1, {QString("pages"), QString("文件夹")});
    new QTreeWidgetItem(pages, {QString("buttonpage.cpp"), QString("C++ 源文件")});
    new QTreeWidgetItem(pages, {QString("inputpage.cpp"), QString("C++ 源文件")});

    auto *root2 = new QTreeWidgetItem(treeWidget, {QString("resources"), QString("文件夹")});
    new QTreeWidgetItem(root2, {QString("style.qss"), QString("样式表")});
    new QTreeWidgetItem(root2, {QString("resources.qrc"), QString("资源文件")});

    treeWidget->expandAll();
    treeWidget->header()->setStretchLastSection(true);
    treeLayout->addWidget(treeWidget);

    topRow->addWidget(grpTree);
    mainLayout->addLayout(topRow);

    // --- QTableWidget ---
    auto *grpTable = new QGroupBox(QString("QTableWidget 表格"));
    auto *tableLayout = new QVBoxLayout(grpTable);

    auto *tableWidget = new QTableWidget(8, 5);
    tableWidget->setHorizontalHeaderLabels({
        QString("姓名"), QString("年龄"),
        QString("城市"), QString("职业"),
        QString("评分")
    });
    tableWidget->setAlternatingRowColors(true);
    tableWidget->horizontalHeader()->setStretchLastSection(true);
    tableWidget->setMaximumHeight(280);

    struct RowData { QString name, age, city, job, score; };
    RowData data[] = {
        {QString("张三"), "28", QString("北京"), QString("工程师"), "95"},
        {QString("李四"), "32", QString("上海"), QString("设计师"), "88"},
        {QString("王五"), "25", QString("广州"), QString("产品经理"), "92"},
        {QString("赵六"), "30", QString("深圳"), QString("架构师"), "97"},
        {QString("钱七"), "27", QString("杭州"), QString("测试工程师"), "85"},
        {QString("孙八"), "35", QString("成都"), QString("数据分析师"), "90"},
        {QString("周九"), "29", QString("武汉"), QString("前端开发"), "87"},
        {QString("吴十"), "31", QString("南京"), QString("后端开发"), "93"},
    };

    for (int r = 0; r < 8; ++r) {
        tableWidget->setItem(r, 0, new QTableWidgetItem(data[r].name));
        tableWidget->setItem(r, 1, new QTableWidgetItem(data[r].age));
        tableWidget->setItem(r, 2, new QTableWidgetItem(data[r].city));
        tableWidget->setItem(r, 3, new QTableWidgetItem(data[r].job));
        tableWidget->setItem(r, 4, new QTableWidgetItem(data[r].score));
    }

    tableLayout->addWidget(tableWidget);
    mainLayout->addWidget(grpTable);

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
