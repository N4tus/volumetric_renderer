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
#include "../volume/geometry.h"

class VolumeWidget : public QOpenGLWidget, protected  QOpenGLExtraFunctions {
    Q_OBJECT
public:
    VolumeWidget(GeometryBuffer&& cube_buffer, std::shared_ptr<VolumeTexture> volTex, QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags{});
    ~VolumeWidget() override = default;

    inline fn volumeTexture() -> std::shared_ptr<VolumeTexture> {
        return this->vol_tex;
    }

public slots:
    fn update2() -> void;

protected:
    fn initializeGL() -> void override;
    fn resizeGL(int w, int h) -> void override;
    fn paintGL() -> void override;
    fn mousePressEvent(QMouseEvent* event) -> void override;
    fn mouseMoveEvent(QMouseEvent* event) -> void override;

private:
    [[nodiscard]] fn arcballVector(f32 x, f32 y) const -> QVector3D;

    GeometryBuffer cube_buffer;
    std::shared_ptr<VolumeTexture> vol_tex;
    QOpenGLShaderProgram cube_program;
    QMatrix4x4 projection_matrix;
    QMatrix4x4 model_view_matrix;
    f32 current_x, current_y;
    f32 previous_x, previous_y;
};


#endif //VIS_PROJECT_VOLUMEWIDGET_H
