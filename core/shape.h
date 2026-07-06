#ifndef SHAPE_H
#define SHAPE_H

#include <QPointF>
#include <QColor>
#include <QRectF>
#include <QPainter>
#include <QDataStream>

enum class ShapeType {
    Line, Rectangle, Ellipse, Circle, Polygon, Freehand
};

class Shape
{
public:
    virtual ~Shape() = default;

    virtual ShapeType type() const = 0;
    virtual void draw(QPainter* painter) const = 0;
    virtual bool contains(const QPointF& point) const = 0;
    virtual QRectF boundingRect() const = 0;
    virtual Shape* clone() const = 0;

    void setStrokeColor(const QColor& color) { m_strokeColor = color; }
    QColor strokeColor() const { return m_strokeColor; }

    void setFillColor(const QColor& color) { m_fillColor = color; }
    QColor fillColor() const { return m_fillColor; }

    void setStrokeWidth(int width) { m_strokeWidth = width; }
    int strokeWidth() const { return m_strokeWidth; }

    void setSelected(bool selected) { m_selected = selected; }
    bool isSelected() const { return m_selected; }

    void setPosition(const QPointF& pos) { m_position = pos; }
    QPointF position() const { return m_position; }

    virtual void serialize(QDataStream& stream) const = 0;
    virtual void deserialize(QDataStream& stream) = 0;

protected:
    QColor m_strokeColor{Qt::white};
    QColor m_fillColor{Qt::transparent};
    int m_strokeWidth{2};
    bool m_selected{false};
    QPointF m_position{0, 0};
};

#endif