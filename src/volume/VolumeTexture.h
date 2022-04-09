//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_VOLUMETEXTURE_H
#define VIS_PROJECT_VOLUMETEXTURE_H

#include <memory>
#include <vector>
#include <span>


#include <QObject>
#include <QOpenGLExtraFunctions>
#include "volume.h"
#include "ShaderEnvironment.h"
#include "GLTex.h"
#include "../util/MoveCell.h"
#include "../oxidize.h"

const i32 BLOCK_DIM{ 16 };
const f32 BLOCK_DIM_F{ static_cast<f32>(BLOCK_DIM) };
const i32 BLOCK_SIZE{ BLOCK_DIM*BLOCK_DIM*BLOCK_DIM };

class VolumeTexture;

struct VolumeBlock{
    VolumeBlock(const VolumeTexture& vol, i32 xMin, i32 yMin, i32 zMin);

    f32 min;
    f32 max;
};

class VolumeTexture : public QObject, protected QOpenGLExtraFunctions {
    Q_OBJECT
public:
    NO_COPY(VolumeTexture);
    VolumeTexture(VolumeTexture&& volumeTexture) = delete;
    VolumeTexture& operator=(VolumeTexture&& volumeTexture) = delete;

    VolumeTexture(std::shared_ptr<ShaderEnvironment> shaderEnv);

    fn bind() -> void;
    fn unbind() -> void;
    fn bindGradient() -> void;
    fn unbindGradient() -> void;
    fn bindHistogram() -> void;
    fn unbindHistogram() -> void;
    fn bindVBPT(u32 unit) -> void;
    fn unbindVBPT(u32 unit) -> void;
    fn getVolume() -> Option<Volume>&;
    fn getVolume() const -> const Option<Volume>&;

    fn buildTree() -> void;
    fn buildSumAreaTable(std::span<std::array<f32, 4>> transferFn) -> QList<f32>;
    fn classifyTree(const QList<f32>& sumAreaTable) -> void;

    fn visibleBlockPositions() -> QList<QVector3D>&;
    fn visibleBlockPositions() const -> const QList<QVector3D>&;

signals:
    fn newVolume() -> void;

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
    GLTex visible_block_position_tex;
    bool initialized;

    QList<QVector3D> visible_block_positions;
    QList<VolumeBlock> blocks;
    std::vector<bool> blocks_visible;
    bool block_position_update_needed{};
    i32 x_block_count{}, y_block_count{}, z_block_count{};
};


#endif //VIS_PROJECT_VOLUMETEXTURE_H
