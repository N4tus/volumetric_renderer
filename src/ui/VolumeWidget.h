//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_VOLUMEWIDGET_H
#define VIS_PROJECT_VOLUMEWIDGET_H


#include <QOpenGLWidget>
#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>

#include "../oxidize.h"
#include "../volume/VolumeTexture.h"
#include "../volume/DataRenderer.h"

class VolumeWidget : public QOpenGLWidget, protected QOpenGLExtraFunctions {
    Q_OBJECT
public:
    VolumeWidget(GeometryBuffer&& cube_buffer, std::shared_ptr<VolumeTexture> volTex, QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags{});
    ~VolumeWidget() override = default;

public slots:
    fn reloadShader() -> void;

protected:
    fn initializeGL() -> void override;
    fn resizeGL(int w, int h) -> void override;
    fn paintGL() -> void override;
    fn mousePressEvent(QMouseEvent* event) -> void override;
    fn mouseReleaseEvent(QMouseEvent* event) -> void override;
    fn mouseMoveEvent(QMouseEvent* event) -> void override;

private slots:
    fn update2() -> void;

private:

    DataRenderer data_renderer;
    std::shared_ptr<VolumeTexture> vol_tex;
};


#endif //VIS_PROJECT_VOLUMEWIDGET_H
