#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_QtWidgetsApplication1.h"
#include <QTimer>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QRadioButton>
#include <QSlider>
#include <QProgressBar>
#include <QListWidget>
#include <QTabWidget>
#include <QGroupBox>
#include <QSpinBox>
#include <QStatusBar>
#include <QMenuBar>
#include <QSplitter>
#include <QScrollArea>
#include <QFrame>
#include <QPainter>

// Кастомный виджет для демонстрации события paintEvent
class PaintWidget : public QWidget {
    Q_OBJECT
public:
    explicit PaintWidget(QWidget* parent = nullptr);
    void setColor(const QColor& color);
    void setText(const QString& text);
protected:
    void paintEvent(QPaintEvent* event) override;
private:
    QColor  m_color;
    QString m_text;
    int     m_repaintCount;
};

// Главное окно
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    // События/обработчики (override)
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    bool eventFilter(QObject* obj, QEvent* event) override;

private slots:
    // Сигналы/слоты
    void onTimerTick();
    void onUniversalButtonHandler();      // один слот — три кнопки
    void onButtonRedClicked();
    void onButtonGreenClicked();
    void onButtonBlueClicked();
    void onComboChanged(int index);
    void onCheckBoxToggled(bool checked);
    void onRadioToggled(bool checked);
    void onSliderValueChanged(int value);
    void onListItemClicked(QListWidgetItem* item);
    void onTabChanged(int index);
    void onLineEditTextChanged(const QString& text);
    void onSpinBoxChanged(int value);
    void onMenuAbout();
    void onMenuClear();
    void onMenuToggleTimer();

private:
    void setupMenu();
    void setupUI();
    void setupConnections();
    void log(const QString& message);

    // Виджеты
    QSplitter* m_splitter;
    QTabWidget* m_tabWidget;

    // Вкладка 1
    QGroupBox* m_groupButtons;
    QPushButton* m_btnRed;
    QPushButton* m_btnGreen;
    QPushButton* m_btnBlue;
    QPushButton* m_btnCallGreen;
    QLabel* m_labelStatus;
    QLineEdit* m_lineEdit;
    QScrollArea* m_scrollArea;
    QWidget* m_dynamicArea;
    int           m_dynCount;

    // Вкладка 2
    QComboBox* m_comboBox;
    QCheckBox* m_checkBold;
    QCheckBox* m_checkItalic;
    QRadioButton* m_radioSmall;
    QRadioButton* m_radioMedium;
    QRadioButton* m_radioLarge;
    QListWidget* m_listWidget;
    QSpinBox* m_spinBox;
    QFrame* m_separator;

    // Вкладка 3
    QSlider* m_slider;
    QProgressBar* m_progressBar;
    QLabel* m_labelSlider;
    PaintWidget* m_paintWidget;

    // Правая панель
    QTextEdit* m_logEdit;
    QLabel* m_labelSize;

    // Таймер
    QTimer* m_timer;
    int           m_timerCount;
    bool          m_timerRunning;

    // Меню
    QAction* m_actionAbout;
    QAction* m_actionClear;
    QAction* m_actionToggleTimer;
};
