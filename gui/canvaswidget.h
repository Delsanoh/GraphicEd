#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QColor>
#include <QPainter>
#include <QFileDialog>
#include <QMessageBox>
#include <QFileInfo>
#include <QDataStream>
#include <QWheelEvent>
#include "core/Scene.h"
#include "core/Shapes.h"

class CanvasWidget : public QWidget
{
    Q_OBJECT

public:
    enum class ToolMode {
        Select,
        Draw,
        Move
    };

    explicit CanvasWidget(QWidget* parent = nullptr);
    ~CanvasWidget();

    void setToolMode(ToolMode mode);
    void setShapeType(int type);
    void setStrokeColor(const QColor& color);
    void setFillColor(const QColor& color);
    void setStrokeWidth(int width);
    void setGridEnabled(bool enabled);
    void setSnapEnabled(bool enabled);
    void setZoom(int zoom);
    QColor strokeColor() const { return m_strokeColor; }
    ToolMode toolMode() const { return m_toolMode; }
    int zoom() const { return m_zoom; }
    bool snapEnabled() const { return m_snapEnabled; }
    Scene* getScene() const { return m_scene; }

    void deleteSelected();
    void clearAll();
    void saveScene();
    void loadScene();
    void exportPNG();
    bool isModified() const { return m_scene ? m_scene->isModified() : false; }

    // Undo/Redo
    void undo();
    void redo();
    bool canUndo() const { return m_scene ? m_scene->canUndo() : false; }
    bool canRedo() const { return m_scene ? m_scene->canRedo() : false; }

    // Копирование
    void copy();
    void paste();

signals:
    void statusChanged(const QString& text, const QString& color = "#66bb8a");
    void historyChanged(bool canUndo, bool canRedo);
    void shapeSelected(Shape* shape);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    enum class ResizeHandle {
        None,
        TopLeft, TopRight,
        BottomLeft, BottomRight,
        Top, Bottom, Left, Right
    };

    void drawGrid(QPainter* painter);
    void drawSelection(QPainter* painter, Shape* shape);
    void drawShapePreview(QPainter* painter);
    void drawResizeHandles(QPainter* painter, Shape* shape);

    Shape* createShape(ShapeType type, const QPointF& start, const QPointF& end);
    void updateShapePreview(const QPointF& point);
    bool saveToFile(const QString& filename);
    bool loadFromFile(const QString& filename);

    ResizeHandle getResizeHandleAt(const QPointF& pos, Shape* shape);
    void resizeShape(Shape* shape, const QPointF& start, const QPointF& end, ResizeHandle handle);
    void updateCursor(const QPointF& pos);
    QPointF snapToGrid(const QPointF& point) const;

    Scene* m_scene;
    ToolMode m_toolMode{ToolMode::Select};

    ShapeType m_currentType{ShapeType::Rectangle};
    QColor m_strokeColor{Qt::white};
    QColor m_fillColor{Qt::transparent};
    int m_strokeWidth{2};
    bool m_gridEnabled{true};
    bool m_snapEnabled{false};
    int m_zoom{100};

    bool m_isDrawing{false};
    bool m_isMoving{false};
    bool m_isResizing{false};

    QPointF m_startPoint;
    QPointF m_currentPoint;
    Shape* m_previewShape{nullptr};

    QPointF m_previousPos;

    ResizeHandle m_activeHandle{ResizeHandle::None};
    QRectF m_initialRect;
    QPointF m_resizeStart;

    QString m_lastPath;
};

#endif