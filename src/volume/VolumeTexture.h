//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_VOLUMETEXTURE_H
#define VIS_PROJECT_VOLUMETEXTURE_H

#include <memory>

#include <QObject>
#include <QOpenGLExtraFunctions>
#include <QOpenGLTexture>
#include <optional>
#include "volume.h"
#include "../util/MoveCell.h"

class VolumeTexture : public QObject, protected QOpenGLExtraFunctions {
    Q_OBJECT
public:
    NO_COPY(VolumeTexture);
    VolumeTexture(VolumeTexture&& volumeTexture) = delete;
    VolumeTexture& operator=(VolumeTexture&& volumeTexture) = delete;

    VolumeTexture();

    [[nodiscard]]
    fn hasTexture() const -> bool;
    fn bind() -> void;
    fn unbind() -> void;
    fn getVolume() -> Option<Volume>&;

signals:
    fn requestUpdate() -> void;

public slots:
    fn overrideVolume(MoveCell<Volume> vol) -> void;
    fn deleteTexture() -> void;

private:
    enum Flags : u8 {
        Dirty = 1 << 0,
        Initialize = 1 << 1,
    };
    Option<Volume> volume;
    QOpenGLTexture tex;
    u8 flags;
};


#endif //VIS_PROJECT_VOLUMETEXTURE_H
