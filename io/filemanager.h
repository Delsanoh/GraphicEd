// io/FileManager.h
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <QString>
#include "../core/Scene.h"

class FileManager
{
public:
    static bool saveScene(Scene* scene, const QString& filename);
    static bool loadScene(Scene* scene, const QString& filename);
    static bool exportImage(Scene* scene, const QString& filename, const QSize& size);
};

#endif