//
// Created by janek on 04.02.22.
//

#include "VolumeTexture.h"

VolumeTexture::VolumeTexture(QObject* parent, Volume&& volume) :
        QObject{parent},
        volume{std::move(volume)},
        tex{QOpenGLTexture::Target3D},
        flags{Flags::Dirty}
{
}

VolumeTexture::VolumeTexture(Volume&& volume) :
        QObject{nullptr},
        volume{std::move(volume)},
        tex{QOpenGLTexture::Target3D},
        flags{Flags::Dirty}
{
}

VolumeTexture::VolumeTexture(QObject* parent) :
        QObject{parent},
        volume{std::nullopt},
        tex{QOpenGLTexture::Target3D},
        flags{Flags::Dirty}
{
}

fn VolumeTexture::bind() -> void {
    if (flags & Flags::Initialized) {
        initializeOpenGLFunctions();
        flags &= ~Flags::Initialized;
    }
    if (flags & Flags::Dirty) {
        if (tex.isCreated()) {
            tex.destroy();
        }
        if (volume.has_value()) {
            auto& vol{ volume.value() };
            auto& t{ tex };
            t.setBorderColor(1.0f, 1.0f, 1.0f, 1.0f);
            t.setWrapMode(QOpenGLTexture::ClampToBorder);
            t.setFormat(QOpenGLTexture::R16F);
            t.setMinificationFilter(QOpenGLTexture::Linear);
            t.setMagnificationFilter(QOpenGLTexture::Linear);
            t.setAutoMipMapGenerationEnabled(false);
            t.setSize(volume->width, volume->height, volume->depth);
            t.allocateStorage();

            let data{ reinterpret_cast<const void*>(vol.data.data()) };
            t.setData(0, 0, 0, vol.width, vol.height, vol.depth, QOpenGLTexture::Red, QOpenGLTexture::UInt16, data);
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

fn VolumeTexture::override_volume(Volume&& vol) -> void {
    volume = std::move(vol);
    flags |= Flags::Dirty;
}
