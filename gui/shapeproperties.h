#ifndef SHAPEPROPERTIES_H
#define SHAPEPROPERTIES_H

#include <QWidget>
#include <QColor>

class CanvasWidget;

class ShapeProperties : public QWidget
{
    Q_OBJECT

public:
    explicit ShapeProperties(CanvasWidget* canvas, QWidget* parent = nullptr);

public slots:
    void updateProperties();

private slots:
    void onColorChanged();
    void onFillChanged();
    void onWidthChanged();

private:
    void setupUI();

    CanvasWidget* m_canvas;
    QColor m_currentColor;
    QColor m_currentFill;
    int m_currentWidth;
};

#endif