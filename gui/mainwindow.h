#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QMouseEvent>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QAbstractAnimation>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QToolButton>
#include "CanvasWidget.h"

class ShapeProperties;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void closeEvent(QCloseEvent* event) override;

private slots:
    void updateStatus(const QString& text, const QString& color = "#66bb8a");
    void showHelp();
    void showAbout();
    void toggleGrid(bool enabled);
    void toggleSnap(bool enabled);
    void clearAll();
    void undo();
    void redo();
    void updateUndoRedoState(bool canUndo, bool canRedo);
    void copy();
    void paste();
    void exportPNG();
    void moveLayerUp();
    void moveLayerDown();
    void moveLayerTop();
    void moveLayerBottom();
    void updateProperties(Shape* shape);

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupDockWidgets();

    CanvasWidget* m_canvas;
    ShapeProperties* m_properties;
    QLabel* m_statusLabel;
    bool m_dragging{false};
    QPoint m_dragStart;
    QAction* m_gridAction{nullptr};
    QAction* m_snapAction{nullptr};
    QAction* m_undoAction{nullptr};
    QAction* m_redoAction{nullptr};
    QAction* m_copyAction{nullptr};
    QAction* m_pasteAction{nullptr};
    QAction* m_exportAction{nullptr};
    QAction* m_zoomInAction{nullptr};
    QAction* m_zoomOutAction{nullptr};
    QAction* m_zoomResetAction{nullptr};

    QToolButton* m_selectBtn{nullptr};
    QToolButton* m_moveBtn{nullptr};
    QToolButton* m_drawBtn{nullptr};
};

#endif