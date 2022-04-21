//
// Created by janek on 15.02.22.
//

#include <iostream>

#include <QtImGui.h>
#include <imgui.h>
#include <ImGuizmo.h>
#include "DataRenderer.h"
#include "../ui/VolumeWidget.h"

fn DataRenderer::renderVolume(const VolumeRenderer& vr) -> void {
    glClearColor(0.0f,0.0f,0.0f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (let& volume{ vol_tex->getVolume() }; volume) {

        renderWhiteSpaceSkippingMaps();

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        let modelViewProjectionMatrix{ projection_matrix * camera_position->data };
        let invertedViewProjection{ modelViewProjectionMatrix.inverted() };

        auto& s = x_ray_variant ? shader->xray_average : shader->xray_maximum;

        s.bind();
        s.setUniformValue("viewProjection", modelViewProjectionMatrix);
        s.setUniformValue("inversViewProjection", invertedViewProjection);


        let volDimLoc{ s.uniformLocation("volumeDimensions") };
        let volSpacingLoc{ s.uniformLocation("volumeSpacing") };
        glUniform3f(
                volDimLoc,
                static_cast<f32>(volume->width),
                static_cast<f32>(volume->height),
                static_cast<f32>(volume->depth)
        );
        glUniform3f(volSpacingLoc, volume->spacing_x, volume->spacing_y, volume->spacing_z);

        glActiveTexture(GL_TEXTURE0);
        vol_tex->bind();
        s.setUniformValue("volumeTexture", 0);

        glActiveTexture(GL_TEXTURE1);
        white_space_skip_start.bindDepth();
        s.setUniformValue("skipWhitespaceStart", 1);

        glActiveTexture(GL_TEXTURE2);
        white_space_skip_end.bindDepth();
        s.setUniformValue("skipWhitespaceEnd", 2);

        glActiveTexture(GL_TEXTURE3);
        vol_wid->transferFunctionByIdx(trans_fn->transfer_fn_idx)->bind();
        s.setUniformValue("transferFunction", 3);

        geo_env->quad.bind();

        let location{ s.attributeLocation("vertexPosition") };
        s.enableAttributeArray(location);
        s.setAttributeBuffer(location, GL_FLOAT, 0, 3, sizeof(QVector3D));

        geo_env->quad.draw();

        s.release();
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

    if (x_ray_variant) {
        if (ImGui::Button("maximum")) {
            x_ray_variant = false;
            markForRedraw();
        }
    } else {
        if (ImGui::Button("average")) {
            x_ray_variant = true;
            markForRedraw();
        }
    }

    static QMatrix4x4 matrix{};
    static bool init = true;
    if (init) {
        matrix.setToIdentity();
        init = false;
    }
//    ImGuizmo::SetRect(0, 0, width, height);
//    ImGuizmo::DrawCubes(camera_position.data->data(), projection_matrix.data(), matrix.data(), 1);
//    ImGuizmo::Manipulate(camera_position.data->data(), projection_matrix.data(), ImGuizmo::ROTATE, ImGuizmo::WORLD, matrix.data(),
//                         nullptr, nullptr);
    if (ImGuizmo::ViewManipulate(camera_position->data.data(), 2.0f*std::sqrt(3.0f), ImVec2(0, 0), ImVec2(128, 128), 0x10101010, view_manipulate_data)) {
        if (!animating) {
            vol_wid->startAnimation(PropertyLinkType::CAMERA_POS);
            animating = true;
        }
    } else {
        if (animating) {
            vol_wid->stopAnimation(PropertyLinkType::CAMERA_POS);
            animating = false;
        }
    }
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

                let inverseModelViewMatrix{ camera_position->data.inverted() };
                let transformedAxis{ inverseModelViewMatrix * QVector4D{axis, 0.0f} };

                camera_position->data.rotate(qRadiansToDegrees(angle), transformedAxis.toVector3D());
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



fn DataRenderer::renderWhiteSpaceSkippingMaps() -> void {
    let volW{static_cast<f32>(vol_tex->getVolume()->width)};
    let volH{static_cast<f32>(vol_tex->getVolume()->height)};
    let volD{static_cast<f32>(vol_tex->getVolume()->depth)};
    let spacingW{static_cast<f32>(vol_tex->getVolume()->spacing_x)};
    let spacingH{static_cast<f32>(vol_tex->getVolume()->spacing_y)};
    let spacingD{static_cast<f32>(vol_tex->getVolume()->spacing_z)};
    let sizeW{ volW * spacingW };
    let sizeH{ volH * spacingH };
    let sizeD{ volD * spacingD };

    QMatrix4x4 volumeToUnitCoordinates{};
    let maxScale{ std::max({sizeW, sizeH, sizeD}) };
    volumeToUnitCoordinates.translate(-sizeW / maxScale, -sizeH / maxScale, -sizeD / maxScale);
    volumeToUnitCoordinates.scale(2.0);
    volumeToUnitCoordinates.scale(1.0f / maxScale, 1.0f / maxScale, 1.0f / maxScale);

    let modelViewProjectionMatrix{projection_matrix * camera_position->data * volumeToUnitCoordinates};
    QVector3D blockSize{BLOCK_DIM_F * spacingW, BLOCK_DIM_F * spacingH, BLOCK_DIM_F * spacingD};

    shader->block.bind();
    shader->block.setUniformValue("modelViewProjectionMatrix", modelViewProjectionMatrix);
    shader->block.setUniformValue("blockSize", blockSize);
    shader->block.setUniformValue("volumeSpacing", QVector3D{ spacingW, spacingH, spacingD });

    geo_env->cube.bind();

    let tFnPtr{ vol_wid->transferFunctionByIdx(trans_fn->transfer_fn_idx) };
    assert(tFnPtr);
    auto& tFn{ *tFnPtr };

    tFn.bindVBPT(0);
    let &countVisibleBlocks{tFn.visibleBlockPositions().size()};

    let location{shader->block.attributeLocation("vertexPosition")};
    shader->block.enableAttributeArray(location);
    shader->block.setAttributeBuffer(location, GL_FLOAT, 0, 3, sizeof(QVector3D));

    glEnable(GL_DEPTH_TEST);

    white_space_skip_start.bind();
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glClearDepthf(1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDepthFunc(GL_LESS);

    geo_env->cube.draw(countVisibleBlocks);

    white_space_skip_end.bind();
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glClearDepthf(0.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDepthFunc(GL_GREATER);

    geo_env->cube.draw(countVisibleBlocks);

    tFn.unbindVBPT(0);

    renderer_fbo.bind();
    glDepthFunc(GL_LESS);
    glClearDepthf(1.0);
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

