QT += core widgets gui

CONFIG += c++17

TARGET = VectorEditor
TEMPLATE = app

SOURCES += \
    main.cpp \
    core/Shape.cpp \
    core/Shapes.cpp \
    core/Scene.cpp \
    gui/MainWindow.cpp \
    gui/CanvasWidget.cpp \
    gui/ShapeProperties.cpp \
    io/FileManager.cpp

HEADERS += \
    core/Shape.h \
    core/Shapes.h \
    core/Scene.h \
    gui/MainWindow.h \
    gui/CanvasWidget.h \
    gui/ShapeProperties.h \
    io/FileManager.h

QMAKE_CXXFLAGS += -std=c++17

DISTFILES += \
    build/.gitignore