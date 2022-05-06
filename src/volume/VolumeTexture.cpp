//
// Created by janek on 04.02.22.
//

#include <QDebug>
#include "TransferFunction.h"
#include "VolumeTexture.h"

VolumeBlock::VolumeBlock(const Volume& volume, i32 xMin, i32 yMin, i32 zMin) {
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

VolumeTexture::VolumeTexture(std::shared_ptr<ShaderEnvironment> shaderEnv) :
    volume{std::nullopt},
    shader_env{std::move(shaderEnv)},
    tex{QOpenGLTexture::Target3D},
    gradient{QOpenGLTexture::Target3D},
    histogram{QOpenGLTexture::Target1D},
    initialized{false}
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

fn VolumeTexture::overrideVolume(MoveCell<Volume> pVol) -> void {
    if (auto vol{ pVol.take() }; vol) {
        volume = std::move(*vol);
        init();
        TRY(tex).destroy();
        TRY(gradient).destroy();
        tex.create3DImage(volume->width, volume->height, volume->depth);

        i32 grnGX = std::ceil(static_cast<f32>(volume->width)/3.0);
        i32 grnGY = std::ceil(static_cast<f32>(volume->height)/3.0);
        i32 grnGZ = std::ceil(static_cast<f32>(volume->depth)/3.0);
        gradient.create3DImage(grnGX, grnGY, grnGZ, QOpenGLTexture::RGBA32F);

        let data{ reinterpret_cast<const void*>(volume->data.data()) };

        GLTex rawGradient{QOpenGLTexture::Target3D};
        rawGradient.create3DImage(volume->width, volume->height, volume->depth, QOpenGLTexture::RGBA32F);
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
        histogramImmediate.create1DImage(4096, QOpenGLTexture::R32U);
        shader_env->histogram_gradient.bind();
        glBindImageTexture(0, tex.textureId(), 0, GL_TRUE, 0, GL_READ_ONLY, GL_R32F);
        glBindImageTexture(1, rawGradient.textureId(), 0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA32F);
        glBindImageTexture(2, histogramImmediate.textureId(), 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32UI);
        glDispatchCompute(nGX, nGY, nGZ);
        shader_env->histogram_gradient.release();

        shader_env->low_pass.bind();
        glBindImageTexture(0, rawGradient.textureId(), 0, GL_TRUE, 0, GL_READ_ONLY, GL_RGBA32F);
        glBindImageTexture(1, gradient.textureId(), 0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA32F);
        // yes, it is divided by 9 in total
        glDispatchCompute(grnGX, grnGY, grnGZ);
        shader_env->low_pass.release();
        rawGradient.destroy();

        shader_env->histogram_postprocess.bind();
        glBindImageTexture(0, histogramImmediate.textureId(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32UI);
        glBindImageTexture(1, histogram.textureId(), 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R32F);
        glDispatchCompute(1, 1, 1);
        shader_env->histogram_postprocess.release();

        histogramImmediate.release();
        histogramImmediate.destroy();

        volume->buildTree();

        emit newVolumeTransFnUpdate();
        emit newVolumeDataRendererUpdate();
    } else {
        qCritical() << "Volume was empty";
    }
}

fn VolumeTexture::deleteTexture() -> void {
    TRY(tex).destroy();
    TRY(gradient).destroy();
    TRY(histogram).destroy();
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
        histogram.create1DImage(4096);
        initialized = true;
    }
}
