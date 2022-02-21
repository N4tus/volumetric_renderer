//
// Created by janek on 15.02.22.
//

#include "DataRenderer.h"
#include "../ui/VolumeWidget.h"

fn gen_model_view_mat() -> QMatrix4x4 {
    QMatrix4x4 mat{};
    mat.setToIdentity();
    mat.translate(0.0, 0.0, -2.0f*std::sqrt(3.0f));
    return mat;
}

DataRenderer::DataRenderer(std::shared_ptr<VolumeTexture> volTex, GeometryBuffer&& cubeBuffer):
        vol_tex{std::move(volTex)},
        vol_wid{nullptr},
        cube_buffer{std::move(cubeBuffer)},
        cube_program{},
        projection_matrix{},
        model_view_matrix{gen_model_view_mat()},
        current_x{0},
        current_y{0},
        previous_x{0},
        previous_y{0},
        renderer{ VolumeRenderer{} }
{
}

fn DataRenderer::reloadShader() -> void {
    cube_program.removeAllShaders();
    cube_program.release();
    if (!cube_program.addShaderFromSourceFile(QOpenGLShader::Vertex, "shader:cube-vs.glsl")) {
        qDebug() << "Could not load vertex shader!";
    }

    if (!cube_program.addShaderFromSourceFile(QOpenGLShader::Fragment, "shader:cube-fs.glsl")) {
        qDebug() << "Could not load fragment shader!";
    }

    if (!cube_program.link()) {
        qDebug() << "Could not link shader program!";
    }
    vol_wid->update();
}


fn DataRenderer::init(VolumeWidget* volWid) -> void {
    vol_wid = volWid;
    initializeOpenGLFunctions();

    cube_buffer.create();

    if (!cube_program.addShaderFromSourceFile(QOpenGLShader::Vertex, "shader:cube-vs.glsl")) {
        qDebug() << "Could not load vertex shader!";
    }

    if (!cube_program.addShaderFromSourceFile(QOpenGLShader::Fragment, "shader:cube-fs.glsl")) {
        qDebug() << "Could not load fragment shader!";
    }

    if (!cube_program.link()) {
        qDebug() << "Could not link shader program!";
    }

    initRenderer();
}

fn DataRenderer::mouseMove(QMouseEvent* event) -> void {
    let pos{ event->position() };
    current_x = static_cast<f32>(pos.x());
    current_y = static_cast<f32>(pos.y());


    let update{
        std::visit(overloaded{
            [this, event](const VolumeRenderer& r){return mouseVolume(event, r);},
            [this, event](const XRayRenderer& r){return mouseXRay(event, r);},
            [this, event](const SliceRenderer& r){return mouseSlice(event, r);},
            [this, event](const ContourRenderer& r){return mouseContour(event, r);},
        }, renderer)
    };

    previous_x = current_x;
    previous_y = current_y;

    if (update){
        vol_wid->update();
    }
}

fn DataRenderer::mousePress(QMouseEvent* event) -> void {
    let pos{ event->position() };
    current_x = static_cast<f32>(pos.x());
    current_y = static_cast<f32>(pos.y());

    previous_x = current_x;
    previous_y = current_y;
}

fn DataRenderer::mouseRelease(QMouseEvent* event) -> void {

}

fn DataRenderer::render() -> void {
    std::visit(overloaded{
        [this](const VolumeRenderer& r){renderVolume(r);},
        [this](const XRayRenderer& r){renderXRay(r);},
        [this](const SliceRenderer& r){renderSlice(r);},
        [this](const ContourRenderer& r){renderContour(r);},
    }, renderer);
}

fn DataRenderer::reinit(const Renderer& rend) -> void {
    std::visit(overloaded{
        [this](const VolumeRenderer& r){reinitVolume(r);},
        [this](const XRayRenderer& r){reinitXRay(r);},
        [this](const SliceRenderer& r){reinitSlice(r);},
        [this](const ContourRenderer& r){reinitContour(r);},
    }, rend);
}

fn DataRenderer::initRenderer() -> void {
    std::visit(overloaded{
        [this](const VolumeRenderer& r){initVolume(r);},
        [this](const XRayRenderer& r){initXRay(r);},
        [this](const SliceRenderer& r){initSlice(r);},
        [this](const ContourRenderer& r){initContour(r);},
    }, renderer);
}

fn DataRenderer::renderChange(Renderer r) -> void {
    reinit(r);
    renderer = r;
}

fn DataRenderer::resize(i32 w, i32 h) -> void {
    width = w;
    height = h;
    let aspectRatio{ static_cast<f32>(w) / static_cast<f32>(h) };

    let nearPlane{ 0.5f };
    let farPlane{ 32.0f };
    let fov{ 60.0f };

    projection_matrix.setToIdentity();
    projection_matrix.perspective(fov, aspectRatio, nearPlane, farPlane);
}

