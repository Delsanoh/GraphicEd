QT += core widgets testlib

CONFIG += c++17 console
CONFIG -= app_bundle

TARGET = VectorEditorTests
TEMPLATE = app

INCLUDEPATH += . core gui io

SOURCES += \
    test_scene.cpp \
    core/Shape.cpp \
    core/Shapes.cpp \
    core/Scene.cpp \
    gui/CanvasWidget.cpp \
    gui/ShapeProperties.cpp \
    io/FileManager.cpp

HEADERS += \
    core/Shape.h \
    core/Shapes.h \
    core/Scene.h \
    gui/CanvasWidget.h \
    gui/ShapeProperties.h \
    io/FileManager.h

QMAKE_CXXFLAGS += -std=c++17

win32: {
    CONFIG += console
}