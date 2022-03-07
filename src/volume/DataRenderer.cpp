//
// Created by janek on 15.02.22.
//
#include <imgui.h>
#include <ImGuizmo.h>

#include "DataRenderer.h"
#include "../ui/VolumeWidget.h"

DataRenderer::DataRenderer(std::shared_ptr<VolumeTexture> volTex, std::shared_ptr<GeometryEnvironment> geoEnv):
        vol_tex{std::move(volTex)},
        vol_wid{nullptr},
        geo_env{std::move(geoEnv)},
        cube_program{},
        texture_quad_program{},
        projection_matrix{},
        current_x{0},
        current_y{0},
        previous_x{0},
        previous_y{0},
        mouse_pressed{false},
        initialized{ false },
        needs_redraw{ false },
        camera_position{},
        renderer_fbo{},
#ifdef Q_TEST
        renderer{ EmptyRenderer{} }
#else
        renderer{ VolumeRenderer{} }
#endif
{
    QObject::connect(&*vol_tex, &VolumeTexture::requestUpdate, [this](){
        if (initialized) {
            qDebug() << "update cause texture requested an update";
            markForRedraw();
            update();
        }
    });
}

#ifdef QT_DEBUG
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
        qDebug() << "update cause shader reload";
        markForRedraw();
        update();
    }
#endif


fn DataRenderer::init(VolumeWidget* volWid) -> void {
    if (!initialized && volWid != nullptr) {
        // don't initialize, if there is no VolumeWidget given
        initializeOpenGLFunctions();

        geo_env->create();

        if (!cube_program.addShaderFromSourceFile(QOpenGLShader::Vertex, "shader:cube-vs.glsl")) {
            qDebug() << "Could not load vertex shader!";
        }

        if (!cube_program.addShaderFromSourceFile(QOpenGLShader::Fragment, "shader:cube-fs.glsl")) {
            qDebug() << "Could not load fragment shader!";
        }

        if (!cube_program.link()) {
            qDebug() << "Could not link shader program!";
        }

        if (!texture_quad_program.addShaderFromSourceFile(QOpenGLShader::Vertex, "shader:depth_texture_quad-vs.glsl")) {
            qDebug() << "Could not load texture quad vertex shader!";
        }

        if (!texture_quad_program.addShaderFromSourceFile(QOpenGLShader::Fragment, "shader:depth_texture_quad-fs.glsl")) {
            qDebug() << "Could not load texture quad fragment shader!";
        }

        if (!texture_quad_program.link()) {
            qDebug() << "Could not link texture quad shader program!";
        }

        initialized = true;
    }

    vol_wid = volWid;
    initRenderer();
}

fn DataRenderer::detachFromRenderer() -> void {
//    vol_wid = nullptr;
}

fn DataRenderer::update(u32 count) -> void {
    update_count = count;
#ifdef Q_TEST
    render();
#else
    if (vol_wid) {
        vol_wid->update();
    }
#endif
}

fn DataRenderer::mouseMove(QMouseEvent* event) -> void {
    if (!ImGuizmo::IsOver() && !ImGuizmo::IsUsing() && mouse_pressed) {
        let pos{ event->position() };
        current_x = static_cast<f32>(pos.x());
        current_y = static_cast<f32>(pos.y());

        let update{
            std::visit(overloaded{
                [this, event](const VolumeRenderer& r){return mouseVolume(event, r);},
                [this, event](const XRayRenderer& r){return mouseXRay(event, r);},
                [this, event](const SliceRenderer& r){return mouseSlice(event, r);},
                [this, event](const ContourRenderer& r){return mouseContour(event, r);},
#ifdef Q_TEST
                [this, event](const EmptyRenderer& r){return mouseEmpty(event, r);},
#endif
            }, renderer)
        };

        previous_x = current_x;
        previous_y = current_y;

        if (update){
            vol_wid->update2(PropertyLinkType::CAMERA_POS);
        }
    } else {
        this->update();
    }
}

fn DataRenderer::mousePress(QMouseEvent* event) -> void {
    mouse_pressed = true;
    let pos{ event->position() };
    current_x = static_cast<f32>(pos.x());
    current_y = static_cast<f32>(pos.y());

    previous_x = current_x;
    previous_y = current_y;

    update(2);
}

fn DataRenderer::mouseRelease(QMouseEvent* event) -> void {
    mouse_pressed = false;
    update(2);
}

fn DataRenderer::render() -> void {
    if (width != vol_wid->width() || height != vol_wid->height()) {
//        resize(vol_wid->width(), vol_wid->height());
    }
    if (renderer_fbo && needs_redraw) {
        renderer_fbo.bind();

        std::visit(overloaded{
                [this](const VolumeRenderer &r) { renderVolume(r); },
                [this](const XRayRenderer &r) { renderXRay(r); },
                [this](const SliceRenderer &r) { renderSlice(r); },
                [this](const ContourRenderer &r) { renderContour(r); },
#ifdef Q_TEST
                [this](const EmptyRenderer& r){return renderEmpty(r);},
#endif
        }, renderer);

        renderer_fbo.unbind();

        needs_redraw = false;
    }

    glClearColor(1.0f,1.0f,1.0f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (renderer_fbo) {
        texture_quad_program.bind();

        glActiveTexture(GL_TEXTURE1);
        renderer_fbo.bindTex();
        texture_quad_program.setUniformValue("screenTexture", 1);

        glActiveTexture(GL_TEXTURE2);
        renderer_fbo.bindDepth();
        texture_quad_program.setUniformValue("depthTexture", 2);

        geo_env->quad.bind();

        let location{ texture_quad_program.attributeLocation("vertexPosition") };
        texture_quad_program.enableAttributeArray(location);
        texture_quad_program.setAttributeBuffer(location,GL_FLOAT,0,3,sizeof(QVector3D));

        geo_env->quad.draw();
    }

    std::visit(overloaded{
            [this](const VolumeRenderer& r){return renderImGuiVolume(r);},
            [this](const XRayRenderer& r){return renderImGuiXRay(r);},
            [this](const SliceRenderer& r){return renderImGuiSlice(r);},
            [this](const ContourRenderer& r){return renderImGuiContour(r);},
#ifdef Q_TEST
            [this](const EmptyRenderer& r){return renderImGuiEmpty(r);},
#endif
    }, renderer);
    if (update_count > 1) {
        update_count--;
        update(update_count);
    }
}

fn DataRenderer::reinit(const Renderer& rend) -> void {
    std::visit(overloaded{
        [this](const VolumeRenderer& r){reinitVolume(r);},
        [this](const XRayRenderer& r){reinitXRay(r);},
        [this](const SliceRenderer& r){reinitSlice(r);},
        [this](const ContourRenderer& r){reinitContour(r);},
#ifdef Q_TEST
        [this](const EmptyRenderer& r){return reinitEmpty(r);},
#endif
    }, rend);
}

fn DataRenderer::initRenderer() -> void {
    std::visit(overloaded{
        [this](const VolumeRenderer& r){initVolume(r);},
        [this](const XRayRenderer& r){initXRay(r);},
        [this](const SliceRenderer& r){initSlice(r);},
        [this](const ContourRenderer& r){initContour(r);},
#ifdef Q_TEST
        [this](const EmptyRenderer& r){return initEmpty(r);},
#endif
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

    markForRedraw();
    renderer_fbo = Fbo{width, height};
}

fn DataRenderer::markForRedraw() -> void {
    needs_redraw = true;
}

fn DataRenderer::needsRedraw() -> bool {
    return needs_redraw;
}

fn DataRenderer::link(LinkProperty property, bool firstLink) -> void {
    std::visit(overloaded{
        [this, firstLink](CameraPosition& cameraPosition) {
            if (firstLink) {
                *cameraPosition.data = *camera_position.data;
                camera_position.data = cameraPosition.data;
            } else {
                camera_position.data = cameraPosition.data;
                markForRedraw();
                update();
            }
        }
    }, property);
}

fn DataRenderer::unlink(PropertyLinkType linkType) -> void {
    static_assert(PROPERTY_LINK_COUNT == 1, "switch-case is missing other cases");
    switch(linkType) {
        case PropertyLinkType::CAMERA_POS: {
            let cameraMatrix{ *camera_position.data };
            camera_position = CameraPosition{cameraMatrix};
            break;
        }
    }
}
