#include "CanvasWidget.h"
#include <QPainter>
#include <QFileDialog>
#include <QFile>
#include <QMessageBox>
#include <QDataStream>
#include <QDebug>
#include <QCursor>

CanvasWidget::CanvasWidget(QWidget* parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(400, 300);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    m_scene = new Scene(this);
    connect(m_scene, &Scene::sceneChanged, this, QOverload<>::of(&QWidget::update));
    connect(m_scene, &Scene::sceneChanged, this, [this]() {
        emit statusChanged("● Изменено", "#e8c86a");
    });
    connect(m_scene, &Scene::historyChanged, this, &CanvasWidget::historyChanged);
    connect(m_scene, &Scene::selectionChanged, this, &CanvasWidget::shapeSelected);
}

CanvasWidget::~CanvasWidget() {}

void CanvasWidget::setToolMode(ToolMode mode)
{
    m_toolMode = mode;

    if (mode == ToolMode::Select) {
        setCursor(Qt::ArrowCursor);
        emit statusChanged("● Режим: Выделение", "#66bb8a");
    } else if (mode == ToolMode::Draw) {
        setCursor(Qt::CrossCursor);
        emit statusChanged("● Режим: Рисование", "#66bb8a");
    } else if (mode == ToolMode::Move) {
        setCursor(Qt::OpenHandCursor);
        emit statusChanged("● Режим: Перемещение", "#66bb8a");
    }
}

void CanvasWidget::setShapeType(int type)
{
    m_currentType = static_cast<ShapeType>(type);
    if (m_toolMode != ToolMode::Draw) {
        setToolMode(ToolMode::Draw);
    }
    emit statusChanged(QString("● Выбрано: %1").arg(
        QStringList{"Линия", "Прямоугольник", "Эллипс", "Окружность", "Многоугольник", "Свободная линия"}[type]
        ));
}

void CanvasWidget::setStrokeColor(const QColor& color)
{
    m_strokeColor = color;
    if (m_scene->selectedShape()) {
        m_scene->saveState();
        m_scene->selectedShape()->setStrokeColor(color);
        update();
        m_scene->setModified(true);
    }
}

void CanvasWidget::setFillColor(const QColor& color)
{
    m_fillColor = color;
    if (m_scene->selectedShape()) {
        m_scene->saveState();
        m_scene->selectedShape()->setFillColor(color);
        update();
        m_scene->setModified(true);
    }
}

void CanvasWidget::setStrokeWidth(int width)
{
    m_strokeWidth = width;
    if (m_scene->selectedShape()) {
        m_scene->saveState();
        m_scene->selectedShape()->setStrokeWidth(width);
        update();
        m_scene->setModified(true);
    }
}

void CanvasWidget::setGridEnabled(bool enabled)
{
    m_gridEnabled = enabled;
    update();
}

void CanvasWidget::deleteSelected()
{
    Shape* selected = m_scene->selectedShape();
    if (selected) {
        m_scene->removeShape(selected);
        emit statusChanged("● Объект удалён", "#e06060");
    } else {
        emit statusChanged("● Ничего не выбрано", "rgba(180,220,200,0.2)");
    }
}

void CanvasWidget::clearAll()
{
    if (m_scene->shapeCount() == 0) return;

    if (QMessageBox::question(this, "Очистка",
                              "Удалить все фигуры?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        m_scene->clear();
        emit statusChanged("● Сцена очищена", "#e8c86a");
    }
}

void CanvasWidget::saveScene()
{
    QString filename = QFileDialog::getSaveFileName(this, "Сохранить сцену",
                                                    m_lastPath,
                                                    "Vector Editor Files (*.vec);;All Files (*)");
    if (filename.isEmpty()) return;

    m_lastPath = filename;
    if (!filename.endsWith(".vec")) {
        filename += ".vec";
    }

    if (saveToFile(filename)) {
        emit statusChanged("● Сохранено: " + QFileInfo(filename).fileName(), "#66bb8a");
    }
}

void CanvasWidget::loadScene()
{
    QString filename = QFileDialog::getOpenFileName(this, "Загрузить сцену",
                                                    m_lastPath,
                                                    "Vector Editor Files (*.vec);;All Files (*)");
    if (filename.isEmpty()) return;

    m_lastPath = filename;
    if (loadFromFile(filename)) {
        emit statusChanged("● Загружено: " + QFileInfo(filename).fileName(), "#66bb8a");
        update();
    }
}

bool CanvasWidget::saveToFile(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось создать файл: " + file.errorString());
        return false;
    }

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_0);

    if (!m_scene->save(stream)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось сохранить данные");
        return false;
    }

    m_scene->setModified(false);
    return true;
}

bool CanvasWidget::loadFromFile(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл: " + file.errorString());
        return false;
    }

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_0);

    if (!m_scene->load(stream)) {
        QMessageBox::warning(this, "Ошибка", "Неверный формат файла или файл повреждён");
        return false;
    }

    update();
    return true;
}

void CanvasWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(), QColor(20, 40, 35));

    painter.scale(m_zoom / 100.0, m_zoom / 100.0);

    if (m_gridEnabled) {
        drawGrid(&painter);
    }

    for (Shape* shape : m_scene->shapes()) {
        shape->draw(&painter);
    }

    Shape* selected = m_scene->selectedShape();
    if (selected) {
        if (m_toolMode == ToolMode::Select) {
            drawSelection(&painter, selected);
            drawResizeHandles(&painter, selected);
        } else if (m_toolMode == ToolMode::Move) {
            drawSelection(&painter, selected);
        }
    }

    drawShapePreview(&painter);
}

void CanvasWidget::drawGrid(QPainter* painter)
{
    painter->save();
    painter->setPen(QPen(QColor(100, 180, 150, 30), 1));

    int gridSize = 20;
    int scaledGridSize = gridSize * m_zoom / 100;
    if (scaledGridSize < 5) scaledGridSize = 5;

    int w = this->width() * 100 / m_zoom;
    int h = this->height() * 100 / m_zoom;

    for (int x = scaledGridSize; x < w; x += scaledGridSize) {
        painter->drawLine(x, 0, x, h);
    }
    for (int y = scaledGridSize; y < h; y += scaledGridSize) {
        painter->drawLine(0, y, w, y);
    }

    painter->restore();
}

void CanvasWidget::drawSelection(QPainter* painter, Shape* shape)
{
    painter->save();

    QRectF rect = shape->boundingRect();

    QPen pen(QColor(100, 200, 150, 200), 2, Qt::DashLine);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(rect);

    painter->restore();
}

void CanvasWidget::drawResizeHandles(QPainter* painter, Shape* shape)
{
    painter->save();

    QRectF rect = shape->boundingRect();
    QColor handleColor(100, 200, 150, 220);
    QColor handleFill(100, 200, 150, 180);

    bool isCircle = (shape->type() == ShapeType::Circle);

    QPointF corners[4] = {
        rect.topLeft(), rect.topRight(),
        rect.bottomLeft(), rect.bottomRight()
    };

    for (const QPointF& corner : corners) {
        painter->setBrush(handleFill);
        painter->setPen(QPen(handleColor, 1.5));
        painter->drawRect(QRectF(corner - QPointF(5, 5), corner + QPointF(5, 5)));
    }

    if (!isCircle) {
        QPointF midPoints[4] = {
            QPointF(rect.left() + rect.width()/2, rect.top()),
            QPointF(rect.left() + rect.width()/2, rect.bottom()),
            QPointF(rect.left(), rect.top() + rect.height()/2),
            QPointF(rect.right(), rect.top() + rect.height()/2)
        };

        for (const QPointF& mid : midPoints) {
            painter->setBrush(handleFill);
            painter->setPen(QPen(handleColor, 1.5));
            painter->drawRect(QRectF(mid - QPointF(4, 4), mid + QPointF(4, 4)));
        }
    }

    painter->restore();
}

void CanvasWidget::drawShapePreview(QPainter* painter)
{
    if (!m_previewShape) return;
    m_previewShape->draw(painter);
}

CanvasWidget::ResizeHandle CanvasWidget::getResizeHandleAt(const QPointF& pos, Shape* shape)
{
    if (!shape) return ResizeHandle::None;

    QRectF rect = shape->boundingRect();
    double handleSize = 12.0;

    bool isCircle = (shape->type() == ShapeType::Circle);

    QPointF corners[4] = {
        rect.topLeft(), rect.topRight(),
        rect.bottomLeft(), rect.bottomRight()
    };

    ResizeHandle cornerHandles[4] = {
        ResizeHandle::TopLeft, ResizeHandle::TopRight,
        ResizeHandle::BottomLeft, ResizeHandle::BottomRight
    };

    for (int i = 0; i < 4; ++i) {
        QRectF handleRect(corners[i].x() - handleSize/2,
                          corners[i].y() - handleSize/2,
                          handleSize, handleSize);
        if (handleRect.contains(pos)) {
            return cornerHandles[i];
        }
    }

    if (isCircle) {
        return ResizeHandle::None;
    }

    QPointF midPoints[4] = {
        QPointF(rect.left() + rect.width()/2, rect.top()),
        QPointF(rect.left() + rect.width()/2, rect.bottom()),
        QPointF(rect.left(), rect.top() + rect.height()/2),
        QPointF(rect.right(), rect.top() + rect.height()/2)
    };

    ResizeHandle midHandles[4] = {
        ResizeHandle::Top, ResizeHandle::Bottom,
        ResizeHandle::Left, ResizeHandle::Right
    };

    for (int i = 0; i < 4; ++i) {
        QRectF handleRect(midPoints[i].x() - handleSize/2,
                          midPoints[i].y() - handleSize/2,
                          handleSize, handleSize);
        if (handleRect.contains(pos)) {
            return midHandles[i];
        }
    }

    return ResizeHandle::None;
}

void CanvasWidget::resizeShape(Shape* shape, const QPointF& start, const QPointF& end, ResizeHandle handle)
{
    if (!shape) return;

    m_scene->saveState();

    // Для многоугольника - изменяем через boundingRect
    if (shape->type() == ShapeType::Polygon) {
        auto* poly = dynamic_cast<PolygonShape*>(shape);
        if (poly) {
            QRectF rect = m_initialRect;
            double left = rect.left();
            double right = rect.right();
            double top = rect.top();
            double bottom = rect.bottom();

            double dx = end.x() - start.x();
            double dy = end.y() - start.y();

            switch (handle) {
            case ResizeHandle::TopLeft:
                left += dx; top += dy; break;
            case ResizeHandle::TopRight:
                right += dx; top += dy; break;
            case ResizeHandle::BottomLeft:
                left += dx; bottom += dy; break;
            case ResizeHandle::BottomRight:
                right += dx; bottom += dy; break;
            case ResizeHandle::Top:
                top += dy; break;
            case ResizeHandle::Bottom:
                bottom += dy; break;
            case ResizeHandle::Left:
                left += dx; break;
            case ResizeHandle::Right:
                right += dx; break;
            default:
                return;
            }

            if (right - left < 10) right = left + 10;
            if (bottom - top < 10) bottom = top + 10;

            QRectF newRect = QRectF(left, top, right - left, bottom - top).normalized();
            QPointF center = newRect.center();

            QPolygonF oldPoly = poly->getPolygon();
            QRectF oldRect = oldPoly.boundingRect();
            QPointF oldCenter = oldRect.center();

            double scaleX = newRect.width() / oldRect.width();
            double scaleY = newRect.height() / oldRect.height();

            QPolygonF newPoly;
            for (const QPointF& p : oldPoly) {
                QPointF rel = p - oldCenter;
                rel.setX(rel.x() * scaleX);
                rel.setY(rel.y() * scaleY);
                newPoly.append(center + rel);
            }

            poly->setPolygon(newPoly);
            m_scene->setModified(true);
            update();
            return;
        }
    }

    // Для остальных фигур
    QRectF rect = m_initialRect;
    double left = rect.left();
    double right = rect.right();
    double top = rect.top();
    double bottom = rect.bottom();

    double dx = end.x() - start.x();
    double dy = end.y() - start.y();

    switch (handle) {
    case ResizeHandle::TopLeft:
        left += dx; top += dy; break;
    case ResizeHandle::TopRight:
        right += dx; top += dy; break;
    case ResizeHandle::BottomLeft:
        left += dx; bottom += dy; break;
    case ResizeHandle::BottomRight:
        right += dx; bottom += dy; break;
    case ResizeHandle::Top:
        top += dy; break;
    case ResizeHandle::Bottom:
        bottom += dy; break;
    case ResizeHandle::Left:
        left += dx; break;
    case ResizeHandle::Right:
        right += dx; break;
    default:
        return;
    }

    if (right - left < 10) right = left + 10;
    if (bottom - top < 10) bottom = top + 10;

    QRectF newRect = QRectF(left, top, right - left, bottom - top).normalized();

    switch (shape->type()) {
    case ShapeType::Rectangle: {
        auto* rectShape = dynamic_cast<RectangleShape*>(shape);
        if (rectShape) rectShape->setRect(newRect);
        break;
    }
    case ShapeType::Ellipse: {
        auto* ellipseShape = dynamic_cast<EllipseShape*>(shape);
        if (ellipseShape) ellipseShape->setRect(newRect);
        break;
    }
    case ShapeType::Circle: {
        auto* circleShape = dynamic_cast<CircleShape*>(shape);
        if (circleShape) {
            double radius = std::max(newRect.width(), newRect.height()) / 2;
            circleShape->setCenter(newRect.center());
            circleShape->setRadius(radius);
        }
        break;
    }
    default:
        break;
    }

    m_scene->setModified(true);
    update();
}

void CanvasWidget::updateCursor(const QPointF& pos)
{
    if (m_toolMode != ToolMode::Select) {
        if (m_toolMode == ToolMode::Draw) {
            setCursor(Qt::CrossCursor);
        } else if (m_toolMode == ToolMode::Move) {
            setCursor(Qt::OpenHandCursor);
        }
        return;
    }

    Shape* shape = m_scene->selectedShape();
    if (!shape) {
        setCursor(Qt::ArrowCursor);
        return;
    }

    ResizeHandle handle = getResizeHandleAt(pos, shape);
    bool isCircle = (shape->type() == ShapeType::Circle);

    switch (handle) {
    case ResizeHandle::TopLeft:
    case ResizeHandle::BottomRight:
        setCursor(Qt::SizeFDiagCursor);
        break;
    case ResizeHandle::TopRight:
    case ResizeHandle::BottomLeft:
        setCursor(Qt::SizeBDiagCursor);
        break;
    case ResizeHandle::Top:
    case ResizeHandle::Bottom:
        if (isCircle) {
            setCursor(Qt::ArrowCursor);
        } else {
            setCursor(Qt::SizeVerCursor);
        }
        break;
    case ResizeHandle::Left:
    case ResizeHandle::Right:
        if (isCircle) {
            setCursor(Qt::ArrowCursor);
        } else {
            setCursor(Qt::SizeHorCursor);
        }
        break;
    default:
        setCursor(Qt::ArrowCursor);
        break;
    }
}

void CanvasWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) {
        if (event->button() == Qt::RightButton) {
            m_scene->clearSelection();
            update();
            emit statusChanged("● Выделение снято", "rgba(180,220,200,0.2)");
        }
        return;
    }

    QPointF pos = event->position() * 100.0 / m_zoom;

    if (m_toolMode == ToolMode::Select) {
        Shape* selected = m_scene->selectedShape();

        if (selected) {
            ResizeHandle handle = getResizeHandleAt(pos, selected);
            if (handle != ResizeHandle::None) {
                m_isResizing = true;
                m_activeHandle = handle;
                m_resizeStart = pos;
                m_initialRect = selected->boundingRect();
                emit statusChanged("● Изменение размера", "#66bb8a");
                return;
            }
        }

        Shape* clicked = m_scene->findShapeAt(pos);

        if (clicked) {
            if (clicked != m_scene->selectedShape()) {
                m_scene->selectShape(clicked);
                emit statusChanged("● Выбрана фигура", "#66bb8a");
            }
            update();
            return;
        } else {
            m_scene->clearSelection();
            update();
            emit statusChanged("● Выделение снято", "rgba(180,220,200,0.2)");
            return;
        }
    }

    if (m_toolMode == ToolMode::Move) {
        Shape* clicked = m_scene->findShapeAt(pos);
        if (clicked) {
            m_scene->selectShape(clicked);
            m_isMoving = true;
            m_previousPos = pos;
            setCursor(Qt::ClosedHandCursor);
            emit statusChanged("● Перемещение фигуры", "#66bb8a");
            update();
            return;
        }
        return;
    }

    if (m_toolMode == ToolMode::Draw) {
        m_isDrawing = true;
        m_startPoint = pos;
        m_currentPoint = pos;
        m_previewShape = createShape(m_currentType, m_startPoint, m_startPoint);
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent* event)
{
    QPointF pos = event->position() * 100.0 / m_zoom;

    emit statusChanged(QString("● Позиция: (%1, %2)").arg(pos.x(), 0, 'f', 0).arg(pos.y(), 0, 'f', 0),
                       "rgba(180,220,200,0.2)");

    updateCursor(pos);

    if (m_isResizing && m_scene->selectedShape()) {
        resizeShape(m_scene->selectedShape(), m_resizeStart, pos, m_activeHandle);
        return;
    }

    if (m_isMoving && m_scene->selectedShape()) {
        Shape* shape = m_scene->selectedShape();
        if (shape) {
            QPointF delta = pos - m_previousPos;
            m_previousPos = pos;
            m_scene->moveSelected(delta);
            update();
        }
        return;
    }

    if (m_isDrawing && m_previewShape) {
        m_currentPoint = pos;
        updateShapePreview(pos);
        update();
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) return;

    if (m_isResizing) {
        m_isResizing = false;
        m_activeHandle = ResizeHandle::None;
        m_scene->saveState();
        emit statusChanged("● Размер изменён", "#66bb8a");
        return;
    }

    if (m_isMoving) {
        m_isMoving = false;
        if (m_toolMode == ToolMode::Move) {
            setCursor(Qt::OpenHandCursor);
        }
        m_scene->saveState();
        emit statusChanged("● Перемещение завершено", "#66bb8a");
        return;
    }

    if (m_isDrawing) {
        m_isDrawing = false;

        if (m_previewShape) {
            QRectF bounds = m_previewShape->boundingRect();
            if (bounds.width() > 5 || bounds.height() > 5) {
                m_scene->addShape(m_previewShape);
                m_scene->selectShape(m_previewShape);
                emit statusChanged("● Фигура создана", "#66bb8a");
            } else {
                delete m_previewShape;
                emit statusChanged("● Фигура слишком маленькая", "#e06060");
            }
            m_previewShape = nullptr;
        }

        update();
    }
}

void CanvasWidget::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (m_currentType == ShapeType::Polygon && m_isDrawing && m_toolMode == ToolMode::Draw) {
        if (m_previewShape) {
            PolygonShape* poly = dynamic_cast<PolygonShape*>(m_previewShape);
            if (poly && poly->pointCount() >= 3) {
                m_isDrawing = false;
                m_scene->addShape(m_previewShape);
                m_scene->selectShape(m_previewShape);
                m_previewShape = nullptr;
                update();
                emit statusChanged("● Многоугольник завершён", "#66bb8a");
            }
        }
    }
}

void CanvasWidget::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
        deleteSelected();
    } else if (event->key() == Qt::Key_Escape) {
        m_scene->clearSelection();
        if (m_isDrawing && m_previewShape) {
            delete m_previewShape;
            m_previewShape = nullptr;
            m_isDrawing = false;
            update();
        }
    } else if (event->key() == Qt::Key_S && event->modifiers() & Qt::ControlModifier) {
        saveScene();
    } else if (event->key() == Qt::Key_O && event->modifiers() & Qt::ControlModifier) {
        loadScene();
    } else if (event->key() == Qt::Key_Z && event->modifiers() & Qt::ControlModifier) {
        undo();
    } else if (event->key() == Qt::Key_Y && event->modifiers() & Qt::ControlModifier) {
        redo();
    } else if (event->key() == Qt::Key_C && event->modifiers() & Qt::ControlModifier) {
        copy();
    } else if (event->key() == Qt::Key_V && event->modifiers() & Qt::ControlModifier) {
        paste();
    } else if (event->key() == Qt::Key_E && event->modifiers() & Qt::ControlModifier) {
        exportPNG();
    } else if (event->key() == Qt::Key_G && event->modifiers() & Qt::ControlModifier) {
        setSnapEnabled(!m_snapEnabled);
    } else if (event->key() == Qt::Key_Plus && event->modifiers() & Qt::ControlModifier) {
        setZoom(m_zoom + 10);
    } else if (event->key() == Qt::Key_Minus && event->modifiers() & Qt::ControlModifier) {
        setZoom(m_zoom - 10);
    } else if (event->key() == Qt::Key_0 && event->modifiers() & Qt::ControlModifier) {
        setZoom(100);
    } else {
        QWidget::keyPressEvent(event);
    }
}

void CanvasWidget::undo()
{
    if (m_scene) {
        m_scene->undo();
        update();
    }
}

void CanvasWidget::redo()
{
    if (m_scene) {
        m_scene->redo();
        update();
    }
}

void CanvasWidget::setSnapEnabled(bool enabled)
{
    m_snapEnabled = enabled;
    emit statusChanged(enabled ? "● Привязка к сетке включена" : "● Привязка к сетке выключена",
                       enabled ? "#66bb8a" : "rgba(180,220,200,0.2)");
}

QPointF CanvasWidget::snapToGrid(const QPointF& point) const
{
    if (!m_snapEnabled) return point;
    int gridSize = 20;
    qreal x = round(point.x() / gridSize) * gridSize;
    qreal y = round(point.y() / gridSize) * gridSize;
    return QPointF(x, y);
}

void CanvasWidget::setZoom(int zoom)
{
    m_zoom = qBound(25, zoom, 400);
    update();
    emit statusChanged(QString("● Масштаб: %1%").arg(m_zoom), "#66bb8a");
}

void CanvasWidget::wheelEvent(QWheelEvent* event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        int delta = event->angleDelta().y();
        int newZoom = m_zoom + (delta > 0 ? 10 : -10);
        setZoom(newZoom);
        event->accept();
    } else {
        QWidget::wheelEvent(event);
    }
}

void CanvasWidget::copy()
{
    m_scene->copySelected();
    if (m_scene->selectedShape()) {
        emit statusChanged("● Фигура скопирована", "#66bb8a");
    } else {
        emit statusChanged("● Нет фигуры для копирования", "rgba(180,220,200,0.2)");
    }
}

void CanvasWidget::paste()
{
    m_scene->paste();
    emit statusChanged("● Фигура вставлена", "#66bb8a");
    update();
}

void CanvasWidget::exportPNG()
{
    QString filename = QFileDialog::getSaveFileName(this, "Экспортировать как PNG",
                                                    m_lastPath,
                                                    "PNG Image (*.png);;All Files (*)");
    if (filename.isEmpty()) return;

    if (!filename.endsWith(".png")) {
        filename += ".png";
    }

    QSize size = this->size() * m_zoom / 100;
    QImage image(size, QImage::Format_ARGB32);
    image.fill(Qt::white);

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.scale(m_zoom / 100.0, m_zoom / 100.0);

    for (Shape* shape : m_scene->shapes()) {
        shape->draw(&painter);
    }

    if (image.save(filename)) {
        emit statusChanged("● Экспортировано в PNG: " + QFileInfo(filename).fileName(), "#66bb8a");
    } else {
        emit statusChanged("● Ошибка экспорта", "#e06060");
    }
}

Shape* CanvasWidget::createShape(ShapeType type, const QPointF& start, const QPointF& end)
{
    QRectF rect = QRectF(start, end).normalized();

    switch (type) {
    case ShapeType::Line: {
        auto* shape = new LineShape(start, end);
        shape->setStrokeColor(m_strokeColor);
        shape->setStrokeWidth(m_strokeWidth);
        return shape;
    }
    case ShapeType::Rectangle: {
        auto* shape = new RectangleShape(start, end);
        shape->setStrokeColor(m_strokeColor);
        shape->setFillColor(m_fillColor);
        shape->setStrokeWidth(m_strokeWidth);
        return shape;
    }
    case ShapeType::Ellipse: {
        auto* shape = new EllipseShape(rect);
        shape->setStrokeColor(m_strokeColor);
        shape->setFillColor(m_fillColor);
        shape->setStrokeWidth(m_strokeWidth);
        return shape;
    }
    case ShapeType::Circle: {
        double radius = QLineF(start, end).length();
        auto* shape = new CircleShape(start, radius);
        shape->setStrokeColor(m_strokeColor);
        shape->setFillColor(m_fillColor);
        shape->setStrokeWidth(m_strokeWidth);
        return shape;
    }
    case ShapeType::Polygon: {
        auto* shape = new PolygonShape();
        shape->addPoint(start);
        shape->setStrokeColor(m_strokeColor);
        shape->setFillColor(m_fillColor);
        shape->setStrokeWidth(m_strokeWidth);
        return shape;
    }
    case ShapeType::Freehand: {
        auto* shape = new FreehandShape();
        shape->addPoint(start);
        shape->setStrokeColor(m_strokeColor);
        shape->setStrokeWidth(m_strokeWidth);
        return shape;
    }
    default:
        return nullptr;
    }
}

void CanvasWidget::updateShapePreview(const QPointF& point)
{
    if (!m_previewShape) return;

    switch (m_currentType) {
    case ShapeType::Line: {
        auto* shape = dynamic_cast<LineShape*>(m_previewShape);
        if (shape) shape->setEndPoint(point);
        break;
    }
    case ShapeType::Rectangle: {
        auto* shape = dynamic_cast<RectangleShape*>(m_previewShape);
        if (shape) shape->setRect(QRectF(m_startPoint, point).normalized());
        break;
    }
    case ShapeType::Ellipse: {
        auto* shape = dynamic_cast<EllipseShape*>(m_previewShape);
        if (shape) shape->setRect(QRectF(m_startPoint, point).normalized());
        break;
    }
    case ShapeType::Circle: {
        auto* shape = dynamic_cast<CircleShape*>(m_previewShape);
        if (shape) {
            double radius = QLineF(m_startPoint, point).length();
            shape->setRadius(radius);
        }
        break;
    }
    case ShapeType::Polygon: {
        auto* shape = dynamic_cast<PolygonShape*>(m_previewShape);
        if (shape) {
            shape->addPoint(point);
        }
        break;
    }
    case ShapeType::Freehand: {
        auto* shape = dynamic_cast<FreehandShape*>(m_previewShape);
        if (shape) shape->addPoint(point);
        break;
    }
    default:
        break;
    }
}