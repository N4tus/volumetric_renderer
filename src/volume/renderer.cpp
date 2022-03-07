//
// Created by janek on 15.02.22.
//

#include <QtImGui.h>
#include <imgui.h>
#include <ImGuizmo.h>
#include "DataRenderer.h"
#include "../ui/VolumeWidget.h"

fn DataRenderer::renderVolume(const VolumeRenderer& vr) -> void {
    glClearColor(1.0f,1.0f,1.0f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (vol_tex->hasTexture()) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        let modelViewProjectionMatrix{ projection_matrix * *camera_position.data };


        cube_program.bind();
        cube_program.setUniformValue("modelViewProjectionMatrix", modelViewProjectionMatrix);

        glActiveTexture(GL_TEXTURE0);
        cube_program.setUniformValue("volumeTexture", 0);
        vol_tex->bind();

        geo_env->cube.bind();

        let location{ cube_program.attributeLocation("vertexPosition") };
        cube_program.enableAttributeArray(location);
        cube_program.setAttributeBuffer(location,GL_FLOAT,0,3,sizeof(QVector3D));

        geo_env->cube.draw();

        glActiveTexture(GL_TEXTURE0);
        vol_tex->unbind();

        cube_program.release();
    }
}

fn DataRenderer::renderXRay(const XRayRenderer& xr) -> void {

}

fn DataRenderer::renderSlice(const SliceRenderer& sr) -> void {

}

fn DataRenderer::renderContour(const ContourRenderer& cr) -> void {

}


fn DataRenderer::renderImGuiVolume(const VolumeRenderer &r) -> void {
    let ref{ vol_wid->getImGuiRef() };
    QtImGui::newFrame(ref);
    ImGuizmo::BeginFrame();
    ImGuizmo::Enable(true);

    ImGui::Text("Hello");
    ImGui::Button("Test");

    static QMatrix4x4 matrix{};
    static bool init = true;
    if (init) {
        matrix.setToIdentity();
        init = false;
    }
    ImGuizmo::SetRect(0, 0, width, height);
    ImGuizmo::Manipulate(camera_position.data->data(), projection_matrix.data(), ImGuizmo::ROTATE, ImGuizmo::WORLD, matrix.data(),
                         nullptr, nullptr);
    // more widgets...
    ImGui::Render();
    QtImGui::render(ref);
}

fn DataRenderer::renderImGuiXRay(const XRayRenderer &r) -> void {

}

fn DataRenderer::renderImGuiSlice(const SliceRenderer &r) -> void {

}

fn DataRenderer::renderImGuiContour(const ContourRenderer &r) -> void {

}


fn DataRenderer::initVolume(const VolumeRenderer& vr) -> void {

}

fn DataRenderer::initXRay(const XRayRenderer& xr) -> void {

}

fn DataRenderer::initSlice(const SliceRenderer& sr) -> void {

}

fn DataRenderer::initContour(const ContourRenderer& cr) -> void {

}






fn DataRenderer::reinitVolume(const VolumeRenderer& vr) -> void {

}

fn DataRenderer::reinitXRay(const XRayRenderer& xr) -> void {

}

fn DataRenderer::reinitSlice(const SliceRenderer& sr) -> void {

}

fn DataRenderer::reinitContour(const ContourRenderer& cr) -> void {

}

fn DataRenderer::arcballVector(f32 x, f32 y) const -> QVector3D {
    auto p{ QVector3D(2.0f*x / static_cast<f32>(width)-1.0f, -2.0f*y / static_cast<f32>(height)+1.0f, 0.0) };

    let length2{ p.x()*p.x() + p.y()*p.y() };

    if (length2 < 1.0f) {
        p.setZ(std::sqrt(1.0f - length2));
    } else {
        p.normalize();
    }

    return p;
}

fn DataRenderer::mouseVolume(QMouseEvent* event, const VolumeRenderer& vr) -> bool {
    if (event->buttons() & Qt::LeftButton) {

        if (current_x != previous_x || current_y != previous_y) {

            let va{ arcballVector(previous_x, previous_y) };
            let vb{ arcballVector(current_x, current_y) };

            if (va != vb) {

                let angle{ std::acos(std::max(-1.0f, std::min(1.0f, QVector3D::dotProduct(va, vb)))) };
                let axis{ QVector3D::crossProduct(va,vb) };

                let inverseModelViewMatrix{ camera_position.data->inverted() };
                let transformedAxis{ inverseModelViewMatrix * QVector4D{axis, 0.0f} };

                camera_position.data->rotate(qRadiansToDegrees(angle), transformedAxis.toVector3D());
                return true;
            }
        }
    }
    return false;
}

fn DataRenderer::mouseXRay(QMouseEvent* event, const XRayRenderer& xr) -> bool {
    return false;
}

fn DataRenderer::mouseSlice(QMouseEvent* event, const SliceRenderer& sr) -> bool {
    return false;
}

fn DataRenderer::mouseContour(QMouseEvent* event, const ContourRenderer& cr) -> bool {
    return false;
}


#ifdef Q_TEST
fn DataRenderer::initEmpty(const EmptyRenderer &r) -> void {

}

fn DataRenderer::renderEmpty(const EmptyRenderer &r) -> void {
    render_update_count++;
}

fn DataRenderer::renderImGuiEmpty(const EmptyRenderer &r) -> void {

}

fn DataRenderer::reinitEmpty(const EmptyRenderer &r) -> void {

}

fn DataRenderer::mouseEmpty(QMouseEvent* event, const EmptyRenderer& cr) -> bool {
    return false;
}
#endif

