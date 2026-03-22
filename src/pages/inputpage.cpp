#include "inputpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QPlainTextEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QSlider>
#include <QDial>
#include <QDateEdit>
#include <QTimeEdit>
#include <QDateTimeEdit>
#include <QFontComboBox>
#include <QKeySequenceEdit>
#include <QScrollArea>
#include <QCalendarWidget>
#include <QProgressBar>

InputPage::InputPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void InputPage::setupUi()
{
    auto *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(24, 16, 24, 16);

    auto *title = new QLabel(QString("输入控件 Input Widgets"));
    title->setProperty("class", "pageTitle");
    auto *subtitle = new QLabel(QString("QLineEdit、QTextEdit、QSpinBox、QComboBox、QSlider、QDial、日期时间等"));
    subtitle->setProperty("class", "pageSubtitle");
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);

    // --- QLineEdit ---
    auto *grpLine = new QGroupBox(QString("QLineEdit 单行输入"));
    auto *lineLayout = new QGridLayout(grpLine);

    auto *le1 = new QLineEdit;
    le1->setPlaceholderText(QString("普通输入框"));
    auto *le2 = new QLineEdit;
    le2->setPlaceholderText(QString("密码输入框"));
    le2->setEchoMode(QLineEdit::Password);
    auto *le3 = new QLineEdit(QString("只读内容"));
    le3->setReadOnly(true);
    auto *le4 = new QLineEdit;
    le4->setPlaceholderText(QString("禁用输入框"));
    le4->setEnabled(false);
    auto *le5 = new QLineEdit;
    le5->setPlaceholderText(QString("带清除按钮"));
    le5->setClearButtonEnabled(true);
    auto *le6 = new QLineEdit;
    le6->setPlaceholderText(QString("整数验证 (0-999)"));
    le6->setValidator(new QIntValidator(0, 999, le6));

    lineLayout->addWidget(new QLabel(QString("普通：")), 0, 0);
    lineLayout->addWidget(le1, 0, 1);
    lineLayout->addWidget(new QLabel(QString("密码：")), 0, 2);
    lineLayout->addWidget(le2, 0, 3);
    lineLayout->addWidget(new QLabel(QString("只读：")), 1, 0);
    lineLayout->addWidget(le3, 1, 1);
    lineLayout->addWidget(new QLabel(QString("禁用：")), 1, 2);
    lineLayout->addWidget(le4, 1, 3);
    lineLayout->addWidget(new QLabel(QString("清除：")), 2, 0);
    lineLayout->addWidget(le5, 2, 1);
    lineLayout->addWidget(new QLabel(QString("验证：")), 2, 2);
    lineLayout->addWidget(le6, 2, 3);

    mainLayout->addWidget(grpLine);

    // --- QTextEdit / QPlainTextEdit ---
    auto *grpText = new QGroupBox(QString("多行文本编辑"));
    auto *textLayout = new QHBoxLayout(grpText);

    auto *te = new QTextEdit;
    te->setPlaceholderText(QString("QTextEdit - 支持富文本"));
    te->setMaximumHeight(120);
    auto *pte = new QPlainTextEdit;
    pte->setPlaceholderText(QString("QPlainTextEdit - 纯文本"));
    pte->setMaximumHeight(120);

    textLayout->addWidget(te);
    textLayout->addWidget(pte);

    mainLayout->addWidget(grpText);

    // --- SpinBox ---
    auto *grpSpin = new QGroupBox(QString("QSpinBox / QDoubleSpinBox 数值"));
    auto *spinLayout = new QGridLayout(grpSpin);

    auto *sb = new QSpinBox;
    sb->setRange(0, 100);
    sb->setValue(42);
    sb->setSuffix(QString(" 个"));
    auto *dsb = new QDoubleSpinBox;
    dsb->setRange(0.0, 100.0);
    dsb->setValue(3.14);
    dsb->setDecimals(2);
    dsb->setSuffix(QString(" cm"));

    spinLayout->addWidget(new QLabel(QString("整数：")), 0, 0);
    spinLayout->addWidget(sb, 0, 1);
    spinLayout->addWidget(new QLabel(QString("浮点：")), 0, 2);
    spinLayout->addWidget(dsb, 0, 3);

    mainLayout->addWidget(grpSpin);

    // --- QComboBox / QFontComboBox ---
    auto *grpCombo = new QGroupBox(QString("QComboBox 下拉框"));
    auto *comboLayout = new QGridLayout(grpCombo);

    auto *cb1 = new QComboBox;
    cb1->addItems({QString("北京"), QString("上海"),
                   QString("广州"), QString("深圳")});
    auto *cb2 = new QComboBox;
    cb2->setEditable(true);
    cb2->addItems({QString("C++"), QString("Python"),
                   QString("Java"), QString("Rust")});
    auto *fcb = new QFontComboBox;

    comboLayout->addWidget(new QLabel(QString("普通：")), 0, 0);
    comboLayout->addWidget(cb1, 0, 1);
    comboLayout->addWidget(new QLabel(QString("可编辑：")), 0, 2);
    comboLayout->addWidget(cb2, 0, 3);
    comboLayout->addWidget(new QLabel(QString("字体：")), 1, 0);
    comboLayout->addWidget(fcb, 1, 1, 1, 3);

    mainLayout->addWidget(grpCombo);

    // --- QSlider / QDial ---
    auto *grpSlider = new QGroupBox(QString("QSlider 滑块 / QDial 旋钮"));
    auto *sliderLayout = new QHBoxLayout(grpSlider);

    auto *sldH = new QSlider(Qt::Horizontal);
    sldH->setRange(0, 100);
    sldH->setValue(50);

    auto *sldV = new QSlider(Qt::Vertical);
    sldV->setRange(0, 100);
    sldV->setValue(30);
    sldV->setMaximumHeight(100);

    auto *dial = new QDial;
    dial->setRange(0, 100);
    dial->setValue(70);
    dial->setNotchesVisible(true);
    dial->setMaximumSize(100, 100);

    auto *progress = new QProgressBar;
    progress->setRange(0, 100);

    connect(sldH, &QSlider::valueChanged, progress, &QProgressBar::setValue);
    sldH->setValue(65);

    auto *sliderLeft = new QVBoxLayout;
    sliderLeft->addWidget(new QLabel(QString("水平滑块 → 进度条联动")));
    sliderLeft->addWidget(sldH);
    sliderLeft->addWidget(progress);

    sliderLayout->addLayout(sliderLeft, 3);
    sliderLayout->addWidget(sldV);
    sliderLayout->addWidget(dial);

    mainLayout->addWidget(grpSlider);

    // --- 日期时间 ---
    auto *grpDate = new QGroupBox(QString("日期/时间选择"));
    auto *dateLayout = new QGridLayout(grpDate);

    auto *de = new QDateEdit(QDate::currentDate());
    de->setCalendarPopup(true);
    auto *te2 = new QTimeEdit(QTime::currentTime());
    auto *dte = new QDateTimeEdit(QDateTime::currentDateTime());
    dte->setCalendarPopup(true);

    dateLayout->addWidget(new QLabel(QString("日期：")), 0, 0);
    dateLayout->addWidget(de, 0, 1);
    dateLayout->addWidget(new QLabel(QString("时间：")), 0, 2);
    dateLayout->addWidget(te2, 0, 3);
    dateLayout->addWidget(new QLabel(QString("日期时间：")), 1, 0);
    dateLayout->addWidget(dte, 1, 1, 1, 3);

    mainLayout->addWidget(grpDate);

    // --- QKeySequenceEdit ---
    auto *grpKey = new QGroupBox(QString("QKeySequenceEdit 快捷键"));
    auto *keyLayout = new QHBoxLayout(grpKey);
    auto *kse = new QKeySequenceEdit(QKeySequence(QString("Ctrl+S")));
    keyLayout->addWidget(new QLabel(QString("按下快捷键：")));
    keyLayout->addWidget(kse);
    keyLayout->addStretch();
    mainLayout->addWidget(grpKey);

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
