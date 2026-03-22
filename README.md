# Qt 5.15 控件大全 Demo

一个全面展示 Qt 5.15 内置控件和自绘控件的演示项目。

## 功能特性

### 内置控件展示
- **按钮控件**: QPushButton、QToolButton、QRadioButton、QCheckBox、QCommandLinkButton
- **输入控件**: QLineEdit、QTextEdit、QSpinBox、QComboBox、QSlider、QDial、日期时间选择
- **显示控件**: QLabel、QProgressBar、QLCDNumber、QCalendarWidget、QTextBrowser
- **容器控件**: QGroupBox、QTabWidget、QToolBox、QSplitter、QMdiArea
- **列表/树/表格**: QListWidget、QTreeWidget、QTableWidget
- **对话框**: QMessageBox、QInputDialog、QFileDialog、QColorDialog、QFontDialog、QProgressDialog

### 自绘控件
- **CustomGauge** - 仪表盘（支持动画、刻度、渐变弧线）
- **SwitchButton** - iOS 风格开关按钮（动画过渡）
- **CircularProgressBar** - 圆形进度条（多色支持）
- **LoadingSpinner** - 旋转加载动画
- **StarRatingWidget** - 星级评分控件（悬停效果）
- **NavBadge** - 消息计数徽章
- **WaveWidget** - 波形动画（多层叠加）
- **BarChart** - 柱状图（渐变色、圆角）
- **LineChart** - 实时折线图（自动滚动、填充渐变）
- **ColorPickerWidget** - HSV 色环颜色选择器
- **Thermometer** - 温度计（自适应颜色变化）

## 构建方法

### 前提条件
- CMake >= 3.14
- Qt 5.15.x
- C++17 编译器

### 编译步骤

```bash
mkdir build
cd build
cmake .. -DCMAKE_PREFIX_PATH=/path/to/qt5
cmake --build .
```

### Windows (MSVC)

```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -DCMAKE_PREFIX_PATH=C:/Qt/5.15.2/msvc2019_64
cmake --build . --config Release
```

### Windows (MinGW)

```cmd
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=C:/Qt/5.15.2/mingw81_64
cmake --build .
```

## 项目结构

```
QtDemo/
├── CMakeLists.txt
├── README.md
├── resources/
│   ├── resources.qrc
│   └── style.qss            # Catppuccin 暗色主题
└── src/
    ├── main.cpp
    ├── mainwindow.h/cpp      # 主窗口（左侧导航 + 右侧内容）
    ├── pages/                # 各控件展示页面
    │   ├── buttonpage.*
    │   ├── inputpage.*
    │   ├── displaypage.*
    │   ├── containerpage.*
    │   ├── itemviewpage.*
    │   ├── dialogpage.*
    │   ├── customwidgetpage.*
    │   └── customwidgetpage2.*
    └── custom/               # 自绘控件
        ├── customgauge.*       # 仪表盘
        ├── switchbutton.*      # 开关按钮
        ├── circularprogressbar.*  # 圆形进度条
        ├── loadingspinner.*    # 加载动画
        ├── starratingwidget.*  # 星级评分
        ├── navbadge.*          # 消息徽章
        ├── wavewidget.*        # 波形动画
        ├── barchart.*          # 柱状图
        ├── linechart.*         # 折线图
        ├── colorpickerwidget.* # 颜色选择器
        └── thermometer.*       # 温度计
```

## 主题

使用 **Catppuccin Mocha** 暗色主题配色，通过 QSS 样式表统一设置。
