#include "dialogpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QColorDialog>
#include <QFontDialog>
#include <QProgressDialog>
#include <QErrorMessage>
#include <QTimer>

DialogPage::DialogPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void DialogPage::setupUi()
{
    auto *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(24, 16, 24, 16);

    auto *title = new QLabel(QString("对话框 Dialogs"));
    title->setProperty("class", "pageTitle");
    auto *subtitle = new QLabel(QString("QMessageBox、QInputDialog、QFileDialog、QColorDialog、QFontDialog 等"));
    subtitle->setProperty("class", "pageSubtitle");
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    auto *resultLabel = new QLabel(QString("操作结果将显示在这里..."));
    resultLabel->setStyleSheet("color: #a6e3a1; padding: 12px; background-color: #313244; border-radius: 8px;");
    resultLabel->setWordWrap(true);
    resultLabel->setMinimumHeight(50);

    // --- QMessageBox ---
    auto *grpMsg = new QGroupBox(QString("QMessageBox 消息框"));
    auto *msgLayout = new QGridLayout(grpMsg);

    auto *btnInfo = new QPushButton(QString("信息提示"));
    btnInfo->setObjectName("primaryBtn");
    connect(btnInfo, &QPushButton::clicked, [this, resultLabel]() {
        QMessageBox::information(this, QString("信息"),
                                 QString("这是一条信息提示对话框。"));
        resultLabel->setText(QString("显示了信息提示对话框"));
    });

    auto *btnWarn = new QPushButton(QString("警告提示"));
    btnWarn->setObjectName("warningBtn");
    connect(btnWarn, &QPushButton::clicked, [this, resultLabel]() {
        QMessageBox::warning(this, QString("警告"),
                             QString("这是一条警告提示对话框！"));
        resultLabel->setText(QString("显示了警告提示对话框"));
    });

    auto *btnError = new QPushButton(QString("错误提示"));
    btnError->setObjectName("dangerBtn");
    connect(btnError, &QPushButton::clicked, [this, resultLabel]() {
        QMessageBox::critical(this, QString("错误"),
                              QString("这是一条错误提示对话框！"));
        resultLabel->setText(QString("显示了错误提示对话框"));
    });

    auto *btnQuestion = new QPushButton(QString("确认对话框"));
    connect(btnQuestion, &QPushButton::clicked, [this, resultLabel]() {
        auto ret = QMessageBox::question(this, QString("确认"),
                                         QString("你确定要执行此操作吗？"),
                                         QMessageBox::Yes | QMessageBox::No);
        resultLabel->setText(ret == QMessageBox::Yes
                             ? QString("用户选择了「是」")
                             : QString("用户选择了「否」"));
    });

    auto *btnAbout = new QPushButton(QString("关于 Qt"));
    connect(btnAbout, &QPushButton::clicked, [this]() {
        QMessageBox::aboutQt(this, QString("关于 Qt"));
    });

    msgLayout->addWidget(btnInfo, 0, 0);
    msgLayout->addWidget(btnWarn, 0, 1);
    msgLayout->addWidget(btnError, 0, 2);
    msgLayout->addWidget(btnQuestion, 0, 3);
    msgLayout->addWidget(btnAbout, 0, 4);

    mainLayout->addWidget(grpMsg);

    // --- QInputDialog ---
    auto *grpInput = new QGroupBox(QString("QInputDialog 输入对话框"));
    auto *inputLayout = new QHBoxLayout(grpInput);

    auto *btnText = new QPushButton(QString("文本输入"));
    connect(btnText, &QPushButton::clicked, [this, resultLabel]() {
        bool ok;
        QString text = QInputDialog::getText(this, QString("文本输入"),
                                             QString("请输入你的名字:"),
                                             QLineEdit::Normal, QString(), &ok);
        if (ok && !text.isEmpty())
            resultLabel->setText(QString("输入的文本: %1").arg(text));
    });

    auto *btnInt = new QPushButton(QString("整数输入"));
    connect(btnInt, &QPushButton::clicked, [this, resultLabel]() {
        bool ok;
        int val = QInputDialog::getInt(this, QString("整数输入"),
                                       QString("请输入年龄:"),
                                       25, 0, 150, 1, &ok);
        if (ok)
            resultLabel->setText(QString("输入的整数: %1").arg(val));
    });

    auto *btnDouble = new QPushButton(QString("浮点输入"));
    connect(btnDouble, &QPushButton::clicked, [this, resultLabel]() {
        bool ok;
        double val = QInputDialog::getDouble(this, QString("浮点输入"),
                                             QString("请输入金额:"),
                                             99.9, 0, 99999, 2, &ok);
        if (ok)
            resultLabel->setText(QString("输入的浮点数: %1").arg(val));
    });

    auto *btnItem = new QPushButton(QString("列表选择"));
    connect(btnItem, &QPushButton::clicked, [this, resultLabel]() {
        QStringList items = {QString("春"), QString("夏"),
                             QString("秋"), QString("冬")};
        bool ok;
        QString item = QInputDialog::getItem(this, QString("列表选择"),
                                             QString("选择季节:"),
                                             items, 0, false, &ok);
        if (ok)
            resultLabel->setText(QString("选择了: %1").arg(item));
    });

    inputLayout->addWidget(btnText);
    inputLayout->addWidget(btnInt);
    inputLayout->addWidget(btnDouble);
    inputLayout->addWidget(btnItem);

    mainLayout->addWidget(grpInput);

    // --- File / Color / Font ---
    auto *grpFile = new QGroupBox(QString("文件/颜色/字体 对话框"));
    auto *fileLayout = new QHBoxLayout(grpFile);

    auto *btnOpenFile = new QPushButton(QString("打开文件"));
    connect(btnOpenFile, &QPushButton::clicked, [this, resultLabel]() {
        QString file = QFileDialog::getOpenFileName(this, QString("打开文件"));
        if (!file.isEmpty())
            resultLabel->setText(QString("选择了文件: %1").arg(file));
    });

    auto *btnSaveFile = new QPushButton(QString("保存文件"));
    connect(btnSaveFile, &QPushButton::clicked, [this, resultLabel]() {
        QString file = QFileDialog::getSaveFileName(this, QString("保存文件"));
        if (!file.isEmpty())
            resultLabel->setText(QString("保存路径: %1").arg(file));
    });

    auto *btnDir = new QPushButton(QString("选择目录"));
    connect(btnDir, &QPushButton::clicked, [this, resultLabel]() {
        QString dir = QFileDialog::getExistingDirectory(this, QString("选择目录"));
        if (!dir.isEmpty())
            resultLabel->setText(QString("选择了目录: %1").arg(dir));
    });

    auto *btnColor = new QPushButton(QString("选择颜色"));
    connect(btnColor, &QPushButton::clicked, [this, resultLabel]() {
        QColor color = QColorDialog::getColor(Qt::blue, this, QString("选择颜色"));
        if (color.isValid())
            resultLabel->setText(QString("选择了颜色: %1").arg(color.name()));
    });

    auto *btnFont = new QPushButton(QString("选择字体"));
    connect(btnFont, &QPushButton::clicked, [this, resultLabel]() {
        bool ok;
        QFont font = QFontDialog::getFont(&ok, this->font(), this, QString("选择字体"));
        if (ok)
            resultLabel->setText(QString("选择了字体: %1 %2pt").arg(font.family()).arg(font.pointSize()));
    });

    fileLayout->addWidget(btnOpenFile);
    fileLayout->addWidget(btnSaveFile);
    fileLayout->addWidget(btnDir);
    fileLayout->addWidget(btnColor);
    fileLayout->addWidget(btnFont);

    mainLayout->addWidget(grpFile);

    // --- QProgressDialog ---
    auto *grpProgress = new QGroupBox(QString("QProgressDialog 进度对话框"));
    auto *progLayout = new QHBoxLayout(grpProgress);

    auto *btnProgress = new QPushButton(QString("启动进度对话框"));
    btnProgress->setObjectName("primaryBtn");
    connect(btnProgress, &QPushButton::clicked, [this, resultLabel]() {
        auto *dlg = new QProgressDialog(QString("正在处理..."),
                                        QString("取消"), 0, 100, this);
        dlg->setWindowModality(Qt::WindowModal);
        dlg->setMinimumDuration(0);
        dlg->setValue(0);

        auto *timer = new QTimer(dlg);
        connect(timer, &QTimer::timeout, [dlg, resultLabel]() {
            if (dlg->wasCanceled()) {
                resultLabel->setText(QString("进度对话框被取消"));
                dlg->deleteLater();
                return;
            }
            int v = dlg->value() + 2;
            if (v > 100) {
                resultLabel->setText(QString("进度对话框完成 100%"));
                dlg->deleteLater();
                return;
            }
            dlg->setValue(v);
        });
        timer->start(50);
    });

    progLayout->addWidget(btnProgress);
    progLayout->addStretch();
    mainLayout->addWidget(grpProgress);

    // --- 结果显示 ---
    auto *grpResult = new QGroupBox(QString("操作结果"));
    auto *resLayout = new QVBoxLayout(grpResult);
    resLayout->addWidget(resultLabel);
    mainLayout->addWidget(grpResult);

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
