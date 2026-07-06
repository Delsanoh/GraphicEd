#include "Shapes.h"
#include <QPainterPath>
#include <cmath>

// ==================== LineShape ====================
LineShape::LineShape(const QPointF& start, const QPointF& end)
    : m_start(start), m_end(end)
{
    m_position = (start + end) / 2;
}

void LineShape::draw(QPainter* painter) const
{
    QPen pen(m_strokeColor, m_strokeWidth);
    painter->setPen(pen);
    painter->drawLine(m_start, m_end);
}

bool LineShape::contains(const QPointF& point) const
{
    QPointF delta = m_end - m_start;
    double len = delta.x() * delta.x() + delta.y() * delta.y();

    if (len == 0) {
        return (point - m_start).manhattanLength() < 5.0;
    }

    double t = ((point.x() - m_start.x()) * delta.x() +
                (point.y() - m_start.y()) * delta.y()) / len;

    t = std::max(0.0, std::min(1.0, t));

    QPointF projection = m_start + t * delta;
    QPointF diff = point - projection;
    double dist = std::sqrt(diff.x() * diff.x() + diff.y() * diff.y());

    return dist < 5.0;
}

QRectF LineShape::boundingRect() const
{
    return QRectF(m_start, m_end).normalized().adjusted(-10, -10, 10, 10);
}

void LineShape::serialize(QDataStream& stream) const
{
    stream << static_cast<int>(type());
    stream << m_strokeColor;
    stream << m_fillColor;
    stream << m_strokeWidth;
    stream << m_position;
    stream << m_selected;
    stream << m_start;
    stream << m_end;
}

void LineShape::deserialize(QDataStream& stream)
{
    stream >> m_strokeColor;
    stream >> m_fillColor;
    stream >> m_strokeWidth;
    stream >> m_position;
    stream >> m_selected;
    stream >> m_start;
    stream >> m_end;
}

// ==================== RectangleShape ====================
RectangleShape::RectangleShape(const QPointF& topLeft, const QPointF& bottomRight)
{
    m_rect = QRectF(topLeft, bottomRight).normalized();
    m_position = m_rect.center();
}

void RectangleShape::draw(QPainter* painter) const
{
    QPen pen(m_strokeColor, m_strokeWidth);
    painter->setPen(pen);
    if (m_fillColor.alpha() > 0) {
        painter->setBrush(QBrush(m_fillColor));
    }
    painter->drawRect(m_rect);
}

bool RectangleShape::contains(const QPointF& point) const
{
    return m_rect.contains(point);
}

QRectF RectangleShape::boundingRect() const
{
    return m_rect.adjusted(-10, -10, 10, 10);
}

void RectangleShape::serialize(QDataStream& stream) const
{
    stream << static_cast<int>(type());
    stream << m_strokeColor;
    stream << m_fillColor;
    stream << m_strokeWidth;
    stream << m_position;
    stream << m_selected;
    stream << m_rect;
}

void RectangleShape::deserialize(QDataStream& stream)
{
    stream >> m_strokeColor;
    stream >> m_fillColor;
    stream >> m_strokeWidth;
    stream >> m_position;
    stream >> m_selected;
    stream >> m_rect;
}

// ==================== EllipseShape ====================
EllipseShape::EllipseShape(const QRectF& rect)
    : m_rect(rect)
{
    m_position = m_rect.center();
}

void EllipseShape::draw(QPainter* painter) const
{
    QPen pen(m_strokeColor, m_strokeWidth);
    painter->setPen(pen);
    if (m_fillColor.alpha() > 0) {
        painter->setBrush(QBrush(m_fillColor));
    }
    painter->drawEllipse(m_rect);
}

bool EllipseShape::contains(const QPointF& point) const
{
    QPainterPath path;
    path.addEllipse(m_rect);
    return path.contains(point);
}

QRectF EllipseShape::boundingRect() const
{
    return m_rect.adjusted(-10, -10, 10, 10);
}

void EllipseShape::serialize(QDataStream& stream) const
{
    stream << static_cast<int>(type());
    stream << m_strokeColor;
    stream << m_fillColor;
    stream << m_strokeWidth;
    stream << m_position;
    stream << m_selected;
    stream << m_rect;
}

void EllipseShape::deserialize(QDataStream& stream)
{
    stream >> m_strokeColor;
    stream >> m_fillColor;
    stream >> m_strokeWidth;
    stream >> m_position;
    stream >> m_selected;
    stream >> m_rect;
}

// ==================== CircleShape ====================
CircleShape::CircleShape(const QPointF& center, double radius)
    : m_center(center), m_radius(radius)
{
    m_position = center;
}

void CircleShape::draw(QPainter* painter) const
{
    QPen pen(m_strokeColor, m_strokeWidth);
    painter->setPen(pen);
    if (m_fillColor.alpha() > 0) {
        painter->setBrush(QBrush(m_fillColor));
    }
    painter->drawEllipse(m_center, m_radius, m_radius);
}

bool CircleShape::contains(const QPointF& point) const
{
    QPointF delta = point - m_center;
    double dist = std::sqrt(delta.x() * delta.x() + delta.y() * delta.y());
    return dist <= m_radius;
}

QRectF CircleShape::boundingRect() const
{
    return QRectF(m_center.x() - m_radius - 10, m_center.y() - m_radius - 10,
                  2 * m_radius + 20, 2 * m_radius + 20);
}

void CircleShape::serialize(QDataStream& stream) const
{
    stream << static_cast<int>(type());
    stream << m_strokeColor;
    stream << m_fillColor;
    stream << m_strokeWidth;
    stream << m_position;
    stream << m_selected;
    stream << m_center;
    stream << m_radius;
}

void CircleShape::deserialize(QDataStream& stream)
{
    stream >> m_strokeColor;
    stream >> m_fillColor;
    stream >> m_strokeWidth;
    stream >> m_position;
    stream >> m_selected;
    stream >> m_center;
    stream >> m_radius;
}

// ==================== PolygonShape ====================
PolygonShape::PolygonShape(const QPolygonF& polygon)
    : m_polygon(polygon)
{
    if (!polygon.isEmpty()) {
        m_position = polygon.boundingRect().center();
    }
}

void PolygonShape::draw(QPainter* painter) const
{
    if (m_polygon.size() < 3) return;

    QPen pen(m_strokeColor, m_strokeWidth);
    painter->setPen(pen);
    if (m_fillColor.alpha() > 0) {
        painter->setBrush(QBrush(m_fillColor));
    }
    painter->drawPolygon(m_polygon);
}

bool PolygonShape::contains(const QPointF& point) const
{
    if (m_polygon.size() < 3) return false;
    QPainterPath path;
    path.addPolygon(m_polygon);
    return path.contains(point);
}

QRectF PolygonShape::boundingRect() const
{
    if (m_polygon.isEmpty()) return QRectF();
    return m_polygon.boundingRect().adjusted(-10, -10, 10, 10);
}

void PolygonShape::serialize(QDataStream& stream) const
{
    stream << static_cast<int>(type());
    stream << m_strokeColor;
    stream << m_fillColor;
    stream << m_strokeWidth;
    stream << m_position;
    stream << m_selected;
    stream << m_polygon;
}

void PolygonShape::deserialize(QDataStream& stream)
{
    stream >> m_strokeColor;
    stream >> m_fillColor;
    stream >> m_strokeWidth;
    stream >> m_position;
    stream >> m_selected;
    stream >> m_polygon;
}

// ==================== FreehandShape ====================
void FreehandShape::draw(QPainter* painter) const
{
    if (m_points.size() < 2) return;

    QPen pen(m_strokeColor, m_strokeWidth);
    painter->setPen(pen);
    QPainterPath path;
    path.moveTo(m_points.first());
    for (int i = 1; i < m_points.size(); ++i) {
        path.lineTo(m_points[i]);
    }
    painter->drawPath(path);
}

bool FreehandShape::contains(const QPointF& point) const
{
    if (m_points.size() < 2) return false;
    QPainterPath path;
    path.moveTo(m_points.first());
    for (int i = 1; i < m_points.size(); ++i) {
        path.lineTo(m_points[i]);
    }
    QPainterPathStroker stroker;
    stroker.setWidth(10);
    QPainterPath strokedPath = stroker.createStroke(path);
    return strokedPath.contains(point);
}

QRectF FreehandShape::boundingRect() const
{
    if (m_points.isEmpty()) return QRectF();
    QRectF rect;
    for (const auto& p : m_points) {
        rect = rect.united(QRectF(p.x(), p.y(), 0, 0));
    }
    return rect.adjusted(-10, -10, 10, 10);
}

void FreehandShape::serialize(QDataStream& stream) const
{
    stream << static_cast<int>(type());
    stream << m_strokeColor;
    stream << m_fillColor;
    stream << m_strokeWidth;
    stream << m_position;
    stream << m_selected;
    stream << m_points;
}

void FreehandShape::deserialize(QDataStream& stream)
{
    stream >> m_strokeColor;
    stream >> m_fillColor;
    stream >> m_strokeWidth;
    stream >> m_position;
    stream >> m_selected;
    stream >> m_points;
}