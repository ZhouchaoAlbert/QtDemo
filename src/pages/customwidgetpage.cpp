#include "customwidgetpage.h"
#include "customgauge.h"
#include "switchbutton.h"
#include "circularprogressbar.h"
#include "loadingspinner.h"
#include "starratingwidget.h"
#include "navbadge.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QSlider>
#include <QPushButton>
#include <QScrollArea>
#include <QTimer>

CustomWidgetPage::CustomWidgetPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void CustomWidgetPage::setupUi()
{
    auto *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(24, 16, 24, 16);

    auto *title = new QLabel(QString("自绘控件（一）Custom Widgets"));
    title->setProperty("class", "pageTitle");
    auto *subtitle = new QLabel(QString("仪表盘、开关按钮、圆形进度条、加载动画、星级评分、徽章"));
    subtitle->setProperty("class", "pageSubtitle");
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    // --- CustomGauge ---
    auto *grpGauge = new QGroupBox(QString("CustomGauge 仪表盘"));
    auto *gaugeLayout = new QHBoxLayout(grpGauge);

    auto *gauge1 = new CustomGauge;
    gauge1->setRange(0, 100);
    gauge1->setValue(0);
    gauge1->setUnit(QString("km/h"));
    gauge1->setTitle(QString("速度"));

    auto *gauge2 = new CustomGauge;
    gauge2->setRange(0, 3000);
    gauge2->setValue(0);
    gauge2->setUnit(QString("RPM"));
    gauge2->setTitle(QString("转速"));

    auto *gauge3 = new CustomGauge;
    gauge3->setRange(-20, 50);
    gauge3->setValue(0);
    gauge3->setUnit(QString("°C"));
    gauge3->setTitle(QString("温度"));

    auto *gaugeControls = new QVBoxLayout;
    auto *gaugeSlider = new QSlider(Qt::Vertical);
    gaugeSlider->setRange(0, 100);
    gaugeSlider->setValue(0);
    connect(gaugeSlider, &QSlider::valueChanged, [gauge1, gauge2, gauge3](int v) {
        gauge1->animateTo(v);
        gauge2->animateTo(v * 30);
        gauge3->animateTo(-20 + v * 0.7);
    });

    auto *btnRandom = new QPushButton(QString("随机值"));
    btnRandom->setObjectName("primaryBtn");
    connect(btnRandom, &QPushButton::clicked, [gaugeSlider]() {
        gaugeSlider->setValue(rand() % 101);
    });

    gaugeControls->addWidget(new QLabel(QString("拖动")));
    gaugeControls->addWidget(gaugeSlider, 1);
    gaugeControls->addWidget(btnRandom);

    gaugeLayout->addWidget(gauge1);
    gaugeLayout->addWidget(gauge2);
    gaugeLayout->addWidget(gauge3);
    gaugeLayout->addLayout(gaugeControls);
    mainLayout->addWidget(grpGauge);

    // --- SwitchButton ---
    auto *grpSwitch = new QGroupBox(QString("SwitchButton 自绘开关"));
    auto *switchLayout = new QHBoxLayout(grpSwitch);

    auto *switchLabel = new QLabel(QString("状态: 关"));

    for (int i = 0; i < 4; ++i) {
        auto *sw = new SwitchButton;
        if (i == 1) sw->setChecked(true);
        connect(sw, &SwitchButton::toggled, [switchLabel](bool checked) {
            switchLabel->setText(checked ? QString("状态: 开") : QString("状态: 关"));
        });
        switchLayout->addWidget(sw);
    }
    switchLayout->addWidget(switchLabel);
    switchLayout->addStretch();
    mainLayout->addWidget(grpSwitch);

    // --- CircularProgressBar ---
    auto *grpCircle = new QGroupBox(QString("CircularProgressBar 圆形进度条"));
    auto *circleLayout = new QHBoxLayout(grpCircle);

    QColor colors[] = {
        QColor(137, 180, 250),
        QColor(166, 227, 161),
        QColor(249, 226, 175),
        QColor(243, 139, 168)
    };
    double values[] = {75, 45, 88, 30};

    for (int i = 0; i < 4; ++i) {
        auto *cpb = new CircularProgressBar;
        cpb->setColor(colors[i]);
        cpb->setFixedSize(100, 100);
        cpb->animateTo(values[i]);
        circleLayout->addWidget(cpb);
    }
    circleLayout->addStretch();
    mainLayout->addWidget(grpCircle);

    // --- LoadingSpinner ---
    auto *grpSpinner = new QGroupBox(QString("LoadingSpinner 加载动画"));
    auto *spinnerLayout = new QHBoxLayout(grpSpinner);

    auto *spinner1 = new LoadingSpinner;
    auto *spinner2 = new LoadingSpinner;
    spinner2->setColor(QColor(166, 227, 161));
    auto *spinner3 = new LoadingSpinner;
    spinner3->setColor(QColor(249, 226, 175));
    spinner3->setDotCount(12);

    spinnerLayout->addWidget(spinner1);
    spinnerLayout->addWidget(new QLabel(QString("加载中...")));
    spinnerLayout->addSpacing(20);
    spinnerLayout->addWidget(spinner2);
    spinnerLayout->addWidget(new QLabel(QString("处理中...")));
    spinnerLayout->addSpacing(20);
    spinnerLayout->addWidget(spinner3);
    spinnerLayout->addWidget(new QLabel(QString("请稍候...")));
    spinnerLayout->addStretch();
    mainLayout->addWidget(grpSpinner);

    // --- StarRatingWidget ---
    auto *grpStar = new QGroupBox(QString("StarRatingWidget 星级评分"));
    auto *starLayout = new QVBoxLayout(grpStar);

    auto *ratingLabel = new QLabel(QString("当前评分: 0"));

    for (int i = 0; i < 3; ++i) {
        auto *row = new QHBoxLayout;
        auto *star = new StarRatingWidget;
        star->setMaxStars(5);
        star->setRating(i + 2);
        connect(star, &StarRatingWidget::ratingChanged, [ratingLabel](int r) {
            ratingLabel->setText(QString("当前评分: %1").arg(r));
        });
        row->addWidget(new QLabel(QString("评分 %1:").arg(i + 1)));
        row->addWidget(star);
        row->addStretch();
        starLayout->addLayout(row);
    }
    starLayout->addWidget(ratingLabel);
    mainLayout->addWidget(grpStar);

    // --- NavBadge ---
    auto *grpBadge = new QGroupBox(QString("NavBadge 徽章/消息计数"));
    auto *badgeLayout = new QHBoxLayout(grpBadge);

    int badgeValues[] = {3, 12, 99, 150, 0};
    for (int v : badgeValues) {
        auto *container = new QWidget;
        auto *cl = new QHBoxLayout(container);
        cl->setContentsMargins(0, 0, 0, 0);
        auto *btn = new QPushButton(QString("消息"));
        auto *badge = new NavBadge;
        badge->setValue(v);
        cl->addWidget(btn);
        cl->addWidget(badge);
        badgeLayout->addWidget(container);
    }
    badgeLayout->addStretch();
    mainLayout->addWidget(grpBadge);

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
