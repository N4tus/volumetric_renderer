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

signals:
    fn request_update() -> void;

public slots:
    fn override_volume(MoveCell<Volume> vol) -> void;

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
