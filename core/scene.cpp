#include "Scene.h"
#include "Shapes.h"
#include <QDebug>

Scene::Scene(QObject* parent)
    : QObject(parent)
{
    saveState();
}

Scene::~Scene()
{
    qDeleteAll(m_shapes);
    delete m_clipboard;
}

void Scene::addShape(Shape* shape)
{
    if (!shape) return;
    saveState();
    m_shapes.append(shape);
    m_modified = true;
    emit shapeAdded(shape);
    emit sceneChanged();
}

void Scene::removeShape(int index)
{
    if (index < 0 || index >= m_shapes.size()) return;
    saveState();
    Shape* shape = m_shapes.takeAt(index);
    if (shape == m_selectedShape) {
        m_selectedShape = nullptr;
        m_selectedIndex = -1;
    }
    m_modified = true;
    emit shapeRemoved(shape);
    emit sceneChanged();
    delete shape;
}

void Scene::removeShape(Shape* shape)
{
    int index = m_shapes.indexOf(shape);
    if (index != -1) {
        removeShape(index);
    }
}

void Scene::clear()
{
    saveState();
    qDeleteAll(m_shapes);
    m_shapes.clear();
    m_selectedShape = nullptr;
    m_selectedIndex = -1;
    m_modified = true;
    emit sceneChanged();
}

Shape* Scene::shapeAt(int index) const
{
    if (index < 0 || index >= m_shapes.size()) return nullptr;
    return m_shapes[index];
}

void Scene::selectShape(int index)
{
    if (index < 0 || index >= m_shapes.size()) {
        clearSelection();
        return;
    }
    clearSelection();
    m_selectedIndex = index;
    m_selectedShape = m_shapes[index];
    if (m_selectedShape) {
        m_selectedShape->setSelected(true);
    }
    emit selectionChanged(m_selectedShape);
}

void Scene::selectShape(Shape* shape)
{
    int index = m_shapes.indexOf(shape);
    selectShape(index);
}

void Scene::clearSelection()
{
    if (m_selectedShape) {
        m_selectedShape->setSelected(false);
    }
    m_selectedShape = nullptr;
    m_selectedIndex = -1;
    emit selectionChanged(nullptr);
}

Shape* Scene::findShapeAt(const QPointF& point) const
{
    for (int i = m_shapes.size() - 1; i >= 0; --i) {
        Shape* shape = m_shapes[i];
        if (shape->contains(point)) {
            return shape;
        }
    }
    return nullptr;
}

QList<Shape*> Scene::findShapesInRect(const QRectF& rect) const
{
    QList<Shape*> result;
    for (Shape* shape : m_shapes) {
        if (shape->boundingRect().intersects(rect)) {
            result.append(shape);
        }
    }
    return result;
}

void Scene::moveSelected(const QPointF& delta)
{
    if (!m_selectedShape) return;

    saveState();

    switch (m_selectedShape->type()) {
    case ShapeType::Rectangle: {
        auto* shape = dynamic_cast<RectangleShape*>(m_selectedShape);
        if (shape) {
            QRectF rect = shape->getRect();
            rect.translate(delta);
            shape->setRect(rect);
        }
        break;
    }
    case ShapeType::Ellipse: {
        auto* shape = dynamic_cast<EllipseShape*>(m_selectedShape);
        if (shape) {
            QRectF rect = shape->getRect();
            rect.translate(delta);
            shape->setRect(rect);
        }
        break;
    }
    case ShapeType::Circle: {
        auto* shape = dynamic_cast<CircleShape*>(m_selectedShape);
        if (shape) {
            QPointF center = shape->getCenter();
            center += delta;
            shape->setCenter(center);
        }
        break;
    }
    case ShapeType::Line: {
        auto* shape = dynamic_cast<LineShape*>(m_selectedShape);
        if (shape) {
            QPointF start = shape->getStart();
            QPointF end = shape->getEnd();
            start += delta;
            end += delta;
            shape->setStart(start);
            shape->setEnd(end);
        }
        break;
    }
    case ShapeType::Polygon: {
        auto* shape = dynamic_cast<PolygonShape*>(m_selectedShape);
        if (shape) {
            QPolygonF poly = shape->getPolygon();
            poly.translate(delta);
            shape->setPolygon(poly);
        }
        break;
    }
    case ShapeType::Freehand: {
        auto* shape = dynamic_cast<FreehandShape*>(m_selectedShape);
        if (shape) {
            QVector<QPointF> points = shape->getPoints();
            for (auto& p : points) {
                p += delta;
            }
            shape->setPoints(points);
        }
        break;
    }
    default:
        break;
    }

    m_modified = true;
    emit sceneChanged();
}

bool Scene::save(QDataStream& stream) const
{
    stream << static_cast<quint32>(m_shapes.size());

    for (Shape* shape : m_shapes) {
        shape->serialize(stream);
    }

    return stream.status() == QDataStream::Ok;
}

bool Scene::load(QDataStream& stream)
{
    clear();

    quint32 count;
    stream >> count;

    for (quint32 i = 0; i < count; ++i) {
        int typeInt;
        stream >> typeInt;

        ShapeType type = static_cast<ShapeType>(typeInt);
        Shape* shape = nullptr;

        switch (type) {
        case ShapeType::Line:
            shape = new LineShape();
            break;
        case ShapeType::Rectangle:
            shape = new RectangleShape();
            break;
        case ShapeType::Ellipse:
            shape = new EllipseShape();
            break;
        case ShapeType::Circle:
            shape = new CircleShape();
            break;
        case ShapeType::Polygon:
            shape = new PolygonShape();
            break;
        case ShapeType::Freehand:
            shape = new FreehandShape();
            break;
        default:
            return false;
        }

        if (shape) {
            shape->deserialize(stream);
            m_shapes.append(shape);
        }
    }

    m_modified = false;
    emit sceneChanged();
    return stream.status() == QDataStream::Ok;
}

void Scene::setModified(bool modified)
{
    m_modified = modified;
    if (modified) {
        emit sceneChanged();
    }
}

// ============ UNDO / REDO ============

SceneState Scene::createState() const
{
    SceneState state;
    for (Shape* shape : m_shapes) {
        state.shapes.append(shape->clone());
    }
    if (m_selectedShape) {
        int idx = m_shapes.indexOf(m_selectedShape);
        if (idx >= 0 && idx < state.shapes.size()) {
            state.selectedIndex = idx;
            state.selectedShape = state.shapes[idx];
        }
    }
    return state;
}

void Scene::restoreState(const SceneState& state)
{
    qDeleteAll(m_shapes);
    m_shapes.clear();

    for (Shape* shape : state.shapes) {
        m_shapes.append(shape->clone());
    }

    if (state.selectedIndex >= 0 && state.selectedIndex < m_shapes.size()) {
        m_selectedIndex = state.selectedIndex;
        m_selectedShape = m_shapes[m_selectedIndex];
        m_selectedShape->setSelected(true);
    } else {
        m_selectedShape = nullptr;
        m_selectedIndex = -1;
    }

    m_modified = true;
    emit sceneChanged();
}

void Scene::saveState()
{
    if (m_isUndoRedo) return;

    m_redoStack.clear();

    SceneState state = createState();
    m_undoStack.push(state);

    while (m_undoStack.size() > 50) {
        m_undoStack.removeFirst();
    }

    emit historyChanged(canUndo(), canRedo());
}

void Scene::undo()
{
    if (!canUndo()) return;

    m_isUndoRedo = true;

    SceneState current = createState();
    m_redoStack.push(current);

    m_undoStack.pop();
    SceneState prev = m_undoStack.top();
    restoreState(prev);

    m_isUndoRedo = false;
    emit historyChanged(canUndo(), canRedo());
}

void Scene::redo()
{
    if (!canRedo()) return;

    m_isUndoRedo = true;

    SceneState next = m_redoStack.pop();

    SceneState current = createState();
    m_undoStack.push(current);

    restoreState(next);

    m_isUndoRedo = false;
    emit historyChanged(canUndo(), canRedo());
}

void Scene::clearHistory()
{
    m_undoStack.clear();
    m_redoStack.clear();
    saveState();
}

// ============ КОПИРОВАНИЕ ============

void Scene::copySelected()
{
    if (m_selectedShape) {
        delete m_clipboard;
        m_clipboard = m_selectedShape->clone();
    }
}

void Scene::paste()
{
    if (!m_clipboard) return;

    saveState();
    Shape* newShape = m_clipboard->clone();
    QPointF offset(20, 20);

    switch (newShape->type()) {
    case ShapeType::Rectangle: {
        auto* shape = dynamic_cast<RectangleShape*>(newShape);
        if (shape) {
            QRectF rect = shape->getRect();
            rect.translate(offset);
            shape->setRect(rect);
        }
        break;
    }
    case ShapeType::Ellipse: {
        auto* shape = dynamic_cast<EllipseShape*>(newShape);
        if (shape) {
            QRectF rect = shape->getRect();
            rect.translate(offset);
            shape->setRect(rect);
        }
        break;
    }
    case ShapeType::Circle: {
        auto* shape = dynamic_cast<CircleShape*>(newShape);
        if (shape) {
            shape->setCenter(shape->getCenter() + offset);
        }
        break;
    }
    case ShapeType::Line: {
        auto* shape = dynamic_cast<LineShape*>(newShape);
        if (shape) {
            shape->setStart(shape->getStart() + offset);
            shape->setEnd(shape->getEnd() + offset);
        }
        break;
    }
    case ShapeType::Polygon: {
        auto* shape = dynamic_cast<PolygonShape*>(newShape);
        if (shape) {
            QPolygonF poly = shape->getPolygon();
            poly.translate(offset);
            shape->setPolygon(poly);
        }
        break;
    }
    case ShapeType::Freehand: {
        auto* shape = dynamic_cast<FreehandShape*>(newShape);
        if (shape) {
            QVector<QPointF> points = shape->getPoints();
            for (auto& p : points) {
                p += offset;
            }
            shape->setPoints(points);
        }
        break;
    }
    default:
        break;
    }
    addShape(newShape);
    selectShape(newShape);
}

// ============ ПОРЯДОК СЛОЁВ ============

void Scene::moveShapeUp(int index)
{
    if (index < 0 || index >= m_shapes.size() - 1) return;
    saveState();
    m_shapes.swapItemsAt(index, index + 1);
    if (m_selectedIndex == index) {
        m_selectedIndex = index + 1;
        m_selectedShape = m_shapes[m_selectedIndex];
    } else if (m_selectedIndex == index + 1) {
        m_selectedIndex = index;
        m_selectedShape = m_shapes[m_selectedIndex];
    }
    m_modified = true;
    emit sceneChanged();
}

void Scene::moveShapeDown(int index)
{
    if (index <= 0 || index >= m_shapes.size()) return;
    saveState();
    m_shapes.swapItemsAt(index, index - 1);
    if (m_selectedIndex == index) {
        m_selectedIndex = index - 1;
        m_selectedShape = m_shapes[m_selectedIndex];
    } else if (m_selectedIndex == index - 1) {
        m_selectedIndex = index;
        m_selectedShape = m_shapes[m_selectedIndex];
    }
    m_modified = true;
    emit sceneChanged();
}

void Scene::moveShapeToTop(int index)
{
    if (index < 0 || index >= m_shapes.size()) return;
    saveState();
    Shape* shape = m_shapes.takeAt(index);
    m_shapes.append(shape);
    if (m_selectedIndex == index) {
        m_selectedIndex = m_shapes.size() - 1;
        m_selectedShape = shape;
    }
    m_modified = true;
    emit sceneChanged();
}

void Scene::moveShapeToBottom(int index)
{
    if (index < 0 || index >= m_shapes.size()) return;
    saveState();
    Shape* shape = m_shapes.takeAt(index);
    m_shapes.prepend(shape);
    if (m_selectedIndex == index) {
        m_selectedIndex = 0;
        m_selectedShape = shape;
    }
    m_modified = true;
    emit sceneChanged();
}