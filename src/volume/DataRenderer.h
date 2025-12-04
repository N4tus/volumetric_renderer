//
// Created by janek on 15.02.22.
//

#ifndef VIS_PROJECT_DATARENDERER_H
#define VIS_PROJECT_DATARENDERER_H

#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QList>
#include <imgui.h>
#include <ImGuizmo.h>

#include "VolumeTexture.h"
#include "renderer_types.h"
#include "property_link.h"
#include "geometry_environment.h"
#include "Fbo.h"
#include "ShaderEnvironment.h"
#include "../ui/render_settings_event.h"
#include "../util/plane_math.h"
#include "../oxidize.h"

class VolumeWidget;


class DataRenderer : protected QOpenGLExtraFunctions {
public:
    DataRenderer(std::shared_ptr<VolumeTexture> volTex, std::shared_ptr<GeometryEnvironment> genEnv, std::shared_ptr<ShaderEnvironment> shaderEnv);

    auto init(VolumeWidget* volWid, TransFnIndex tIdx) -> void;
    auto detachFromRenderer() -> void;
    auto update(u32 count = 1) -> void;
    auto update2(PropertyLinkType type) -> void;

    auto render() -> void;
    auto reinit(const Renderer& rend) -> void;
    auto initRenderer() -> void;

    auto mouseMove(QMouseEvent* event) -> void;
    auto mouseScroll(QWheelEvent* event) -> void;
    auto mousePress(QMouseEvent* event) -> void;
    auto mouseRelease(QMouseEvent* event) -> void;
    auto keyPress(QKeyEvent* event) -> void;
    auto keyRelease(QKeyEvent* event) -> void;

    auto resize(i32 w, i32 h) -> void;

    auto renderChange(Renderer r) -> void;

    auto markForRedraw() -> void;

    auto needsRedraw() -> bool;
    auto link(LinkProperty property, bool firstLink) -> void;
    auto unlink(PropertyLinkType linkType, bool lastLink) -> void;

    auto getTransferFunctionIndex() -> TransFnIndex;
    auto createSettingsUpdateSignal() -> SettingsUpdateSignal;
    auto qualityUpdate(GeneralData data) -> void;
    auto xRayUpdate(XRayData data) -> void;
    auto volumeUpdate(VolumeData data) -> void;
    auto sliceUpdate(SliceData data) -> void;
    auto lightUpdate(LightData data) -> void;

private: // implemented in renderer.cpp

    [[nodiscard]] auto arcballVector(f32 x, f32 y) const -> QVector3D;

    auto initVolume(const VolumeRenderer& r) -> void;
    auto initXRay(const XRayRenderer& r) -> void;
    auto initSlice(const SliceRenderer& r) -> void;
    auto initContour(const ContourRenderer& r) -> void;

    auto renderVolume(const VolumeRenderer& r) -> void;
    auto renderXRay(const XRayRenderer& r) -> void;
    auto renderSlice(const SliceRenderer& r) -> void;
    auto renderContour(const ContourRenderer& r) -> void;

    auto renderImGuiVolume(const VolumeRenderer& r) -> void;
    auto renderImGuiXRay(const XRayRenderer& r) -> void;
    auto renderImGuiSlice(const SliceRenderer& r) -> void;
    auto renderImGuiContour(const ContourRenderer& r) -> void;

    auto reinitVolume(const VolumeRenderer& r) -> void;
    auto reinitXRay(const XRayRenderer& r) -> void;
    auto reinitSlice(const SliceRenderer& r) -> void;
    auto reinitContour(const ContourRenderer& r) -> void;

    auto mouseVolume(QMouseEvent*, const VolumeRenderer& r) -> Option<PropertyLinkType>;
    auto mouseZoom(QWheelEvent*) -> bool;
    auto mouseXRay(QMouseEvent*, const XRayRenderer& r) -> Option<PropertyLinkType>;
    auto mouseSlice(QMouseEvent*, const SliceRenderer& r) -> Option<PropertyLinkType>;
    auto mouseContour(QMouseEvent*, const ContourRenderer& r) -> Option<PropertyLinkType>;

    auto renderWhiteSpaceSkippingMaps() -> void;
    auto renderBoundingBox(QVector3D scale) -> void;
    auto renderSlicePolyLines(Option<std::span<const IntersectionPolygon>> polygons, QMatrix4x4 viewProj) -> void;
    auto renderGuiOverlay(std::invocable<> auto fun) -> void;
    auto renderViewManipulation() -> void;
    auto basicMouseInteraction(QMouseEvent* event) -> Option<PropertyLinkType>;
    auto renderSliceGuiInteractions(const Volume& vol) -> void;
    /// the second parameter is a pointer, because c++ does not support putting a reference in an Option.
    /// That means nullptr is used as the None variant.
    auto renderVolumetric(QOpenGLShaderProgram& volumeShader, QOpenGLShaderProgram* volumeShaderLight, std::invocable<QOpenGLShaderProgram&> auto fun) -> void;
    auto renderLightWidget() -> void;
    auto modelView() const -> QMatrix4x4;
    auto projection() const -> const QMatrix4x4&;

#ifdef Q_TEST
    auto initEmpty(const EmptyRenderer& r) -> void;
    auto renderEmpty(const EmptyRenderer& r) -> void;
    auto renderImGuiEmpty(const EmptyRenderer& r) -> void;
    auto reinitEmpty(const EmptyRenderer& r) -> void;
    auto mouseEmpty(QMouseEvent*, const EmptyRenderer& r) -> bool;
#endif

private:
    struct Slice {
        bool showRotate;
        bool showTranslate;
        bool showScale;
        bool showGlobalTranslate;
        std::array<QOpenGLBuffer, 3> polygon;
    };

private:
    std::shared_ptr<VolumeTexture> vol_tex;
    Renderer renderer;
    VolumeWidget* vol_wid;
    Fbo renderer_fbo;
    Fbo white_space_skip_start;
    Fbo white_space_skip_end;

    std::shared_ptr<GeometryEnvironment> geo_env;
    std::shared_ptr<ShaderEnvironment> shader;
    QMatrix4x4 perspective_matrix;
    QMatrix4x4 orthographic_matrix;
    f32 current_x, current_y;
    f32 previous_x, previous_y;
    i32 width{}, height{};
    bool mouse_pressed;
    bool initialized;
    bool needs_redraw;
    u32 update_count;

    bool animating;
    u8 render_index;

    Slice slice;
    XRayData xray;
    VolumeData volume;
    GeneralData general;

    CameraPositionProperty camera_position;
    CameraZoomProperty camera_zoom;
    TransFnProperty trans_fn;
    SlicePositionsProperty slice_positions;
    LightProperty light;

    Option<TransFn> backed_up_transfer_fn_tex;

    ImGuizmo::ViewManipulateData view_manipulate_data;

#ifdef Q_TEST
public:
    usize render_update_count{ 0 };
#endif
};


#endif //VIS_PROJECT_DATARENDERER_H
