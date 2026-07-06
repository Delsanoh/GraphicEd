#include "ShapeProperties.h"
#include "CanvasWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QColorDialog>
#include <QGroupBox>
#include <QFrame>

ShapeProperties::ShapeProperties(CanvasWidget* canvas, QWidget* parent)
    : QWidget(parent), m_canvas(canvas)
{
    setupUI();
    updateProperties();
}

void ShapeProperties::setupUI()
{
    setStyleSheet(
        "QGroupBox {"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.1);"
        "   border-radius: 10px;"
        "   margin-top: 10px;"
        "   padding-top: 10px;"
        "   background: rgba(18, 40, 34, 0.5);"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   left: 10px;"
        "   padding: 0 6px;"
        "   color: #8ab8aa;"
        "   font-size: 12px;"
        "}"
        "QLabel {"
        "   color: #8ab8aa;"
        "   font-size: 12px;"
        "   padding: 2px 4px;"
        "}"
        "QPushButton {"
        "   background: rgba(255,255,255,0.05);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.12);"
        "   border-radius: 6px;"
        "   padding: 4px 12px;"
        "   font-size: 12px;"
        "}"
        "QPushButton:hover {"
        "   background: rgba(100, 200, 150, 0.12);"
        "   border: 1px solid rgba(100, 200, 150, 0.2);"
        "}"
        "QPushButton:pressed {"
        "   background: rgba(100, 200, 150, 0.2);"
        "}"
        "QSpinBox {"
        "   background: rgba(18, 40, 34, 0.6);"
        "   color: #d4ede8;"
        "   border: 1px solid rgba(100, 200, 150, 0.12);"
        "   border-radius: 6px;"
        "   padding: 2px 4px;"
        "   font-size: 12px;"
        "   selection-background-color: rgba(100, 200, 150, 0.2);"
        "}"
        "QSpinBox::up-button, QSpinBox::down-button {"
        "   background: transparent;"
        "   border: none;"
        "   color: #8ab8aa;"
        "   width: 16px;"
        "}"
        "QSpinBox::up-button:hover, QSpinBox::down-button:hover {"
        "   background: rgba(100, 200, 150, 0.08);"
        "   border-radius: 3px;"
        "}"
        "QFrame#line {"
        "   background: rgba(100, 200, 150, 0.06);"
        "   max-height: 1px;"
        "}"
        );

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(8, 8, 8, 8);

    // ========== Цвет линии ==========
    QGroupBox* colorGroup = new QGroupBox("Цвет линии");
    QHBoxLayout* colorLayout = new QHBoxLayout(colorGroup);
    colorLayout->setContentsMargins(8, 6, 8, 6);
    colorLayout->setSpacing(8);

    QPushButton* colorBtn = new QPushButton("Изменить");
    colorBtn->setObjectName("colorBtn");
    colorBtn->setFixedHeight(28);
    connect(colorBtn, &QPushButton::clicked, this, &ShapeProperties::onColorChanged);
    colorLayout->addWidget(colorBtn);

    QLabel* colorPreview = new QLabel("■");
    colorPreview->setObjectName("colorPreview");
    colorPreview->setStyleSheet("font-size: 20px; color: white;");
    colorLayout->addWidget(colorPreview);

    colorLayout->addStretch();
    mainLayout->addWidget(colorGroup);

    // ========== Цвет заливки ==========
    QGroupBox* fillGroup = new QGroupBox("Заливка");
    QHBoxLayout* fillLayout = new QHBoxLayout(fillGroup);
    fillLayout->setContentsMargins(8, 6, 8, 6);
    fillLayout->setSpacing(8);

    QPushButton* fillBtn = new QPushButton("Изменить");
    fillBtn->setObjectName("fillBtn");
    fillBtn->setFixedHeight(28);
    connect(fillBtn, &QPushButton::clicked, this, &ShapeProperties::onFillChanged);
    fillLayout->addWidget(fillBtn);

    QLabel* fillPreview = new QLabel("■");
    fillPreview->setObjectName("fillPreview");
    fillPreview->setStyleSheet("font-size: 20px;");
    fillLayout->addWidget(fillPreview);

    fillLayout->addStretch();
    mainLayout->addWidget(fillGroup);

    // ========== Толщина ==========
    QGroupBox* widthGroup = new QGroupBox("Толщина линии");
    QHBoxLayout* widthLayout = new QHBoxLayout(widthGroup);
    widthLayout->setContentsMargins(8, 6, 8, 6);
    widthLayout->setSpacing(8);

    QSpinBox* widthSpin = new QSpinBox();
    widthSpin->setObjectName("widthSpin");
    widthSpin->setRange(1, 20);
    widthSpin->setValue(2);
    widthSpin->setFixedWidth(60);
    widthSpin->setAlignment(Qt::AlignCenter);
    connect(widthSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &ShapeProperties::onWidthChanged);
    widthLayout->addWidget(widthSpin);

    QLabel* pxLabel = new QLabel("px");
    pxLabel->setStyleSheet("color: rgba(180,220,200,0.4); font-size: 11px;");
    widthLayout->addWidget(pxLabel);

    widthLayout->addStretch();
    mainLayout->addWidget(widthGroup);

    // ========== Разделитель ==========
    QFrame* line = new QFrame();
    line->setObjectName("line");
    line->setFrameShape(QFrame::HLine);
    mainLayout->addWidget(line);

    // ========== Информация ==========
    QLabel* infoLabel = new QLabel("Выберите фигуру для изменения свойств");
    infoLabel->setStyleSheet("color: rgba(180,220,200,0.25); font-size: 11px; font-style: italic; padding: 4px;");
    infoLabel->setWordWrap(true);
    infoLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(infoLabel);

    mainLayout->addStretch();
}

void ShapeProperties::updateProperties()
{
    // Получаем текущие значения из холста
    // В реальном приложении нужно получать их из выделенной фигуры
}

void ShapeProperties::onColorChanged()
{
    QColor color = QColorDialog::getColor(m_currentColor, this, "Выберите цвет линии");
    if (color.isValid()) {
        m_currentColor = color;
        m_canvas->setStrokeColor(color);

        QLabel* preview = findChild<QLabel*>("colorPreview");
        if (preview) {
            preview->setStyleSheet(QString("font-size: 20px; color: %1;").arg(color.name()));
        }
    }
}

void ShapeProperties::onFillChanged()
{
    QColor color = QColorDialog::getColor(m_currentFill, this, "Выберите цвет заливки");
    if (color.isValid()) {
        m_currentFill = color;
        m_canvas->setFillColor(color);

        QLabel* preview = findChild<QLabel*>("fillPreview");
        if (preview) {
            if (color.alpha() == 0) {
                preview->setStyleSheet("font-size: 20px; color: rgba(180,220,200,0.2);");
                preview->setText("∅");
            } else {
                preview->setStyleSheet(QString("font-size: 20px; color: %1;").arg(color.name()));
                preview->setText("■");
            }
        }
    }
}

void ShapeProperties::onWidthChanged()
{
    QSpinBox* spin = findChild<QSpinBox*>("widthSpin");
    if (spin) {
        m_currentWidth = spin->value();
        m_canvas->setStrokeWidth(m_currentWidth);
    }
}