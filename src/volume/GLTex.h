//
// Created by janek on 19.03.22.
//

#ifndef VIS_PROJECT_GLTEX_H
#define VIS_PROJECT_GLTEX_H


#include <QOpenGLTexture>

#include "../oxidize.h"

class GLTex : public QOpenGLTexture{
public:
    inline GLTex(QOpenGLTexture::Target target) : QOpenGLTexture{target} {}
    inline GLTex(const QImage& image, QOpenGLTexture::MipMapGeneration genMipMaps) : QOpenGLTexture{image, genMipMaps} {}

    inline explicit operator bool() noexcept {
        return isCreated();
    }
};


#endif //VIS_PROJECT_GLTEX_H
