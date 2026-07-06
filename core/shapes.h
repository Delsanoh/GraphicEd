#ifndef SHAPES_H
#define SHAPES_H

#include "Shape.h"
#include <QVector>

class LineShape : public Shape
{
public:
    LineShape() = default;
    LineShape(const QPointF& start, const QPointF& end);

    ShapeType type() const override { return ShapeType::Line; }
    void draw(QPainter* painter) const override;
    bool contains(const QPointF& point) const override;
    QRectF boundingRect() const override;
    Shape* clone() const override { return new LineShape(*this); }

    void setEndPoint(const QPointF& end) { m_end = end; }
    QPointF getStart() const { return m_start; }
    QPointF getEnd() const { return m_end; }
    void setStart(const QPointF& start) { m_start = start; }
    void setEnd(const QPointF& end) { m_end = end; }

    void serialize(QDataStream& stream) const override;
    void deserialize(QDataStream& stream) override;

private:
    QPointF m_start{0, 0};
    QPointF m_end{100, 100};
};

class RectangleShape : public Shape
{
public:
    RectangleShape() = default;
    RectangleShape(const QPointF& topLeft, const QPointF& bottomRight);

    ShapeType type() const override { return ShapeType::Rectangle; }
    void draw(QPainter* painter) const override;
    bool contains(const QPointF& point) const override;
    QRectF boundingRect() const override;
    Shape* clone() const override { return new RectangleShape(*this); }

    void setRect(const QRectF& rect) { m_rect = rect; }
    QRectF getRect() const { return m_rect; }
    void serialize(QDataStream& stream) const override;
    void deserialize(QDataStream& stream) override;

private:
    QRectF m_rect{0, 0, 100, 80};
};

class EllipseShape : public Shape
{
public:
    EllipseShape() = default;
    EllipseShape(const QRectF& rect);

    ShapeType type() const override { return ShapeType::Ellipse; }
    void draw(QPainter* painter) const override;
    bool contains(const QPointF& point) const override;
    QRectF boundingRect() const override;
    Shape* clone() const override { return new EllipseShape(*this); }

    void setRect(const QRectF& rect) { m_rect = rect; }
    QRectF getRect() const { return m_rect; }
    void serialize(QDataStream& stream) const override;
    void deserialize(QDataStream& stream) override;

private:
    QRectF m_rect{0, 0, 100, 80};
};

class CircleShape : public Shape
{
public:
    CircleShape() = default;
    CircleShape(const QPointF& center, double radius);

    ShapeType type() const override { return ShapeType::Circle; }
    void draw(QPainter* painter) const override;
    bool contains(const QPointF& point) const override;
    QRectF boundingRect() const override;
    Shape* clone() const override { return new CircleShape(*this); }

    void setCenter(const QPointF& center) { m_center = center; }
    void setRadius(double radius) { m_radius = radius; }
    QPointF getCenter() const { return m_center; }
    void serialize(QDataStream& stream) const override;
    void deserialize(QDataStream& stream) override;

private:
    QPointF m_center{50, 50};
    double m_radius{40};
};

class PolygonShape : public Shape
{
public:
    PolygonShape() = default;
    PolygonShape(const QPolygonF& polygon);

    ShapeType type() const override { return ShapeType::Polygon; }
    void draw(QPainter* painter) const override;
    bool contains(const QPointF& point) const override;
    QRectF boundingRect() const override;
    Shape* clone() const override { return new PolygonShape(*this); }

    void addPoint(const QPointF& point) { m_polygon << point; }
    void setPolygon(const QPolygonF& polygon) { m_polygon = polygon; }
    void clearPoints() { m_polygon.clear(); }
    int pointCount() const { return m_polygon.size(); }
    QPolygonF getPolygon() const { return m_polygon; }
    void serialize(QDataStream& stream) const override;
    void deserialize(QDataStream& stream) override;

private:
    QPolygonF m_polygon;
};

class FreehandShape : public Shape
{
public:
    FreehandShape() = default;

    ShapeType type() const override { return ShapeType::Freehand; }
    void draw(QPainter* painter) const override;
    bool contains(const QPointF& point) const override;
    QRectF boundingRect() const override;
    Shape* clone() const override { return new FreehandShape(*this); }

    void addPoint(const QPointF& point) { m_points << point; }
    void setPoints(const QVector<QPointF>& points) { m_points = points; }
    void clearPoints() { m_points.clear(); }
    QVector<QPointF> getPoints() const { return m_points; }
    void serialize(QDataStream& stream) const override;
    void deserialize(QDataStream& stream) override;

private:
    QVector<QPointF> m_points;
};

#endif