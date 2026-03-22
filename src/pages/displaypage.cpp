#include "displaypage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QProgressBar>
#include <QLCDNumber>
#include <QCalendarWidget>
#include <QScrollArea>
#include <QTextBrowser>
#include <QTimer>
#include <QFrame>

DisplayPage::DisplayPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void DisplayPage::setupUi()
{
    auto *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(24, 16, 24, 16);

    auto *title = new QLabel(QString("显示控件 Display Widgets"));
    title->setProperty("class", "pageTitle");
    auto *subtitle = new QLabel(QString("QLabel、QProgressBar、QLCDNumber、QCalendarWidget、QTextBrowser 等"));
    subtitle->setProperty("class", "pageSubtitle");
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    // --- QLabel ---
    auto *grpLabel = new QGroupBox(QString("QLabel 标签"));
    auto *labelLayout = new QGridLayout(grpLabel);

    auto *lb1 = new QLabel(QString("普通文本标签"));
    auto *lb2 = new QLabel(QString("<b>粗体</b> <i>斜体</i> <u>下划线</u> <font color='#89b4fa'>彩色</font>"));
    lb2->setTextFormat(Qt::RichText);
    auto *lb3 = new QLabel(QString("<a href='https://www.qt.io'>Qt 官网链接</a>"));
    lb3->setOpenExternalLinks(true);
    auto *lb4 = new QLabel(QString("这是一段很长的文字，用来展示自动换行效果。"
                                          "QLabel 可以通过 setWordWrap(true) 启用自动换行。"
                                          "这样就不会超出控件的边界了。"));
    lb4->setWordWrap(true);

    auto *lbPixmap = new QLabel;
    lbPixmap->setFixedSize(80, 80);
    lbPixmap->setStyleSheet("background-color: #313244; border-radius: 8px;");
    lbPixmap->setAlignment(Qt::AlignCenter);
    lbPixmap->setText(QString("图片"));

    labelLayout->addWidget(lb1, 0, 0);
    labelLayout->addWidget(lb2, 0, 1);
    labelLayout->addWidget(lb3, 1, 0);
    labelLayout->addWidget(lb4, 2, 0, 1, 2);
    labelLayout->addWidget(lbPixmap, 0, 2, 2, 1);

    mainLayout->addWidget(grpLabel);

    // --- QProgressBar ---
    auto *grpProg = new QGroupBox(QString("QProgressBar 进度条"));
    auto *progLayout = new QVBoxLayout(grpProg);

    auto *pb1 = new QProgressBar;
    pb1->setRange(0, 100);
    pb1->setValue(75);
    auto *pb2 = new QProgressBar;
    pb2->setRange(0, 100);
    pb2->setValue(45);
    pb2->setTextVisible(false);
    auto *pb3 = new QProgressBar;
    pb3->setRange(0, 0); // indeterminate
    auto *pb4 = new QProgressBar;
    pb4->setRange(0, 100);
    pb4->setValue(0);
    pb4->setFormat(QString("下载中... %p%"));

    auto *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, [pb4]() {
        int val = pb4->value() + 1;
        if (val > 100) val = 0;
        pb4->setValue(val);
    });
    timer->start(80);

    progLayout->addWidget(new QLabel(QString("75% 进度：")));
    progLayout->addWidget(pb1);
    progLayout->addWidget(new QLabel(QString("无文本进度条：")));
    progLayout->addWidget(pb2);
    progLayout->addWidget(new QLabel(QString("不确定进度（忙碌模式）：")));
    progLayout->addWidget(pb3);
    progLayout->addWidget(new QLabel(QString("动画进度条：")));
    progLayout->addWidget(pb4);

    mainLayout->addWidget(grpProg);

    // --- QLCDNumber ---
    auto *grpLcd = new QGroupBox(QString("QLCDNumber 液晶显示"));
    auto *lcdLayout = new QHBoxLayout(grpLcd);

    auto *lcd1 = new QLCDNumber(8);
    lcd1->setSegmentStyle(QLCDNumber::Flat);
    lcd1->setFixedSize(200, 60);

    auto *lcdTimer = new QTimer(this);
    connect(lcdTimer, &QTimer::timeout, [lcd1]() {
        lcd1->display(QTime::currentTime().toString("hh:mm:ss"));
    });
    lcdTimer->start(1000);
    lcd1->display(QTime::currentTime().toString("hh:mm:ss"));

    auto *lcd2 = new QLCDNumber(5);
    lcd2->setSegmentStyle(QLCDNumber::Filled);
    lcd2->setFixedSize(120, 60);
    lcd2->display(42.5);

    lcdLayout->addWidget(lcd1);
    lcdLayout->addWidget(lcd2);
    lcdLayout->addStretch();

    mainLayout->addWidget(grpLcd);

    // --- QFrame 分隔线 ---
    auto *grpFrame = new QGroupBox(QString("QFrame 分隔线"));
    auto *frameLayout = new QVBoxLayout(grpFrame);

    auto *hLine = new QFrame;
    hLine->setFrameShape(QFrame::HLine);
    hLine->setFrameShadow(QFrame::Sunken);
    frameLayout->addWidget(new QLabel(QString("水平分隔线 (HLine)：")));
    frameLayout->addWidget(hLine);

    auto *boxFrame = new QFrame;
    boxFrame->setFrameStyle(QFrame::Box | QFrame::Raised);
    boxFrame->setLineWidth(2);
    boxFrame->setFixedHeight(60);
    auto *boxLabel = new QLabel(QString("Box 边框样式"), boxFrame);
    boxLabel->setAlignment(Qt::AlignCenter);
    auto *bfl = new QVBoxLayout(boxFrame);
    bfl->addWidget(boxLabel);
    frameLayout->addWidget(boxFrame);

    mainLayout->addWidget(grpFrame);

    // --- QCalendarWidget ---
    auto *grpCal = new QGroupBox(QString("QCalendarWidget 日历"));
    auto *calLayout = new QHBoxLayout(grpCal);
    auto *cal = new QCalendarWidget;
    cal->setMaximumSize(400, 250);
    calLayout->addWidget(cal);
    calLayout->addStretch();
    mainLayout->addWidget(grpCal);

    // --- QTextBrowser ---
    auto *grpBrowser = new QGroupBox(QString("QTextBrowser 富文本浏览"));
    auto *browserLayout = new QVBoxLayout(grpBrowser);
    auto *browser = new QTextBrowser;
    browser->setMaximumHeight(120);
    browser->setHtml(QString(
        "<h3 style='color:#89b4fa;'>Qt 控件演示</h3>"
        "<p>这是一个 <b>QTextBrowser</b> 控件，支持 HTML 富文本显示。</p>"
        "<ul>"
        "<li style='color:#a6e3a1;'>支持列表</li>"
        "<li style='color:#f9e2af;'>支持颜色</li>"
        "<li style='color:#f38ba8;'>支持超链接</li>"
        "</ul>"
    ));
    browserLayout->addWidget(browser);
    mainLayout->addWidget(grpBrowser);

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
