//
// Created by janek on 04.02.22.
//
#include "VolumeWidget.h"


VolumeWidget::VolumeWidget(GeometryBuffer&& cube_buffer, std::shared_ptr<VolumeTexture> volTex, QWidget *parent, Qt::WindowFlags f) :
    QOpenGLWidget{parent, f},
    data_renderer{volTex, std::move(cube_buffer)},
    vol_tex{std::move(volTex)}

{
    //TODO: QOpenGLWidget::update is a slot but I cannot bind it.
    connect(&*vol_tex, &VolumeTexture::requestUpdate, this, &VolumeWidget::update2);
}

fn VolumeWidget::initializeGL() -> void {
    initializeOpenGLFunctions();

    data_renderer.init(this);
}

fn VolumeWidget::resizeGL(i32 w, i32 h) -> void {
    data_renderer.resize(w, h);
}

fn VolumeWidget::paintGL() -> void {
    data_renderer.render();
}

fn VolumeWidget::mouseReleaseEvent(QMouseEvent* event) -> void {
    data_renderer.mousePress(event);
}

fn VolumeWidget::mousePressEvent(QMouseEvent* event) -> void {
    data_renderer.mousePress(event);
}

fn VolumeWidget::mouseMoveEvent(QMouseEvent* event) -> void {
    data_renderer.mouseMove(event);
}

fn VolumeWidget::update2() -> void {
    update();
}

fn VolumeWidget::reloadShader() -> void {
    data_renderer.reloadShader();
}
