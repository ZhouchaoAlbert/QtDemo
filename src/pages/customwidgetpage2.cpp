#include "customwidgetpage2.h"
#include "wavewidget.h"
#include "barchart.h"
#include "linechart.h"
#include "colorpickerwidget.h"
#include "thermometer.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QSlider>
#include <QPushButton>
#include <QScrollArea>

CustomWidgetPage2::CustomWidgetPage2(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void CustomWidgetPage2::setupUi()
{
    auto *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(24, 16, 24, 16);

    auto *title = new QLabel(QString("自绘控件（二）Custom Widgets"));
    title->setProperty("class", "pageTitle");
    auto *subtitle = new QLabel(QString("波形动画、柱状图、折线图、颜色选择器、温度计"));
    subtitle->setProperty("class", "pageSubtitle");
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    // --- WaveWidget ---
    auto *grpWave = new QGroupBox(QString("WaveWidget 波形动画"));
    auto *waveLayout = new QVBoxLayout(grpWave);

    auto *wave1 = new WaveWidget;
    wave1->setFixedHeight(100);
    wave1->setColor(QColor(137, 180, 250));

    auto *wave2 = new WaveWidget;
    wave2->setFixedHeight(80);
    wave2->setColor(QColor(166, 227, 161));
    wave2->setAmplitude(15);
    wave2->setSpeed(3.0);

    waveLayout->addWidget(wave1);
    waveLayout->addWidget(wave2);
    mainLayout->addWidget(grpWave);

    // --- BarChart ---
    auto *grpBar = new QGroupBox(QString("BarChart 柱状图"));
    auto *barLayout = new QVBoxLayout(grpBar);

    auto *barChart = new BarChart;
    barChart->setFixedHeight(240);
    barChart->setTitle(QString("月度销售数据（万元）"));
    barChart->setData({
        {QString("1月"), 65, QColor(137, 180, 250)},
        {QString("2月"), 42, QColor(116, 199, 236)},
        {QString("3月"), 78, QColor(148, 226, 213)},
        {QString("4月"), 55, QColor(166, 227, 161)},
        {QString("5月"), 90, QColor(249, 226, 175)},
        {QString("6月"), 73, QColor(250, 179, 135)},
        {QString("7月"), 88, QColor(243, 139, 168)},
        {QString("8月"), 62, QColor(245, 194, 231)},
    });

    auto *btnRefresh = new QPushButton(QString("刷新随机数据"));
    btnRefresh->setObjectName("primaryBtn");
    connect(btnRefresh, &QPushButton::clicked, [barChart]() {
        QVector<BarData> data;
        QColor colors[] = {
            QColor(137, 180, 250), QColor(116, 199, 236),
            QColor(148, 226, 213), QColor(166, 227, 161),
            QColor(249, 226, 175), QColor(250, 179, 135),
            QColor(243, 139, 168), QColor(245, 194, 231),
        };
        QStringList months = {
            QString("1月"), QString("2月"), QString("3月"),
            QString("4月"), QString("5月"), QString("6月"),
            QString("7月"), QString("8月"),
        };
        for (int i = 0; i < 8; ++i) {
            data.append({months[i], static_cast<double>(20 + rand() % 80), colors[i]});
        }
        barChart->setData(data);
    });

    barLayout->addWidget(barChart);
    barLayout->addWidget(btnRefresh);
    mainLayout->addWidget(grpBar);

    // --- LineChart ---
    auto *grpLine = new QGroupBox(QString("LineChart 实时折线图"));
    auto *lineLayout = new QVBoxLayout(grpLine);

    auto *lineChart1 = new LineChart;
    lineChart1->setFixedHeight(180);
    lineChart1->setTitle(QString("CPU 使用率 (%)"));
    lineChart1->setColor(QColor(137, 180, 250));
    lineChart1->setAutoScroll(true);

    auto *lineChart2 = new LineChart;
    lineChart2->setFixedHeight(180);
    lineChart2->setTitle(QString("内存使用率 (%)"));
    lineChart2->setColor(QColor(166, 227, 161));
    lineChart2->setAutoScroll(true);

    lineLayout->addWidget(lineChart1);
    lineLayout->addWidget(lineChart2);
    mainLayout->addWidget(grpLine);

    // --- ColorPickerWidget & Thermometer ---
    auto *bottomRow = new QHBoxLayout;

    auto *grpColor = new QGroupBox(QString("ColorPickerWidget 颜色选择器"));
    auto *colorLayout = new QVBoxLayout(grpColor);

    auto *colorPicker = new ColorPickerWidget;
    colorPicker->setFixedSize(220, 220);
    auto *colorLabel = new QLabel(QString("选中颜色: #FF0000"));
    auto *colorPreview = new QLabel;
    colorPreview->setFixedSize(60, 30);
    colorPreview->setStyleSheet("background-color: #FF0000; border-radius: 6px;");

    connect(colorPicker, &ColorPickerWidget::colorSelected, [colorLabel, colorPreview](const QColor &c) {
        colorLabel->setText(QString("选中颜色: %1").arg(c.name()));
        colorPreview->setStyleSheet(
            QString("background-color: %1; border-radius: 6px;").arg(c.name()));
    });

    auto *colorInfo = new QHBoxLayout;
    colorInfo->addWidget(colorLabel);
    colorInfo->addWidget(colorPreview);
    colorInfo->addStretch();

    colorLayout->addWidget(colorPicker);
    colorLayout->addLayout(colorInfo);
    bottomRow->addWidget(grpColor);

    // --- Thermometer ---
    auto *grpThermo = new QGroupBox(QString("Thermometer 温度计"));
    auto *thermoLayout = new QHBoxLayout(grpThermo);

    auto *thermo1 = new Thermometer;
    thermo1->setRange(-20, 50);
    thermo1->setValue(22);
    auto *thermo2 = new Thermometer;
    thermo2->setRange(-20, 50);
    thermo2->setValue(36);
    auto *thermo3 = new Thermometer;
    thermo3->setRange(-20, 50);
    thermo3->setValue(-5);

    auto *thermoSlider = new QSlider(Qt::Vertical);
    thermoSlider->setRange(-20, 50);
    thermoSlider->setValue(22);
    connect(thermoSlider, &QSlider::valueChanged, [thermo1, thermo2, thermo3](int v) {
        thermo1->animateTo(v);
        thermo2->animateTo(v + 14);
        thermo3->animateTo(v - 27);
    });

    thermoLayout->addWidget(thermo1);
    thermoLayout->addWidget(thermo2);
    thermoLayout->addWidget(thermo3);
    thermoLayout->addWidget(thermoSlider);

    bottomRow->addWidget(grpThermo);
    mainLayout->addLayout(bottomRow);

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
