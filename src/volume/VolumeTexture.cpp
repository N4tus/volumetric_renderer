//
// Created by janek on 04.02.22.
//

#include <QDebug>
#include "VolumeTexture.h"

VolumeTexture::VolumeTexture() :
    volume{std::nullopt},
    tex{QOpenGLTexture::Target3D},
    flags{Flags::Initialize}
{
}

fn VolumeTexture::bind() -> void {
    using Flags = VolumeTexture::Flags;

    if (flags & Flags::Initialize) {
        initializeOpenGLFunctions();
        flags &= ~Flags::Initialize;
    }
    if (flags & Flags::Dirty) {
        if (tex.isCreated()) {
            tex.destroy();
        }
        if (volume) {
            auto& t{ tex };
            t.setBorderColor(1.0f, 1.0f, 1.0f, 1.0f);
            t.setWrapMode(QOpenGLTexture::ClampToBorder);
            t.setFormat(QOpenGLTexture::R16F);
            t.setMinificationFilter(QOpenGLTexture::Linear);
            t.setMagnificationFilter(QOpenGLTexture::Linear);
            t.setAutoMipMapGenerationEnabled(false);
            t.setSize(volume->width, volume->height, volume->depth);
            t.allocateStorage();

            let data{ reinterpret_cast<const void*>(volume->data.data()) };
            t.setData(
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
            flags &= ~Flags::Dirty;
        }
    }
    if (tex.isCreated()) {
        tex.bind();
    }
}

fn VolumeTexture::unbind() -> void {
    if (tex.isCreated()){
        tex.release();
    }
}

fn VolumeTexture::overrideVolume(MoveCell<Volume> pVol) -> void {
    if (auto vol{ pVol.take() }; vol) {
        volume = std::move(*vol);
        flags |= VolumeTexture::Flags::Dirty;
        emit requestUpdate();
    } else {
        qCritical() << "Volume was empty";
    }
}

fn VolumeTexture::hasTexture() const -> bool {
    return volume.has_value();
}

fn VolumeTexture::deleteTexture() -> void {
    if (tex.isCreated()) {
        tex.destroy();
    }
}

fn VolumeTexture::getVolume() -> Option<Volume>& {
    return volume;
}

