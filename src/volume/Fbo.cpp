//
// Created by janek on 07.03.22.
//

#include "Fbo.h"

Fbo::Fbo() : fbo{0}, tex{0}, depth{0}, initialized{false} { }

Fbo::Fbo(i32 width, i32 height) : Fbo() {
    initializeOpenGLFunctions();
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);

    glGenTextures(1, &depth);
    glBindTexture(GL_TEXTURE_2D, depth);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth, 0);

    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    initialized = true;
}

Fbo::Fbo(Fbo&& other) {
    if (!initialized && other.fbo != 0) {
        initializeOpenGLFunctions();
        initialized = true;
    }
    fbo = other.fbo;
    tex = other.tex;
    depth = other.depth;

    other.fbo = 0;
    other.tex = 0;
    other.depth = 0;
}

Fbo &Fbo::operator=(Fbo &&other) {
    if (!initialized && other.fbo != 0) {
        initializeOpenGLFunctions();
    }
    destroy();

    fbo = other.fbo;
    tex = other.tex;
    depth = other.depth;

    other.fbo = 0;
    other.tex = 0;
    other.depth = 0;
    return *this;
}

Fbo::~Fbo() {
    destroy();
}

fn Fbo::destroy() -> void {
    if (fbo != 0) {
        glDeleteTextures(1, &tex);
        glDeleteTextures(1, &depth);
        glDeleteFramebuffers(1, &fbo);
    }
}

fn Fbo::bind() -> void {
    if(fbo != 0) {
        glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    } else {
        qDebug() << "bind uninitialized fbo";
    }
}

fn Fbo::unbind() -> void {
    if(fbo != 0) {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    } else {
        qDebug() << "unbind uninitialized fbo";
    }
}

fn Fbo::bindTex() -> void {
    if(fbo != 0) {
        glBindTexture(GL_TEXTURE_2D, tex);
    } else {
        qDebug() << "bind uninitialized fbo-texture";
    }
}

fn Fbo::unbindTex() -> void {
    if(fbo != 0) {
        glBindTexture(GL_TEXTURE_2D, 0);
    } else {
        qDebug() << "unbind uninitialized fbo-texture";
    }
}

fn Fbo::bindDepth() -> void {

}

fn Fbo::unbindDepth() -> void {

}