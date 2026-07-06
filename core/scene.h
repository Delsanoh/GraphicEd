#ifndef SCENE_H
#define SCENE_H

#include <QObject>
#include <QList>
#include <QPointF>
#include <QDataStream>
#include <QStack>
#include "Shape.h"

struct SceneState {
    QList<Shape*> shapes;
    Shape* selectedShape{nullptr};
    int selectedIndex{-1};
};

class Scene : public QObject
{
    Q_OBJECT

public:
    explicit Scene(QObject* parent = nullptr);
    ~Scene();

    void addShape(Shape* shape);
    void removeShape(int index);
    void removeShape(Shape* shape);
    void clear();
    int shapeCount() const { return m_shapes.size(); }
    Shape* shapeAt(int index) const;
    QList<Shape*> shapes() const { return m_shapes; }

    void selectShape(int index);
    void selectShape(Shape* shape);
    void clearSelection();
    Shape* selectedShape() const { return m_selectedShape; }
    int selectedIndex() const { return m_selectedIndex; }

    Shape* findShapeAt(const QPointF& point) const;
    QList<Shape*> findShapesInRect(const QRectF& rect) const;

    void moveSelected(const QPointF& delta);

    bool save(QDataStream& stream) const;
    bool load(QDataStream& stream);

    bool isModified() const { return m_modified; }
    void setModified(bool modified);

    // Undo/Redo
    void saveState();
    void undo();
    void redo();
    bool canUndo() const { return m_undoStack.size() > 1; }
    bool canRedo() const { return !m_redoStack.isEmpty(); }
    void clearHistory();

    // Копирование
    void copySelected();
    void paste();
    bool hasClipboard() const { return m_clipboard != nullptr; }

    // Порядок слоёв
    void moveShapeUp(int index);
    void moveShapeDown(int index);
    void moveShapeToTop(int index);
    void moveShapeToBottom(int index);

signals:
    void shapeAdded(Shape* shape);
    void shapeRemoved(Shape* shape);
    void selectionChanged(Shape* shape);
    void sceneChanged();
    void historyChanged(bool canUndo, bool canRedo);

private:
    void restoreState(const SceneState& state);
    SceneState createState() const;
    void pushState();

    QList<Shape*> m_shapes;
    Shape* m_selectedShape{nullptr};
    int m_selectedIndex{-1};
    bool m_modified{false};

    QStack<SceneState> m_undoStack;
    QStack<SceneState> m_redoStack;
    bool m_isUndoRedo{false};

    Shape* m_clipboard{nullptr};
};

#endif