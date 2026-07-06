// io/FileManager.cpp
#include "FileManager.h"
#include <QFile>
#include <QDataStream>
#include <QImage>
#include <QPainter>
#include <QMessageBox>

bool FileManager::saveScene(Scene* scene, const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_0);
    return scene->save(stream);
}

bool FileManager::loadScene(Scene* scene, const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_0);
    return scene->load(stream);
}

bool FileManager::exportImage(Scene* scene, const QString& filename, const QSize& size)
{
    QImage image(size, QImage::Format_ARGB32);
    image.fill(Qt::white);

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);

    for (Shape* shape : scene->shapes()) {
        shape->draw(&painter);
    }

    return image.save(filename);
}