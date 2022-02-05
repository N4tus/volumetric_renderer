//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_VOLUMETEXTURE_H
#define VIS_PROJECT_VOLUMETEXTURE_H

#include <QObject>
#include <QOpenGLExtraFunctions>
#include <QOpenGLTexture>
#include <optional>
#include "volume.h"


class VolumeTexture : public QObject, protected QOpenGLExtraFunctions {
    Q_OBJECT
public:
    explicit VolumeTexture(QObject* parent, Volume&& volume);
    explicit VolumeTexture(Volume&& volume);
    explicit VolumeTexture(QObject* parent = nullptr);

    fn override_volume(Volume&& vol) -> void;
    fn bind() -> void;
    fn unbind() -> void;
private:
    enum Flags : u8 {
        Dirty = 1 << 0,
        Initialized = 1 << 1,
    };
    std::optional<Volume> volume;
    QOpenGLTexture tex;
    u8 flags;
};


#endif //VIS_PROJECT_VOLUMETEXTURE_H
