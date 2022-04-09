//
// Created by janek on 04.02.22.
//

#include <QDebug>
#include "TransferFunction.h"
#include "VolumeTexture.h"

VolumeTexture::VolumeTexture(std::shared_ptr<ShaderEnvironment> shaderEnv) :
    volume{std::nullopt},
    shader_env{std::move(shaderEnv)},
    tex{QOpenGLTexture::Target3D},
    gradient{QOpenGLTexture::Target3D},
    histogram{QOpenGLTexture::Target1D},
    visible_block_position_tex{QOpenGLTexture::Target1D},
    initialized{false},
    block_position_update_needed{ true },
    x_block_count{0},
    y_block_count{0},
    z_block_count{0}
{
}

fn VolumeTexture::bind() -> void {
    init();
    TRY(tex).bind();
}

fn VolumeTexture::unbind() -> void {
    TRY(tex).release();
}

fn VolumeTexture::bindGradient() -> void {
    init();
    TRY(gradient).bind();
}

fn VolumeTexture::unbindGradient() -> void {
    TRY(gradient).release();
}

fn VolumeTexture::bindHistogram() -> void {
    init();
    TRY(histogram).bind();
}

fn VolumeTexture::unbindHistogram() -> void {
    TRY(histogram).release();
}

fn VolumeTexture::bindVBPT(u32 unit) -> void {
    init();
    if (visible_block_position_tex) {
        glBindImageTexture(unit, visible_block_position_tex.textureId(), 0, GL_TRUE, 0, GL_READ_ONLY, GL_RGBA32F);
    }
}

fn VolumeTexture::unbindVBPT(u32 unit) -> void {
   glBindImageTexture(unit, 0, 0, GL_TRUE, 0, GL_READ_ONLY, GL_RGBA32F);
}

fn create1DImage(QOpenGLTexture& t, i32 size, QOpenGLTexture::TextureFormat format) {
    t.setBorderColor(0.0f, 0.0f, 0.0f, 0.0f);
    t.setWrapMode(QOpenGLTexture::ClampToBorder);
    t.setFormat(format);
    t.setMinificationFilter(QOpenGLTexture::Linear);
    t.setMagnificationFilter(QOpenGLTexture::Linear);
    t.setAutoMipMapGenerationEnabled(false);
    t.setSize(size);
    t.allocateStorage();
}

fn create3DImage(QOpenGLTexture& t, i32 width, i32 height, i32 depth) {
    t.setBorderColor(0.0f, 0.0f, 0.0f, 0.0f);
    t.setWrapMode(QOpenGLTexture::ClampToBorder);
    t.setFormat(QOpenGLTexture::R32F);
    t.setMinificationFilter(QOpenGLTexture::Linear);
    t.setMagnificationFilter(QOpenGLTexture::Linear);
    t.setAutoMipMapGenerationEnabled(false);
    t.setSize(width, height, depth);
    t.allocateStorage();
}

fn VolumeTexture::overrideVolume(MoveCell<Volume> pVol) -> void {
    if (auto vol{ pVol.take() }; vol) {
        volume = std::move(*vol);
        init();
        TRY(tex).destroy();
        TRY(gradient).destroy();
        create3DImage(tex, volume->width, volume->height, volume->depth);
        create3DImage(gradient, volume->width, volume->height, volume->depth);

        let data{ reinterpret_cast<const void*>(volume->data.data()) };
        tex.setData(
                  0,
                  0,
                  0,
                volume->width,
                volume->height,
                volume->depth,
                  QOpenGLTexture::Red,
                  QOpenGLTexture::UInt16,
                data
        );

        i32 gSX = 4, gSY = 4, gSZ = 4;
        i32 nGX = std::ceil(static_cast<f32>(volume->width)/static_cast<f32>(gSX));
        i32 nGY = std::ceil(static_cast<f32>(volume->height)/static_cast<f32>(gSY));
        i32 nGZ = std::ceil(static_cast<f32>(volume->depth)/static_cast<f32>(gSZ));

        GLTex histogramImmediate{QOpenGLTexture::Target1D};
        create1DImage(histogramImmediate, 4096, QOpenGLTexture::R32U);
        shader_env->histogram_gradient.bind();
        glBindImageTexture(0, tex.textureId(), 0, GL_TRUE, 0, GL_READ_ONLY, GL_R32F);
        glBindImageTexture(1, gradient.textureId(), 0, GL_TRUE, 0, GL_WRITE_ONLY, GL_R32F);
        glBindImageTexture(2, histogramImmediate.textureId(), 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32UI);
        glDispatchCompute(nGX, nGY, nGZ);
        shader_env->histogram_gradient.release();

        shader_env->histogram_postprocess.bind();
        glBindImageTexture(0, histogramImmediate.textureId(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32UI);
        glBindImageTexture(1, histogram.textureId(), 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R32F);
        glDispatchCompute(1, 1, 1);
        shader_env->histogram_postprocess.release();

        histogramImmediate.release();
        histogramImmediate.destroy();

        buildTree();

        emit newVolume();
    } else {
        qCritical() << "Volume was empty";
    }
}

fn VolumeTexture::deleteTexture() -> void {
    TRY(tex).destroy();
    TRY(gradient).destroy();
    TRY(histogram).destroy();
    TRY(visible_block_position_tex).destroy();
}

fn VolumeTexture::getVolume() -> Option<Volume>& {
    return volume;
}

fn VolumeTexture::getVolume() const -> const Option<Volume>& {
    return volume;
}

fn VolumeTexture::init() -> void {
    if (!initialized) {
        initializeOpenGLFunctions();
        create1DImage(histogram, 4096, QOpenGLTexture::R32F);
        initialized = true;
    }
}

fn VolumeTexture::buildTree() -> void {
    if (volume) {
        blocks.clear();
        x_block_count = static_cast<i32>(std::ceil(static_cast<f32>(volume->width) / static_cast<f32>(BLOCK_DIM)));
        y_block_count = static_cast<i32>(std::ceil(static_cast<f32>(volume->height) / static_cast<f32>(BLOCK_DIM)));
        z_block_count = static_cast<i32>(std::ceil(static_cast<f32>(volume->depth) / static_cast<f32>(BLOCK_DIM)));

        for (let z : ints(0, z_block_count) | MAP(it * BLOCK_DIM)) {
            for (let y : ints(0, y_block_count) | MAP(it * BLOCK_DIM)) {
                for (let x : ints(0, x_block_count) | MAP(it * BLOCK_DIM)) {
                    blocks.emplace_back(*this, x, y, z);
                }
            }
        }

        blocks_visible.resize(blocks.size(), true);
        block_position_update_needed = true;
    }
}

fn VolumeTexture::classifyTree(const QList<f32>& sumAreaTable) -> void {
    auto visibleBlockCount{0};
    for (auto[block, block_visible] : zip(blocks, blocks_visible)) {
        let minIdx{ static_cast<i32>(block.min * static_cast<f32>(sumAreaTable.size()-1)) };
        let maxIdx{ static_cast<i32>(block.max * static_cast<f32>(sumAreaTable.size()-1)) };
        let opacitySum{ sumAreaTable[maxIdx] - sumAreaTable[minIdx] };
        bool wasVisible{ block_visible };
        block_visible = opacitySum != 0.0f;
        if (block_visible) {
            visibleBlockCount++;
        }

        block_position_update_needed |= wasVisible != block_visible;
    }

    if (block_position_update_needed) {
        visible_block_positions.resize(visibleBlockCount);
        for (let[i, blockPositionIndex]
                : blocks_visible
                | enumerate
                | FILTER(it.second)
                | enumerate
                | MAP(std::make_tuple(it.second.first, static_cast<i64>(it.first)))
        ) {
            let blockZ{ i / (x_block_count * y_block_count) };
            let blockY{(i - blockZ*x_block_count*y_block_count) / x_block_count };
            let blockX{ i - blockZ*x_block_count*y_block_count - blockY*x_block_count };

            let volumeX{ static_cast<f32>(blockX * BLOCK_DIM) };
            let volumeY{ static_cast<f32>(blockY * BLOCK_DIM) };
            let volumeZ{ static_cast<f32>(blockZ * BLOCK_DIM) };

            visible_block_positions[blockPositionIndex] = QVector3D{volumeX, volumeY, volumeZ };
        }

        TRY(visible_block_position_tex).destroy();
        create1DImage(visible_block_position_tex, visibleBlockCount, QOpenGLTexture::RGBA32F);
        visible_block_position_tex.setData(QOpenGLTexture::RGB, QOpenGLTexture::Float32, visible_block_positions.data());

        block_position_update_needed = false;
    }
}

fn VolumeTexture::buildSumAreaTable(std::span<std::array<f32, 4>> transferFn) -> QList<f32> {
    QList<f32> sumAreaTable(static_cast<isize>(transferFn.size()), 0.0f);
    let transferFnOpacity{ transferFn | MAP(it[3]) };
    std::exclusive_scan(
            transferFnOpacity.begin(),  transferFnOpacity.end(),
            sumAreaTable.begin(), 0.0f
    );

    return sumAreaTable;
}

fn VolumeTexture::visibleBlockPositions() -> QList<QVector3D>& {
    return visible_block_positions;
}

fn VolumeTexture::visibleBlockPositions() const -> const QList<QVector3D>& {
    return visible_block_positions;
}

VolumeBlock::VolumeBlock(const VolumeTexture& vol, i32 xMin, i32 yMin, i32 zMin) {
    let& volume{ *vol.getVolume() };
    let xMax{ std::min(xMin+BLOCK_DIM, static_cast<i32>(volume.width)) };
    let yMax{ std::min(yMin+BLOCK_DIM, static_cast<i32>(volume.height)) };
    let zMax{ std::min(zMin+BLOCK_DIM, static_cast<i32>(volume.depth)) };

    min = 1.0;
    max = 0.0;

    for (let z : ints(zMin, zMax)) {
        for (let y : ints(yMin, yMax)) {
            for (let x : ints(xMin, xMax)) {
                let vV{ volume[{x, y, z}] };
                min = std::min(min, vV);
                max = std::max(max, vV);
            }
        }
    }
}
