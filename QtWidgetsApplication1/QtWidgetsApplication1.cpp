#include "QtWidgetsApplication1.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QDateTime>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QResizeEvent>
#include <QApplication>

// ============================================================
//  PaintWidget
// ============================================================
PaintWidget::PaintWidget(QWidget* parent)
    : QWidget(parent), m_color(Qt::darkCyan), m_text("paintEvent"), m_repaintCount(0)
{
    setMinimumHeight(100);
    setStyleSheet("border: 1px solid #555; background: #1e1e2e;");
}

void PaintWidget::setColor(const QColor& color) {
    m_color = color;
    update(); // инициирует вызов paintEvent
}

void PaintWidget::setText(const QString& text) {
    m_text = text;
    update();
}

void PaintWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    m_repaintCount++;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), QColor(30, 30, 46));

    int r = qMin(width(), height()) / 2 - 10;
    p.setBrush(m_color);
    p.setPen(Qt::NoPen);
    p.drawEllipse(QPoint(width() / 2, height() / 2), r, r);

    p.setPen(Qt::white);
    p.setFont(QFont("Consolas", 9));
    p.drawText(rect(), Qt::AlignBottom | Qt::AlignHCenter,
        QString("  %1  [перерисовок: %2]  ").arg(m_text).arg(m_repaintCount));
}

// ============================================================
//  MainWindow
// ============================================================
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), m_timerCount(0), m_timerRunning(false), m_dynCount(0)
{
    setWindowTitle("Лабораторная работа №1 — Qt Widgets");
    setMinimumSize(950, 620);
    setMouseTracking(true);

    setupMenu();
    setupUI();
    setupConnections();

    m_timer = new QTimer(this);
    m_timer->setInterval(1000);
    connect(m_timer, &QTimer::timeout, this, &MainWindow::onTimerTick);

    statusBar()->showMessage("Готово. Кликните по серой области (вкладка 1) для создания кнопок.");
    log("=== Приложение запущено ===");
}

MainWindow::~MainWindow() {}

// ── Меню ─────────────────────────────────────────────────────
void MainWindow::setupMenu() {
    QMenu* menuFile = menuBar()->addMenu("Файл");
    m_actionClear = menuFile->addAction("Очистить лог");
    menuFile->addSeparator();
    connect(menuFile->addAction("Выход"), &QAction::triggered, this, &QWidget::close);

    QMenu* menuCtrl = menuBar()->addMenu("Управление");
    m_actionToggleTimer = menuCtrl->addAction("▶ Запустить таймер");
    m_actionToggleTimer->setCheckable(true);

    QMenu* menuHelp = menuBar()->addMenu("Справка");
    m_actionAbout = menuHelp->addAction("О программе");
}

// ── UI ───────────────────────────────────────────────────────
void MainWindow::setupUI() {
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    m_splitter = new QSplitter(Qt::Horizontal, central);
    m_tabWidget = new QTabWidget();
    m_tabWidget->setMinimumWidth(420);

    // ══ Вкладка 1: Кнопки ══
    QWidget* tab1 = new QWidget();
    QVBoxLayout* lay1 = new QVBoxLayout(tab1);

    m_groupButtons = new QGroupBox("Три кнопки — один обработчик onUniversalButtonHandler");
    QHBoxLayout* btnLay = new QHBoxLayout(m_groupButtons);
    m_btnRed = new QPushButton("Красный");
    m_btnGreen = new QPushButton("Зелёный");
    m_btnBlue = new QPushButton("Синий");
    m_btnRed->setObjectName("btnRed");
    m_btnGreen->setObjectName("btnGreen");
    m_btnBlue->setObjectName("btnBlue");
    btnLay->addWidget(m_btnRed);
    btnLay->addWidget(m_btnGreen);
    btnLay->addWidget(m_btnBlue);

    m_labelStatus = new QLabel("Нажмите любую кнопку...");
    m_labelStatus->setAlignment(Qt::AlignCenter);
    m_labelStatus->setFrameShape(QFrame::StyledPanel);
    m_labelStatus->setMinimumHeight(36);

    m_btnCallGreen = new QPushButton("Программный вызов: m_btnGreen->click()");

    QLabel* lblLine = new QLabel("QLineEdit (изменение шрифта через чекбоксы на вкладке 2):");
    m_lineEdit = new QLineEdit();
    m_lineEdit->setPlaceholderText("Введите текст...");

    QLabel* lblDyn = new QLabel("Кликните по области ниже — появится кнопка (динамическое создание):");
    m_scrollArea = new QScrollArea();
    m_scrollArea->setWidgetResizable(true);
    m_dynamicArea = new QWidget();
    m_dynamicArea->setStyleSheet("background: #d0d0d0;");
    m_dynamicArea->setMinimumHeight(120);
    m_dynamicArea->installEventFilter(this);
    QVBoxLayout* dynLay = new QVBoxLayout(m_dynamicArea);
    dynLay->setAlignment(Qt::AlignTop);
    m_scrollArea->setWidget(m_dynamicArea);

    lay1->addWidget(m_groupButtons);
    lay1->addWidget(m_labelStatus);
    lay1->addWidget(m_btnCallGreen);
    lay1->addWidget(lblLine);
    lay1->addWidget(m_lineEdit);
    lay1->addWidget(lblDyn);
    lay1->addWidget(m_scrollArea);

    // ══ Вкладка 2: Выбор ══
    QWidget* tab2 = new QWidget();
    QVBoxLayout* lay2 = new QVBoxLayout(tab2);

    m_comboBox = new QComboBox();
    m_comboBox->addItems({ "Элемент 1", "Элемент 2", "Элемент 3", "Элемент 4" });

    m_separator = new QFrame();
    m_separator->setFrameShape(QFrame::HLine);
    m_separator->setFrameShadow(QFrame::Sunken);

    QGroupBox* groupCheck = new QGroupBox("QCheckBox — меняют шрифт QLineEdit");
    QHBoxLayout* checkLay = new QHBoxLayout(groupCheck);
    m_checkBold = new QCheckBox("Жирный");
    m_checkItalic = new QCheckBox("Курсив");
    checkLay->addWidget(m_checkBold);
    checkLay->addWidget(m_checkItalic);

    QGroupBox* groupRadio = new QGroupBox("QRadioButton — размер шрифта QLineEdit");
    QHBoxLayout* radioLay = new QHBoxLayout(groupRadio);
    m_radioSmall = new QRadioButton("Маленький");
    m_radioMedium = new QRadioButton("Средний");
    m_radioLarge = new QRadioButton("Большой");
    m_radioMedium->setChecked(true);
    radioLay->addWidget(m_radioSmall);
    radioLay->addWidget(m_radioMedium);
    radioLay->addWidget(m_radioLarge);

    m_listWidget = new QListWidget();
    m_listWidget->addItems({ "Яблоко", "Банан", "Вишня", "Дыня", "Ежевика" });
    m_listWidget->setSelectionMode(QAbstractItemView::MultiSelection);

    m_spinBox = new QSpinBox();
    m_spinBox->setRange(0, 100);
    m_spinBox->setValue(50);

    lay2->addWidget(new QLabel("QComboBox:"));
    lay2->addWidget(m_comboBox);
    lay2->addWidget(m_separator);
    lay2->addWidget(groupCheck);
    lay2->addWidget(groupRadio);
    lay2->addWidget(new QLabel("QListWidget (MultiSelection):"));
    lay2->addWidget(m_listWidget);
    lay2->addWidget(new QLabel("QSpinBox → управляет QProgressBar:"));
    lay2->addWidget(m_spinBox);

    // ══ Вкладка 3: Графика ══
    QWidget* tab3 = new QWidget();
    QVBoxLayout* lay3 = new QVBoxLayout(tab3);

    m_labelSlider = new QLabel("QSlider: 50");
    m_slider = new QSlider(Qt::Horizontal);
    m_slider->setRange(0, 100);
    m_slider->setValue(50);

    m_progressBar = new QProgressBar();
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(50);

    m_paintWidget = new PaintWidget();

    QLabel* lblInfo = new QLabel(
        "PaintWidget: paintEvent вызывается автоматически при изменении размера,\n"
        "перекрытии окном, вызове update(). Здесь — при смене цвета кнопками.");
    lblInfo->setStyleSheet("color: #666; font-size: 11px;");
    lblInfo->setWordWrap(true);

    lay3->addWidget(m_labelSlider);
    lay3->addWidget(m_slider);
    lay3->addWidget(new QLabel("QProgressBar:"));
    lay3->addWidget(m_progressBar);
    lay3->addWidget(new QLabel("PaintWidget (кастомный — событие paintEvent):"));
    lay3->addWidget(m_paintWidget);
    lay3->addWidget(lblInfo);
    lay3->addStretch();

    m_tabWidget->addTab(tab1, "Кнопки / Текст");
    m_tabWidget->addTab(tab2, "Выбор");
    m_tabWidget->addTab(tab3, "Графика");

    // ══ Правая панель — лог ══
    QWidget* rightPanel = new QWidget();
    QVBoxLayout* rightLay = new QVBoxLayout(rightPanel);
    m_logEdit = new QTextEdit();
    m_logEdit->setReadOnly(true);
    m_logEdit->setStyleSheet(
        "background:#1e1e1e; color:#d4d4d4;"
        "font-family:Consolas,monospace; font-size:11px;");
    m_labelSize = new QLabel("Размер окна: —");
    m_labelSize->setStyleSheet("color:#888; font-size:11px;");
    rightLay->addWidget(new QLabel("Лог событий:"));
    rightLay->addWidget(m_logEdit);
    rightLay->addWidget(m_labelSize);

    m_splitter->addWidget(m_tabWidget);
    m_splitter->addWidget(rightPanel);
    m_splitter->setStretchFactor(0, 1);
    m_splitter->setStretchFactor(1, 1);

    QHBoxLayout* mainLay = new QHBoxLayout(central);
    mainLay->addWidget(m_splitter);
}

// ── Соединения ───────────────────────────────────────────────
void MainWindow::setupConnections() {
    // Один обработчик на три кнопки
    connect(m_btnRed, &QPushButton::clicked, this, &MainWindow::onUniversalButtonHandler);
    connect(m_btnGreen, &QPushButton::clicked, this, &MainWindow::onUniversalButtonHandler);
    connect(m_btnBlue, &QPushButton::clicked, this, &MainWindow::onUniversalButtonHandler);

    // Отдельные слоты для изменения цвета
    connect(m_btnRed, &QPushButton::clicked, this, &MainWindow::onButtonRedClicked);
    connect(m_btnGreen, &QPushButton::clicked, this, &MainWindow::onButtonGreenClicked);
    connect(m_btnBlue, &QPushButton::clicked, this, &MainWindow::onButtonBlueClicked);

    // Программный вызов события
    connect(m_btnCallGreen, &QPushButton::clicked, this, [this]() {
        log("[btnCallGreen] Программный вызов: m_btnGreen->click()");
        m_btnGreen->click();
        });

    connect(m_comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, &MainWindow::onComboChanged);
    connect(m_checkBold, &QCheckBox::toggled, this, &MainWindow::onCheckBoxToggled);
    connect(m_checkItalic, &QCheckBox::toggled, this, &MainWindow::onCheckBoxToggled);
    connect(m_radioSmall, &QRadioButton::toggled, this, &MainWindow::onRadioToggled);
    connect(m_radioMedium, &QRadioButton::toggled, this, &MainWindow::onRadioToggled);
    connect(m_radioLarge, &QRadioButton::toggled, this, &MainWindow::onRadioToggled);
    connect(m_slider, &QSlider::valueChanged, this, &MainWindow::onSliderValueChanged);
    connect(m_listWidget, &QListWidget::itemClicked, this, &MainWindow::onListItemClicked);
    connect(m_tabWidget, &QTabWidget::currentChanged, this, &MainWindow::onTabChanged);
    connect(m_lineEdit, &QLineEdit::textChanged, this, &MainWindow::onLineEditTextChanged);
    connect(m_spinBox, QOverload<int>::of(&QSpinBox::valueChanged),
        this, &MainWindow::onSpinBoxChanged);
    connect(m_actionAbout, &QAction::triggered, this, &MainWindow::onMenuAbout);
    connect(m_actionClear, &QAction::triggered, this, &MainWindow::onMenuClear);
    connect(m_actionToggleTimer, &QAction::triggered, this, &MainWindow::onMenuToggleTimer);
}

void MainWindow::log(const QString& msg) {
    QString t = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_logEdit->append(
        QString("<span style='color:#569cd6;'>[%1]</span> %2").arg(t, msg));
}

// ── События/обработчики ──────────────────────────────────────
void MainWindow::mousePressEvent(QMouseEvent* event) {
    log(QString("mousePressEvent: %1 кнопка, pos(%2,%3)")
        .arg(event->button() == Qt::LeftButton ? "Левая" : "Правая")
        .arg(event->pos().x()).arg(event->pos().y()));
    QMainWindow::mousePressEvent(event);
}

void MainWindow::mouseReleaseEvent(QMouseEvent* event) {
    log(QString("mouseReleaseEvent: pos(%1,%2)")
        .arg(event->pos().x()).arg(event->pos().y()));
    QMainWindow::mouseReleaseEvent(event);
}

void MainWindow::mouseMoveEvent(QMouseEvent* event) {
    statusBar()->showMessage(
        QString("Мышь: (%1, %2)").arg(event->pos().x()).arg(event->pos().y()));
    QMainWindow::mouseMoveEvent(event);
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    log(QString("keyPressEvent: клавиша='%1' (код=%2)")
        .arg(event->text()).arg(event->key()));
    QMainWindow::keyPressEvent(event);
}

void MainWindow::keyReleaseEvent(QKeyEvent* event) {
    log(QString("keyReleaseEvent: клавиша='%1'").arg(event->text()));
    QMainWindow::keyReleaseEvent(event);
}

void MainWindow::resizeEvent(QResizeEvent* event) {
    QString s = QString("Размер окна: %1 × %2")
        .arg(event->size().width()).arg(event->size().height());
    m_labelSize->setText(s);
    log("resizeEvent: " + s);
    m_paintWidget->setText(
        QString("w=%1").arg(event->size().width()));
    QMainWindow::resizeEvent(event);
}

bool MainWindow::eventFilter(QObject* obj, QEvent* event) {
    if (obj == m_dynamicArea && event->type() == QEvent::MouseButtonPress) {
        m_dynCount++;
        QPushButton* btn = new QPushButton(
            QString("Динамическая кнопка #%1 (нажми — удалю себя)").arg(m_dynCount),
            m_dynamicArea);
        int num = m_dynCount;
        connect(btn, &QPushButton::clicked, this, [this, btn, num]() {
            log(QString("[Динамическая #%1] clicked → deleteLater()").arg(num));
            btn->deleteLater();
            });
        m_dynamicArea->layout()->addWidget(btn);
        log(QString("Динамически создана QPushButton #%1").arg(m_dynCount));
        return true;
    }
    return QMainWindow::eventFilter(obj, event);
}

// ── Слоты ────────────────────────────────────────────────────
void MainWindow::onTimerTick() {
    m_timerCount++;
    log(QString("QTimer::timeout — тик #%1").arg(m_timerCount));
    statusBar()->showMessage(QString("Таймер: тик #%1").arg(m_timerCount), 900);
}

void MainWindow::onUniversalButtonHandler() {
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    log(QString("[Универсальный слот] sender() = \"%1\"").arg(btn->text()));
    m_labelStatus->setText("Последняя нажатая: " + btn->text());
}

void MainWindow::onButtonRedClicked() {
    log("[onButtonRedClicked] → PaintWidget.setColor(красный)");
    m_paintWidget->setColor(QColor(200, 60, 60));
    m_labelStatus->setStyleSheet("background:#ffcccc;");
}

void MainWindow::onButtonGreenClicked() {
    log("[onButtonGreenClicked] → PaintWidget.setColor(зелёный)");
    m_paintWidget->setColor(QColor(60, 160, 80));
    m_labelStatus->setStyleSheet("background:#ccffcc;");
}

void MainWindow::onButtonBlueClicked() {
    log("[onButtonBlueClicked] → PaintWidget.setColor(синий)");
    m_paintWidget->setColor(QColor(60, 100, 200));
    m_labelStatus->setStyleSheet("background:#ccccff;");
}

void MainWindow::onComboChanged(int index) {
    log(QString("QComboBox::currentIndexChanged → %1 '%2' → выделяю строку в QListWidget")
        .arg(index).arg(m_comboBox->currentText()));
    m_listWidget->setCurrentRow(index % m_listWidget->count());
}

void MainWindow::onCheckBoxToggled(bool checked) {
    QCheckBox* cb = qobject_cast<QCheckBox*>(sender());
    log(QString("QCheckBox::toggled '%1' = %2 → меняю шрифт QLineEdit")
        .arg(cb->text()).arg(checked ? "вкл" : "выкл"));
    QFont f = m_lineEdit->font();
    f.setBold(m_checkBold->isChecked());
    f.setItalic(m_checkItalic->isChecked());
    m_lineEdit->setFont(f);
}

void MainWindow::onRadioToggled(bool checked) {
    if (!checked) return;
    QRadioButton* rb = qobject_cast<QRadioButton*>(sender());
    log(QString("QRadioButton::toggled '%1' → меняю размер шрифта QLineEdit").arg(rb->text()));
    QFont f = m_lineEdit->font();
    if (m_radioSmall->isChecked())  f.setPointSize(9);
    else if (m_radioMedium->isChecked()) f.setPointSize(12);
    else                                 f.setPointSize(16);
    m_lineEdit->setFont(f);
}

void MainWindow::onSliderValueChanged(int value) {
    m_labelSlider->setText(QString("QSlider: %1").arg(value));
    m_progressBar->setValue(value);
    log(QString("QSlider::valueChanged → %1 → QProgressBar обновлён").arg(value));
}

void MainWindow::onListItemClicked(QListWidgetItem* item) {
    log(QString("QListWidget::itemClicked → '%1' → PaintWidget.setText").arg(item->text()));
    m_paintWidget->setText(item->text());
}

void MainWindow::onTabChanged(int index) {
    log(QString("QTabWidget::currentChanged → вкладка #%1 '%2'")
        .arg(index).arg(m_tabWidget->tabText(index)));
}

void MainWindow::onLineEditTextChanged(const QString& text) {
    log(QString("QLineEdit::textChanged → \"%1\" → кнопка Синий %2")
        .arg(text).arg(text.isEmpty() ? "заблокирована" : "активна"));
    m_btnBlue->setEnabled(!text.isEmpty());
}

void MainWindow::onSpinBoxChanged(int value) {
    log(QString("QSpinBox::valueChanged → %1 → QProgressBar обновлён").arg(value));
    m_progressBar->setValue(value);
}

void MainWindow::onMenuAbout() {
    log("[Меню] Справка → О программе");
    QMessageBox::information(this, "О программе",
        "Лабораторная работа №1\nQt Widgets — Visual Studio 2022\n\n"
        "Компоненты: QPushButton, QLabel, QLineEdit, QTextEdit,\n"
        "QComboBox, QCheckBox, QRadioButton, QSlider, QProgressBar,\n"
        "QListWidget, QTabWidget, QGroupBox, QSpinBox, QTimer,\n"
        "QMenuBar, QStatusBar, QScrollArea, QSplitter, QFrame,\n"
        "PaintWidget (custom QWidget).");
}

void MainWindow::onMenuClear() {
    m_logEdit->clear();
    log("Лог очищен.");
}

void MainWindow::onMenuToggleTimer() {
    m_timerRunning = !m_timerRunning;
    if (m_timerRunning) {
        m_timer->start();
        m_actionToggleTimer->setText("⏹ Остановить таймер");
        log("QTimer запущен (интервал 1000 мс)");
    }
    else {
        m_timer->stop();
        m_actionToggleTimer->setText("▶ Запустить таймер");
        log("QTimer остановлен");
    }
}
