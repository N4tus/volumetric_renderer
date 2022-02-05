//
// Created by janek on 04.02.22.
//
#include <QMouseEvent>

#include "VolumeWidget.h"

fn gen_model_view_mat() -> QMatrix4x4 {
    QMatrix4x4 mat{};
    mat.setToIdentity();
    mat.translate(0.0, 0.0, -2.0f*std::sqrt(3.0f));
    return mat;
}

VolumeWidget::VolumeWidget(GeometryBuffer&& cube_buffer, QWidget *parent, Qt::WindowFlags f) :
    QOpenGLWidget{parent, f},
    cube_buffer{std::move(cube_buffer)},
    vol_tex{std::nullopt},
    cube_program{},
    projection_matrix{},
    model_view_matrix{gen_model_view_mat()},
    current_x{0},
    current_y{0},
    previous_x{0},
    previous_y{0}
{
}

fn VolumeWidget::initializeGL() -> void {
    initializeOpenGLFunctions();

    this->cube_buffer.create();

    if (!cube_program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/cube-vs.glsl")) {
        qDebug() << "Could not load vertex shader!";
    }

    if (!cube_program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/cube-fs.glsl")) {
        qDebug() << "Could not load fragment shader!";
    }

    if (!cube_program.link()) {
        qDebug() << "Could not link shader program!";
    }
}

fn VolumeWidget::resizeGL(i32 w, i32 h) -> void {
    let aspectRatio{ static_cast<f32>(w) / static_cast<f32>(h) };

    let nearPlane{ 0.5f };
    let farPlane{ 32.0f };
    let fov{ 60.0f };

    projection_matrix.setToIdentity();
    projection_matrix.perspective(fov, aspectRatio, nearPlane, farPlane);
}

fn VolumeWidget::paintGL() -> void {
    glClearColor(1.0f,1.0f,1.0f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (this->vol_tex.has_value()) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        let modelViewProjectionMatrix{ projection_matrix * model_view_matrix };


        cube_program.bind();
        cube_program.setUniformValue("modelViewProjectionMatrix", modelViewProjectionMatrix);

        glActiveTexture(GL_TEXTURE0);
        cube_program.setUniformValue("volumeTexture", 0);
        this->vol_tex.value().bind();

        this->cube_buffer.bind();

        let location{ cube_program.attributeLocation("vertexPosition") };
        cube_program.enableAttributeArray(location);
        cube_program.setAttributeBuffer(location,GL_FLOAT,0,3,sizeof(QVector3D));

        this->cube_buffer.draw();

        glActiveTexture(GL_TEXTURE0);
        this->vol_tex.value().unbind();

        cube_program.release();
    }
}

fn VolumeWidget::mousePressEvent(QMouseEvent* event) -> void {
    let pos{ event->position() };
    current_x = static_cast<f32>(pos.x());
    current_y = static_cast<f32>(pos.y());

    previous_x = current_x;
    previous_y = current_y;
}

fn VolumeWidget::mouseMoveEvent(QMouseEvent* event) -> void {
    let pos{ event->position() };
    current_x = static_cast<f32>(pos.x());
    current_y = static_cast<f32>(pos.y());

    if (event->buttons() & Qt::LeftButton) {

        if (current_x != previous_x || current_y != previous_y) {

            let va{ arcballVector(previous_x, previous_y) };
            let vb{ arcballVector(current_x, current_y) };

            if (va != vb) {

                let angle{ std::acos(std::max(-1.0f, std::min(1.0f, QVector3D::dotProduct(va, vb)))) };
                let axis{ QVector3D::crossProduct(va,vb) };

                let inverseModelViewMatrix{ model_view_matrix.inverted() };
                let transformedAxis{ inverseModelViewMatrix * QVector4D{axis, 0.0f} };

                model_view_matrix.rotate(qRadiansToDegrees(angle), transformedAxis.toVector3D());
            }
        }
    }

    previous_x = current_x;
    previous_y = current_y;

    update();
}


fn VolumeWidget::arcballVector(f32 x, f32 y) -> QVector3D {
    auto p{ QVector3D(2.0f*x / static_cast<f32>(width())-1.0f, -2.0f*y / static_cast<f32>(height())+1.0f, 0.0) };

    let length2{ p.x()*p.x() + p.y()*p.y() };

    if (length2 < 1.0f) {
        p.setZ(std::sqrt(1.0f - length2));
    } else {
        p.normalize();
    }

    return p;
}

fn VolumeWidget::setVolume(Volume &&volume) -> void {
    qDebug() << "width:" << volume.width << "height:" << volume.height << "depth:" << volume.depth;
    if (this->vol_tex.has_value()) {
        this->vol_tex.value().override_volume(std::move(volume));
    } else {
        this->vol_tex.emplace(std::move(volume));
    }
    update();
}
