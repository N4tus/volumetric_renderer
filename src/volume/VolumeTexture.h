//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_VOLUMETEXTURE_H
#define VIS_PROJECT_VOLUMETEXTURE_H

#include <memory>

#include <QObject>
#include <QOpenGLExtraFunctions>
#include <optional>
#include "volume.h"
#include "../util/MoveCell.h"
#include "ShaderEnvironment.h"
#include "GLTex.h"

class VolumeTexture : public QObject, protected QOpenGLExtraFunctions {
    Q_OBJECT
public:
    NO_COPY(VolumeTexture);
    VolumeTexture(VolumeTexture&& volumeTexture) = delete;
    VolumeTexture& operator=(VolumeTexture&& volumeTexture) = delete;

    VolumeTexture(std::shared_ptr<ShaderEnvironment> shaderEnv);

    [[nodiscard]]
    fn hasTexture() const -> bool;
    fn bind() -> void;
    fn unbind() -> void;
    fn bindGradient() -> void;
    fn unbindGradient() -> void;
    fn bindHistogram() -> void;
    fn unbindHistogram() -> void;
    fn getVolume() -> Option<Volume>&;

signals:
    fn requestUpdate() -> void;

public slots:
    fn overrideVolume(MoveCell<Volume> vol) -> void;
    fn deleteTexture() -> void;

private:
    fn init() -> void;

private:
    std::shared_ptr<ShaderEnvironment> shader_env;
    Option<Volume> volume;
    GLTex tex;
    GLTex gradient;
    GLTex histogram;
    bool initialized;
};


#endif //VIS_PROJECT_VOLUMETEXTURE_H
