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
    if (this->flags & Flags::Initialized) {
        initializeOpenGLFunctions();
        this->flags &= ~Flags::Initialized;
    }
    if (this->flags & Flags::Dirty) {
        if (tex.isCreated()) {
            tex.destroy();
        }
        if (this->volume.has_value()) {
            auto& vol{ this->volume.value() };
            auto& t{ this->tex };
            t.setBorderColor(1.0f, 1.0f, 1.0f, 1.0f);
            t.setWrapMode(QOpenGLTexture::ClampToBorder);
            t.setFormat(QOpenGLTexture::R16F);
            t.setMinificationFilter(QOpenGLTexture::Linear);
            t.setMagnificationFilter(QOpenGLTexture::Linear);
            t.setAutoMipMapGenerationEnabled(false);
            t.setSize(this->volume->width, this->volume->height, this->volume->depth);
            t.allocateStorage();

            let data{ reinterpret_cast<const void*>(vol.data.data()) };
            t.setData(0, 0, 0, vol.width, vol.height, vol.depth, QOpenGLTexture::Red, QOpenGLTexture::UInt16, data);
            this->flags &= ~Flags::Dirty;
        }
    }
    if (this->tex.isCreated()) {
        this->tex.bind();
    }
}

fn VolumeTexture::unbind() -> void {
    if (this->tex.isCreated()){
        this->tex.release();
    }
}

fn VolumeTexture::override_volume(Volume&& vol) -> void {
    this->volume = std::move(vol);
    this->flags |= Flags::Dirty;
}
