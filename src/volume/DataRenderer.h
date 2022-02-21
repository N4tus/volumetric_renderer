//
// Created by janek on 15.02.22.
//

#ifndef VIS_PROJECT_DATARENDERER_H
#define VIS_PROJECT_DATARENDERER_H

#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>
#include <QMouseEvent>
#include "VolumeTexture.h"

#include "GeometryBuffer.h"
#include "renderer_types.h"
#include "../oxidize.h"

class VolumeWidget;


class DataRenderer : protected QOpenGLExtraFunctions {
public:
    explicit DataRenderer(std::shared_ptr<VolumeTexture> volTex, GeometryBuffer&& cubeBuffer);

    fn init(VolumeWidget* volWid) -> void;

    fn render() -> void;
    fn reinit(const Renderer& rend) -> void;
    fn initRenderer() -> void;

    fn mouseMove(QMouseEvent* event) -> void;
    fn mousePress(QMouseEvent* event) -> void;
    fn mouseRelease(QMouseEvent* event) -> void;

    fn resize(i32 w, i32 h) -> void;

    fn reloadShader() -> void;
    fn renderChange(Renderer r) -> void;

private: // implemented in renderer.cpp

    [[nodiscard]] fn arcballVector(f32 x, f32 y) const -> QVector3D;

    fn initVolume(const VolumeRenderer& r) -> void;
    fn initXRay(const XRayRenderer& r) -> void;
    fn initSlice(const SliceRenderer& r) -> void;
    fn initContour(const ContourRenderer& r) -> void;

    fn renderVolume(const VolumeRenderer& r) -> void;
    fn renderXRay(const XRayRenderer& r) -> void;
    fn renderSlice(const SliceRenderer& r) -> void;
    fn renderContour(const ContourRenderer& r) -> void;

    fn reinitVolume(const VolumeRenderer& r) -> void;
    fn reinitXRay(const XRayRenderer& r) -> void;
    fn reinitSlice(const SliceRenderer& r) -> void;
    fn reinitContour(const ContourRenderer& r) -> void;

    fn mouseVolume(QMouseEvent*, const VolumeRenderer& r) -> bool;
    fn mouseXRay(QMouseEvent*, const XRayRenderer& r) -> bool;
    fn mouseSlice(QMouseEvent*, const SliceRenderer& r) -> bool;
    fn mouseContour(QMouseEvent*, const ContourRenderer& r) -> bool;

private:
    std::shared_ptr<VolumeTexture> vol_tex;
    Renderer renderer;
    VolumeWidget* vol_wid;

    GeometryBuffer cube_buffer;
    QOpenGLShaderProgram cube_program;
    QMatrix4x4 projection_matrix;
    QMatrix4x4 model_view_matrix;
    f32 current_x, current_y;
    f32 previous_x, previous_y;
    i32 width{}, height{};
};


#endif //VIS_PROJECT_DATARENDERER_H
