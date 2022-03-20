//
// Created by janek on 04.02.22.
//

#include <QDebug>
#include "VolumeTexture.h"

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

        emit requestUpdate();
    } else {
        qCritical() << "Volume was empty";
    }
}

fn VolumeTexture::hasTexture() const -> bool {
    return volume.has_value();
}

fn VolumeTexture::deleteTexture() -> void {
    TRY(tex).destroy();
    TRY(gradient).destroy();
    TRY(histogram).destroy();
}

fn VolumeTexture::getVolume() -> Option<Volume>& {
    return volume;
}

fn VolumeTexture::init() -> void {
    if (!initialized) {
        initializeOpenGLFunctions();
        create1DImage(histogram, 4096, QOpenGLTexture::R32F);
        initialized = true;
    }
}

