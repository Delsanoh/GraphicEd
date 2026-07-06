#include "MainWindow.h"
#include "CanvasWidget.h"
#include "ShapeProperties.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QDialog>
#include <QTextEdit>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QToolBar>
#include <QComboBox>
#include <QSpinBox>
#include <QColorDialog>
#include <QToolButton>
#include <QDockWidget>
#include <QKeySequence>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    setupUI();
    setupMenuBar();
    setupToolBar();
    setupDockWidgets();

    setWindowTitle("Векторный редактор");
    resize(1400, 750);
    setMinimumSize(1000, 600);

    QGraphicsOpacityEffect* opacity = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(opacity);
    QPropertyAnimation* fade = new QPropertyAnimation(opacity, "opacity");
    fade->setDuration(400);
    fade->setStartValue(0.0);
    fade->setEndValue(1.0);
    fade->setEasingCurve(QEasingCurve::OutCubic);
    fade->start(QAbstractAnimation::DeleteWhenStopped);
}

MainWindow::~MainWindow() {}

void MainWindow::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && event->position().y() < 45) {
        m_dragging = true;
        m_dragStart = event->globalPosition().toPoint() - frameGeometry().topLeft();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent* event)
{
    if (m_dragging) {
        move(event->globalPosition().toPoint() - m_dragStart);
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent* event)
{
    Q_UNUSED(event);
    m_dragging = false;
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    if (m_canvas->isModified()) {
        QMessageBox::StandardButton reply = QMessageBox::question(
            this, "Сохранение",
            "Есть несохранённые изменения. Сохранить перед выходом?",
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel
            );
        if (reply == QMessageBox::Yes) {
            m_canvas->saveScene();
        } else if (reply == QMessageBox::Cancel) {
            event->ignore();
            return;
        }
    }
    event->accept();
}

void MainWindow::setupUI()
{
    setStyleSheet(
        "QMainWindow { background: transparent; }"
        "QWidget#glassContainer {"
        "   background: rgba(18, 40, 34, 0.95);"
        "   border-radius: 24px;"
        "   border: 1px solid rgba(100, 200, 150, 0.1);"
        "}"
        "QLabel { color: rgba(180, 220, 200, 0.5); }"
        "QPushButton {"
        "   background: rgba(255,255,255,0.04);"
        "   color: #8ab8aa;"
        "   border: none;"
        "   border-radius: 8px;"
        "   padding: 4px 12px;"
        "   font-size: 14px;"
        "}"
        "QPushButton:hover { background: rgba(100, 200, 150, 0.08); color: #d4ede8; }"
        "QToolBar {"
        "   background: rgba(18, 40, 34, 0.6);"
        "   border: 1px solid rgba(100, 200, 150, 0.1);"
        "   border-radius: 12px;"
        "   padding: 4px 8px;"
        "   spacing: 4px;"
        "}"
        "QToolBar QToolButton {"
        "   background: rgba(255,255,255,0.05);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.12);"
        "   border-radius: 6px;"
        "   padding: 4px 8px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolBar QToolButton:hover { background: rgba(100, 200, 150, 0.15); border: 1px solid rgba(100, 200, 150, 0.3); }"
        "QToolBar QToolButton:checked { background: rgba(100, 200, 150, 0.25); border: 1px solid #66bb8a; }"
        "QToolBar QToolButton:disabled { color: rgba(180,220,200,0.2); border: 1px solid rgba(100, 200, 150, 0.05); }"
        "QComboBox {"
        "   background: rgba(18, 40, 34, 0.6);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   padding: 3px 8px;"
        "   font-size: 12px;"
        "}"
        "QComboBox::drop-down { border: none; width: 20px; }"
        "QComboBox QAbstractItemView {"
        "   background: #1a2e2a;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   color: #d4ede8;"
        "   selection-background-color: rgba(100, 200, 150, 0.2);"
        "}"
        "QSpinBox {"
        "   background: rgba(18, 40, 34, 0.6);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   padding: 3px 4px;"
        "   font-size: 12px;"
        "}"
        "QSpinBox::up-button, QSpinBox::down-button {"
        "   background: transparent;"
        "   border: none;"
        "   color: #8ab8aa;"
        "   width: 16px;"
        "}"
        "QSpinBox::up-button:hover, QSpinBox::down-button:hover {"
        "   background: rgba(100, 200, 150, 0.1);"
        "   border-radius: 3px;"
        "}"
        "QDockWidget {"
        "   background: rgba(18, 40, 34, 0.8);"
        "   border: 1px solid rgba(100, 200, 150, 0.05);"
        "   border-radius: 12px;"
        "}"
        "QDockWidget::title {"
        "   background: transparent;"
        "   color: #8ab8aa;"
        "   padding: 4px 8px;"
        "}"
        "QMenuBar {"
        "   background: rgba(18, 40, 34, 0.6);"
        "   color: rgba(200, 230, 220, 0.7);"
        "   font-size: 12px;"
        "   padding: 2px 8px;"
        "   border-radius: 8px;"
        "   border: 1px solid rgba(100, 200, 150, 0.08);"
        "}"
        "QMenuBar::item:selected {"
        "   background: rgba(100, 200, 150, 0.12);"
        "   color: #d4ede8;"
        "   border-radius: 4px;"
        "}"
        "QMenu {"
        "   background: rgba(18, 40, 34, 0.9);"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 8px;"
        "   padding: 4px;"
        "}"
        "QMenu::item {"
        "   color: #d4ede8;"
        "   padding: 4px 24px 4px 12px;"
        "   border-radius: 4px;"
        "}"
        "QMenu::item:selected {"
        "   background: rgba(100, 200, 150, 0.12);"
        "}"
        "QMenu::separator {"
        "   height: 1px;"
        "   background: rgba(100, 200, 150, 0.06);"
        "   margin: 4px 8px;"
        "}"
        );

    QWidget* glass = new QWidget(this);
    glass->setObjectName("glassContainer");
    setCentralWidget(glass);

    QVBoxLayout* mainLayout = new QVBoxLayout(glass);
    mainLayout->setSpacing(4);
    mainLayout->setContentsMargins(16, 8, 16, 12);

    QHBoxLayout* header = new QHBoxLayout();
    header->setSpacing(8);

    QLabel* icon = new QLabel("✎");
    icon->setStyleSheet("color: #66bb8a; font-size: 18px; font-weight: 300;");
    header->addWidget(icon);

    QLabel* title = new QLabel("Векторный редактор");
    title->setStyleSheet("font-size: 15px; font-weight: 400; color: #d4ede8;");
    header->addWidget(title);

    header->addStretch();

    QPushButton* helpBtn = new QPushButton("❓");
    helpBtn->setFixedSize(28, 28);
    helpBtn->setCursor(Qt::PointingHandCursor);
    connect(helpBtn, &QPushButton::clicked, this, &MainWindow::showHelp);
    header->addWidget(helpBtn);

    QPushButton* minBtn = new QPushButton("−");
    minBtn->setFixedSize(28, 28);
    minBtn->setCursor(Qt::PointingHandCursor);
    minBtn->setStyleSheet("font-size: 18px; font-weight: 300;");
    connect(minBtn, &QPushButton::clicked, this, &MainWindow::showMinimized);
    header->addWidget(minBtn);

    QPushButton* closeBtn = new QPushButton("✕");
    closeBtn->setFixedSize(28, 28);
    closeBtn->setCursor(Qt::PointingHandCursor);
    closeBtn->setStyleSheet("QPushButton:hover { background: #e06060; color: white; }");
    connect(closeBtn, &QPushButton::clicked, this, &MainWindow::close);
    header->addWidget(closeBtn);

    mainLayout->addLayout(header);

    QFrame* line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background: rgba(100, 200, 150, 0.06); max-height: 1px;");
    mainLayout->addWidget(line);

    m_canvas = new CanvasWidget(this);
    mainLayout->addWidget(m_canvas, 1);

    connect(m_canvas, &CanvasWidget::statusChanged, this, &MainWindow::updateStatus);
    connect(m_canvas, &CanvasWidget::historyChanged, this, &MainWindow::updateUndoRedoState);
    connect(m_canvas, &CanvasWidget::shapeSelected, this, &MainWindow::updateProperties);

    QHBoxLayout* statusLayout = new QHBoxLayout();
    statusLayout->setContentsMargins(4, 2, 4, 2);

    m_statusLabel = new QLabel("● Готов");
    m_statusLabel->setStyleSheet("color: rgba(180,220,200,0.2); font-size: 11px;");
    statusLayout->addWidget(m_statusLabel);

    statusLayout->addStretch();
    mainLayout->addLayout(statusLayout);
}

void MainWindow::setupMenuBar()
{
    QMenuBar* menuBar = new QMenuBar(this);
    menuBar->setFixedHeight(28);
    menuBar->setStyleSheet(
        "QMenuBar {"
        "   background: transparent;"
        "   color: rgba(180, 220, 200, 0.5);"
        "   font-size: 12px;"
        "   padding: 2px 8px;"
        "}"
        "QMenuBar::item:selected {"
        "   background: rgba(100, 200, 150, 0.08);"
        "   color: #d4ede8;"
        "   border-radius: 4px;"
        "}"
        "QMenu {"
        "   background: #1a2e2a;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 8px;"
        "   padding: 4px;"
        "}"
        "QMenu::item {"
        "   color: #d4ede8;"
        "   padding: 4px 24px 4px 12px;"
        "   border-radius: 4px;"
        "}"
        "QMenu::item:selected {"
        "   background: rgba(100, 200, 150, 0.15);"
        "}"
        "QMenu::separator {"
        "   height: 1px;"
        "   background: rgba(100, 200, 150, 0.06);"
        "   margin: 4px 8px;"
        "}"
        );

    // Файл
    QMenu* fileMenu = menuBar->addMenu("Файл");

    QAction* saveAction = new QAction("Сохранить", this);
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, m_canvas, &CanvasWidget::saveScene);
    fileMenu->addAction(saveAction);

    QAction* loadAction = new QAction("Загрузить", this);
    loadAction->setShortcut(QKeySequence::Open);
    connect(loadAction, &QAction::triggered, m_canvas, &CanvasWidget::loadScene);
    fileMenu->addAction(loadAction);

    fileMenu->addSeparator();

    m_exportAction = new QAction("Экспорт в PNG", this);
    m_exportAction->setShortcut(QKeySequence("Ctrl+E"));
    connect(m_exportAction, &QAction::triggered, this, &MainWindow::exportPNG);
    fileMenu->addAction(m_exportAction);

    fileMenu->addSeparator();

    QAction* exitAction = new QAction("Выход", this);
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &MainWindow::close);
    fileMenu->addAction(exitAction);

    // Правка
    QMenu* editMenu = menuBar->addMenu("Правка");

    m_undoAction = new QAction("Отменить", this);
    m_undoAction->setShortcut(QKeySequence::Undo);
    m_undoAction->setEnabled(false);
    connect(m_undoAction, &QAction::triggered, this, &MainWindow::undo);
    editMenu->addAction(m_undoAction);

    m_redoAction = new QAction("Повторить", this);
    m_redoAction->setShortcut(QKeySequence::Redo);
    m_redoAction->setEnabled(false);
    connect(m_redoAction, &QAction::triggered, this, &MainWindow::redo);
    editMenu->addAction(m_redoAction);

    editMenu->addSeparator();

    m_copyAction = new QAction("Копировать", this);
    m_copyAction->setShortcut(QKeySequence::Copy);
    connect(m_copyAction, &QAction::triggered, this, &MainWindow::copy);
    editMenu->addAction(m_copyAction);

    m_pasteAction = new QAction("Вставить", this);
    m_pasteAction->setShortcut(QKeySequence::Paste);
    connect(m_pasteAction, &QAction::triggered, this, &MainWindow::paste);
    editMenu->addAction(m_pasteAction);

    editMenu->addSeparator();

    QAction* deleteAction = new QAction("Удалить выделенное", this);
    deleteAction->setShortcut(QKeySequence::Delete);
    connect(deleteAction, &QAction::triggered, m_canvas, &CanvasWidget::deleteSelected);
    editMenu->addAction(deleteAction);

    QAction* clearAction = new QAction("Очистить всё", this);
    clearAction->setShortcut(QKeySequence("Ctrl+Shift+Delete"));
    connect(clearAction, &QAction::triggered, this, &MainWindow::clearAll);
    editMenu->addAction(clearAction);

    editMenu->addSeparator();

    // Слои
    QMenu* layerMenu = editMenu->addMenu("Слои");

    QAction* upAction = new QAction("Поднять выше", this);
    upAction->setShortcut(QKeySequence("Ctrl+Up"));
    connect(upAction, &QAction::triggered, this, &MainWindow::moveLayerUp);
    layerMenu->addAction(upAction);

    QAction* downAction = new QAction("Опустить ниже", this);
    downAction->setShortcut(QKeySequence("Ctrl+Down"));
    connect(downAction, &QAction::triggered, this, &MainWindow::moveLayerDown);
    layerMenu->addAction(downAction);

    layerMenu->addSeparator();

    QAction* topAction = new QAction("На передний план", this);
    topAction->setShortcut(QKeySequence("Ctrl+Shift+Up"));
    connect(topAction, &QAction::triggered, this, &MainWindow::moveLayerTop);
    layerMenu->addAction(topAction);

    QAction* bottomAction = new QAction("На задний план", this);
    bottomAction->setShortcut(QKeySequence("Ctrl+Shift+Down"));
    connect(bottomAction, &QAction::triggered, this, &MainWindow::moveLayerBottom);
    layerMenu->addAction(bottomAction);

    // Вид
    QMenu* viewMenu = menuBar->addMenu("Вид");

    m_gridAction = new QAction("Сетка", this);
    m_gridAction->setCheckable(true);
    m_gridAction->setChecked(true);
    m_gridAction->setShortcut(QKeySequence("Ctrl+G"));
    connect(m_gridAction, &QAction::toggled, this, &MainWindow::toggleGrid);
    viewMenu->addAction(m_gridAction);

    m_snapAction = new QAction("Привязка к сетке", this);
    m_snapAction->setCheckable(true);
    m_snapAction->setChecked(false);
    m_snapAction->setShortcut(QKeySequence("Ctrl+Shift+G"));
    connect(m_snapAction, &QAction::toggled, this, &MainWindow::toggleSnap);
    viewMenu->addAction(m_snapAction);

    viewMenu->addSeparator();

    QMenu* zoomMenu = viewMenu->addMenu("Масштаб");

    m_zoomInAction = new QAction("Увеличить", this);
    m_zoomInAction->setShortcut(QKeySequence("Ctrl++"));
    connect(m_zoomInAction, &QAction::triggered, [this]() { m_canvas->setZoom(m_canvas->zoom() + 10); });
    zoomMenu->addAction(m_zoomInAction);

    m_zoomOutAction = new QAction("Уменьшить", this);
    m_zoomOutAction->setShortcut(QKeySequence("Ctrl+-"));
    connect(m_zoomOutAction, &QAction::triggered, [this]() { m_canvas->setZoom(m_canvas->zoom() - 10); });
    zoomMenu->addAction(m_zoomOutAction);

    m_zoomResetAction = new QAction("100%", this);
    m_zoomResetAction->setShortcut(QKeySequence("Ctrl+0"));
    connect(m_zoomResetAction, &QAction::triggered, [this]() { m_canvas->setZoom(100); });
    zoomMenu->addAction(m_zoomResetAction);

    // Справка
    QMenu* helpMenu = menuBar->addMenu("Справка");

    QAction* helpAction = new QAction("Краткая справка", this);
    helpAction->setShortcut(QKeySequence::HelpContents);
    connect(helpAction, &QAction::triggered, this, &MainWindow::showHelp);
    helpMenu->addAction(helpAction);

    helpMenu->addSeparator();

    QAction* aboutAction = new QAction("О программе", this);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
    helpMenu->addAction(aboutAction);

    setMenuBar(menuBar);
}

void MainWindow::setupToolBar()
{
    QToolBar* toolBar = new QToolBar(this);
    toolBar->setFloatable(false);
    toolBar->setMovable(false);
    toolBar->setFixedHeight(38);
    addToolBar(Qt::TopToolBarArea, toolBar);

    QLabel* toolsLabel = new QLabel("Инструменты:");
    toolsLabel->setStyleSheet("color: #8ab8aa; font-size: 12px; padding: 0 4px;");
    toolBar->addWidget(toolsLabel);

    // Select
    m_selectBtn = new QToolButton();
    m_selectBtn->setText("Выд");
    m_selectBtn->setToolTip("Выделение и изменение размера (Ctrl+1)");
    m_selectBtn->setCheckable(true);
    m_selectBtn->setChecked(true);
    m_selectBtn->setFixedSize(40, 30);
    m_selectBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        "QToolButton:checked {"
        "   background: rgba(100, 200, 150, 0.25);"
        "   border: 1px solid #66bb8a;"
        "}"
        );
    connect(m_selectBtn, &QToolButton::clicked, [this]() {
        m_canvas->setToolMode(CanvasWidget::ToolMode::Select);
        m_moveBtn->setChecked(false);
        m_drawBtn->setChecked(false);
    });
    toolBar->addWidget(m_selectBtn);

    // Move
    m_moveBtn = new QToolButton();
    m_moveBtn->setText("Пер");
    m_moveBtn->setToolTip("Перемещение объектов (Ctrl+2)");
    m_moveBtn->setCheckable(true);
    m_moveBtn->setFixedSize(40, 30);
    m_moveBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        "QToolButton:checked {"
        "   background: rgba(100, 200, 150, 0.25);"
        "   border: 1px solid #66bb8a;"
        "}"
        );
    connect(m_moveBtn, &QToolButton::clicked, [this]() {
        m_canvas->setToolMode(CanvasWidget::ToolMode::Move);
        m_selectBtn->setChecked(false);
        m_drawBtn->setChecked(false);
    });
    toolBar->addWidget(m_moveBtn);

    // Draw
    m_drawBtn = new QToolButton();
    m_drawBtn->setText("Рис");
    m_drawBtn->setToolTip("Рисование фигур (Ctrl+3)");
    m_drawBtn->setCheckable(true);
    m_drawBtn->setFixedSize(40, 30);
    m_drawBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        "QToolButton:checked {"
        "   background: rgba(100, 200, 150, 0.25);"
        "   border: 1px solid #66bb8a;"
        "}"
        );
    connect(m_drawBtn, &QToolButton::clicked, [this]() {
        m_canvas->setToolMode(CanvasWidget::ToolMode::Draw);
        m_selectBtn->setChecked(false);
        m_moveBtn->setChecked(false);
    });
    toolBar->addWidget(m_drawBtn);

    toolBar->addSeparator();

    QLabel* shapeLabel = new QLabel("Фигура:");
    shapeLabel->setStyleSheet("color: #8ab8aa; font-size: 12px; padding: 0 4px;");
    toolBar->addWidget(shapeLabel);

    QComboBox* shapeCombo = new QComboBox();
    shapeCombo->addItems({"Линия", "Прямоуг", "Эллипс", "Окруж", "Многоуг", "Свобод"});
    shapeCombo->setCurrentIndex(1);
    shapeCombo->setFixedWidth(80);
    shapeCombo->setStyleSheet(
        "QComboBox {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   padding: 3px 6px;"
        "   font-size: 11px;"
        "}"
        "QComboBox::drop-down { border: none; width: 16px; }"
        "QComboBox QAbstractItemView {"
        "   background: #1a2e2a;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   color: #d4ede8;"
        "   selection-background-color: rgba(100, 200, 150, 0.2);"
        "}"
        );
    connect(shapeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            m_canvas, &CanvasWidget::setShapeType);
    toolBar->addWidget(shapeCombo);

    toolBar->addSeparator();

    // Color
    QToolButton* colorBtn = new QToolButton();
    colorBtn->setText("Цвет");
    colorBtn->setToolTip("Цвет линии");
    colorBtn->setFixedSize(45, 30);
    colorBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        );
    connect(colorBtn, &QToolButton::clicked, [this, colorBtn]() {
        QColor color = QColorDialog::getColor(m_canvas->strokeColor(), this, "Выберите цвет линии");
        if (color.isValid()) {
            m_canvas->setStrokeColor(color);
            QString style = QString(
                                "QToolButton {"
                                "   background: rgba(255,255,255,0.08);"
                                "   color: %1;"
                                "   border: 2px solid %1;"
                                "   border-radius: 6px;"
                                "   font-size: 11px;"
                                "   font-weight: bold;"
                                "}"
                                ).arg(color.name());
            colorBtn->setStyleSheet(style);
        }
    });
    toolBar->addWidget(colorBtn);

    // Width
    QSpinBox* widthSpin = new QSpinBox();
    widthSpin->setRange(1, 20);
    widthSpin->setValue(2);
    widthSpin->setFixedWidth(45);
    widthSpin->setToolTip("Толщина линии");
    widthSpin->setStyleSheet(
        "QSpinBox {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   padding: 2px 4px;"
        "   font-size: 11px;"
        "}"
        "QSpinBox::up-button, QSpinBox::down-button {"
        "   background: transparent;"
        "   border: none;"
        "   color: #8ab8aa;"
        "   width: 14px;"
        "}"
        "QSpinBox::up-button:hover, QSpinBox::down-button:hover {"
        "   background: rgba(100, 200, 150, 0.1);"
        "   border-radius: 3px;"
        "}"
        );
    connect(widthSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            m_canvas, &CanvasWidget::setStrokeWidth);
    toolBar->addWidget(widthSpin);

    toolBar->addSeparator();

    // Undo
    QToolButton* undoBtn = new QToolButton();
    undoBtn->setText("←");
    undoBtn->setToolTip("Отменить (Ctrl+Z)");
    undoBtn->setFixedSize(30, 30);
    undoBtn->setEnabled(false);
    undoBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 16px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover:enabled {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        "QToolButton:disabled {"
        "   color: rgba(180,220,200,0.2);"
        "   border: 1px solid rgba(100, 200, 150, 0.05);"
        "}"
        );
    connect(undoBtn, &QToolButton::clicked, this, &MainWindow::undo);
    toolBar->addWidget(undoBtn);

    // Redo
    QToolButton* redoBtn = new QToolButton();
    redoBtn->setText("→");
    redoBtn->setToolTip("Повторить (Ctrl+Y)");
    redoBtn->setFixedSize(30, 30);
    redoBtn->setEnabled(false);
    redoBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 16px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover:enabled {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        "QToolButton:disabled {"
        "   color: rgba(180,220,200,0.2);"
        "   border: 1px solid rgba(100, 200, 150, 0.05);"
        "}"
        );
    connect(redoBtn, &QToolButton::clicked, this, &MainWindow::redo);
    toolBar->addWidget(redoBtn);

    connect(m_undoAction, &QAction::enabledChanged, undoBtn, &QToolButton::setEnabled);
    connect(m_redoAction, &QAction::enabledChanged, redoBtn, &QToolButton::setEnabled);

    toolBar->addSeparator();

    // Copy
    QToolButton* copyBtn = new QToolButton();
    copyBtn->setText("Коп");
    copyBtn->setToolTip("Копировать (Ctrl+C)");
    copyBtn->setFixedSize(40, 30);
    copyBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        );
    connect(copyBtn, &QToolButton::clicked, this, &MainWindow::copy);
    toolBar->addWidget(copyBtn);

    // Paste
    QToolButton* pasteBtn = new QToolButton();
    pasteBtn->setText("Вст");
    pasteBtn->setToolTip("Вставить (Ctrl+V)");
    pasteBtn->setFixedSize(40, 30);
    pasteBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        );
    connect(pasteBtn, &QToolButton::clicked, this, &MainWindow::paste);
    toolBar->addWidget(pasteBtn);

    toolBar->addSeparator();

    // Delete
    QToolButton* deleteBtn = new QToolButton();
    deleteBtn->setText("Удал");
    deleteBtn->setToolTip("Удалить выделенное (Delete)");
    deleteBtn->setFixedSize(45, 30);
    deleteBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(255, 100, 100, 0.15);"
        "   border: 1px solid rgba(255, 100, 100, 0.3);"
        "}"
        );
    connect(deleteBtn, &QToolButton::clicked, m_canvas, &CanvasWidget::deleteSelected);
    toolBar->addWidget(deleteBtn);

    // Clear
    QToolButton* clearBtn = new QToolButton();
    clearBtn->setText("Оч");
    clearBtn->setToolTip("Очистить всё");
    clearBtn->setFixedSize(35, 30);
    clearBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(255, 80, 80, 0.15);"
        "   border: 1px solid rgba(255, 80, 80, 0.3);"
        "}"
        );
    connect(clearBtn, &QToolButton::clicked, this, &MainWindow::clearAll);
    toolBar->addWidget(clearBtn);

    toolBar->addSeparator();

    // Zoom
    QToolButton* zoomInBtn = new QToolButton();
    zoomInBtn->setText("+");
    zoomInBtn->setToolTip("Увеличить (Ctrl++)");
    zoomInBtn->setFixedSize(30, 30);
    zoomInBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        );
    connect(zoomInBtn, &QToolButton::clicked, [this]() { m_canvas->setZoom(m_canvas->zoom() + 10); });
    toolBar->addWidget(zoomInBtn);

    QToolButton* zoomOutBtn = new QToolButton();
    zoomOutBtn->setText("−");
    zoomOutBtn->setToolTip("Уменьшить (Ctrl+-)");
    zoomOutBtn->setFixedSize(30, 30);
    zoomOutBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 18px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        );
    connect(zoomOutBtn, &QToolButton::clicked, [this]() { m_canvas->setZoom(m_canvas->zoom() - 10); });
    toolBar->addWidget(zoomOutBtn);

    QToolButton* zoomResetBtn = new QToolButton();
    zoomResetBtn->setText("100%");
    zoomResetBtn->setToolTip("100% (Ctrl+0)");
    zoomResetBtn->setFixedSize(45, 30);
    zoomResetBtn->setStyleSheet(
        "QToolButton {"
        "   background: rgba(255,255,255,0.08);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.15);"
        "   border-radius: 6px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QToolButton:hover {"
        "   background: rgba(100, 200, 150, 0.15);"
        "   border: 1px solid rgba(100, 200, 150, 0.3);"
        "}"
        );
    connect(zoomResetBtn, &QToolButton::clicked, [this]() { m_canvas->setZoom(100); });
    toolBar->addWidget(zoomResetBtn);

    // Горячие клавиши для инструментов
    QAction* selectAction = new QAction(this);
    selectAction->setShortcut(QKeySequence("Ctrl+1"));
    connect(selectAction, &QAction::triggered, [this]() { m_selectBtn->click(); });
    addAction(selectAction);

    QAction* moveAction = new QAction(this);
    moveAction->setShortcut(QKeySequence("Ctrl+2"));
    connect(moveAction, &QAction::triggered, [this]() { m_moveBtn->click(); });
    addAction(moveAction);

    QAction* drawAction = new QAction(this);
    drawAction->setShortcut(QKeySequence("Ctrl+3"));
    connect(drawAction, &QAction::triggered, [this]() { m_drawBtn->click(); });
    addAction(drawAction);
}

void MainWindow::setupDockWidgets()
{
    QDockWidget* dock = new QDockWidget("Свойства фигуры", this);
    dock->setObjectName("propertiesDock");
    dock->setAllowedAreas(Qt::RightDockWidgetArea | Qt::LeftDockWidgetArea);
    dock->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable);

    m_properties = new ShapeProperties(m_canvas, dock);
    dock->setWidget(m_properties);

    addDockWidget(Qt::RightDockWidgetArea, dock);
}

void MainWindow::updateStatus(const QString& text, const QString& color)
{
    m_statusLabel->setText("● " + text);
    m_statusLabel->setStyleSheet("color: " + color + "; font-size: 11px;");
}

void MainWindow::undo()
{
    m_canvas->undo();
}

void MainWindow::redo()
{
    m_canvas->redo();
}

void MainWindow::updateUndoRedoState(bool canUndo, bool canRedo)
{
    if (m_undoAction) m_undoAction->setEnabled(canUndo);
    if (m_redoAction) m_redoAction->setEnabled(canRedo);
}

void MainWindow::copy()
{
    m_canvas->copy();
}

void MainWindow::paste()
{
    m_canvas->paste();
}

void MainWindow::exportPNG()
{
    m_canvas->exportPNG();
}

void MainWindow::toggleGrid(bool enabled)
{
    m_canvas->setGridEnabled(enabled);
    updateStatus(enabled ? "Сетка включена" : "Сетка выключена",
                 enabled ? "#66bb8a" : "rgba(180,220,200,0.2)");
}

void MainWindow::toggleSnap(bool enabled)
{
    m_canvas->setSnapEnabled(enabled);
}

void MainWindow::clearAll()
{
    m_canvas->clearAll();
}

void MainWindow::moveLayerUp()
{
    Scene* scene = m_canvas->getScene();
    if (scene && scene->selectedShape()) {
        int idx = scene->selectedIndex();
        scene->moveShapeUp(idx);
        updateStatus("● Слой поднят", "#66bb8a");
    }
}

void MainWindow::moveLayerDown()
{
    Scene* scene = m_canvas->getScene();
    if (scene && scene->selectedShape()) {
        int idx = scene->selectedIndex();
        scene->moveShapeDown(idx);
        updateStatus("● Слой опущен", "#66bb8a");
    }
}

void MainWindow::moveLayerTop()
{
    Scene* scene = m_canvas->getScene();
    if (scene && scene->selectedShape()) {
        int idx = scene->selectedIndex();
        scene->moveShapeToTop(idx);
        updateStatus("● На передний план", "#66bb8a");
    }
}

void MainWindow::moveLayerBottom()
{
    Scene* scene = m_canvas->getScene();
    if (scene && scene->selectedShape()) {
        int idx = scene->selectedIndex();
        scene->moveShapeToBottom(idx);
        updateStatus("● На задний план", "#66bb8a");
    }
}

void MainWindow::updateProperties(Shape* shape)
{
    if (m_properties) {
        m_properties->updateProperties();
    }
}

void MainWindow::showHelp()
{
    QDialog dialog(this);
    dialog.setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    dialog.setWindowModality(Qt::ApplicationModal);
    dialog.setStyleSheet(
        "QDialog {"
        "   background: #1a2e2a;"
        "   border-radius: 12px;"
        "   border: 1px solid rgba(100, 200, 150, 0.2);"
        "   min-width: 500px;"
        "   max-width: 600px;"
        "}"
        "QLabel { color: #d4ede8; }"
        "QTextEdit {"
        "   background: rgba(15, 35, 30, 0.4);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.08);"
        "   border-radius: 10px;"
        "   padding: 12px;"
        "   font-size: 13px;"
        "   line-height: 1.6;"
        "   font-family: 'Consolas', monospace;"
        "}"
        "QPushButton {"
        "   background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "       stop:0 #66bb8a, stop:1 #88d4a8);"
        "   color: #0d1f1a;"
        "   border: none;"
        "   border-radius: 8px;"
        "   padding: 6px 20px;"
        "   font-size: 13px;"
        "   font-weight: 600;"
        "}"
        "QPushButton:hover { background: #55aa7a; }"
        );

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->setSpacing(12);
    layout->setContentsMargins(20, 16, 20, 16);

    QHBoxLayout* header = new QHBoxLayout();
    QLabel* title = new QLabel("Справка");
    title->setStyleSheet("font-size: 16px; font-weight: 600; color: #d4ede8;");
    header->addWidget(title);
    header->addStretch();

    QPushButton* closeBtn = new QPushButton("✕");
    closeBtn->setFixedSize(28, 28);
    closeBtn->setStyleSheet("background: transparent; color: #8ab8aa;");
    connect(closeBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    header->addWidget(closeBtn);
    layout->addLayout(header);

    QTextEdit* helpText = new QTextEdit();
    helpText->setReadOnly(true);
    helpText->setPlainText(
        "Управление:\n"
        "  Ctrl+1    режим выделения\n"
        "  Ctrl+2    режим перемещения\n"
        "  Ctrl+3    режим рисования\n"
        "  Ctrl+Z    отменить\n"
        "  Ctrl+Y    повторить\n"
        "  Ctrl+C    копировать\n"
        "  Ctrl+V    вставить\n"
        "  Ctrl+E    экспорт в PNG\n"
        "  Delete    удалить выделенное\n"
        "  Escape    отменить создание\n\n"
        "Слои:\n"
        "  Ctrl+Up       поднять выше\n"
        "  Ctrl+Down     опустить ниже\n"
        "  Ctrl+Shift+Up на передний план\n"
        "  Ctrl+Shift+Down на задний план\n\n"
        "Вид:\n"
        "  Ctrl+G       сетка\n"
        "  Ctrl+Shift+G привязка к сетке\n"
        "  Ctrl++       увеличить\n"
        "  Ctrl+-       уменьшить\n"
        "  Ctrl+0       100%\n\n"
        "В режиме выделения:\n"
        "  - Клик по фигуре - выделение\n"
        "  - Тяните за маркеры - изменение размера\n\n"
        "В режиме перемещения:\n"
        "  - Перетаскивание фигур\n\n"
        "В режиме рисования:\n"
        "  - Выберите фигуру\n"
        "  - Нажмите и тяните для создания\n"
        "  - Для многоугольника: клики добавляют точки,\n"
        "    двойной клик завершает\n\n"
        "Фигуры:\n"
        "  Линия, Прямоугольник, Эллипс,\n"
        "  Окружность, Многоугольник, Свободная линия"
        );
    layout->addWidget(helpText);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    QPushButton* okBtn = new QPushButton("Закрыть");
    connect(okBtn, &QPushButton::clicked, &dialog, &QDialog::accept);
    btnLayout->addWidget(okBtn);
    layout->addLayout(btnLayout);

    dialog.exec();
}

void MainWindow::showAbout()
{
    QMessageBox::about(this, "О программе",
                       "Векторный графический редактор\n"
                       "Версия 3.0\n\n"
                       "Приложение для создания и редактирования\n"
                       "векторных графических объектов.\n\n"
                       "Возможности:\n"
                       "  - 6 типов фигур\n"
                       "  - Изменение цвета и толщины\n"
                       "  - Undo/Redo (Ctrl+Z/Y)\n"
                       "  - Копирование/Вставка (Ctrl+C/V)\n"
                       "  - Экспорт в PNG (Ctrl+E)\n"
                       "  - Привязка к сетке\n"
                       "  - Масштабирование\n"
                       "  - Изменение порядка слоёв\n\n"
                       "Разработано в рамках курса по Qt.\n"
                       "© 2026");
}