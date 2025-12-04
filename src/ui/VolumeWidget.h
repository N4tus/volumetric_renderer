//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_VOLUMEWIDGET_H
#define VIS_PROJECT_VOLUMEWIDGET_H


#include <QOpenGLWidget>
#include <QOpenGLExtraFunctions>
#include <QOpenGLShaderProgram>

#include <QtImGui.h>

#include "render_settings_event.h"
#include "../volume/VolumeTexture.h"
#include "../volume/DataRenderer.h"
#include "../volume/UpdateDispatcher.h"
#include "../volume/property_link.h"
#include "../volume/SharedProperties.h"
#include "../oxidize.h"

class VolumeWidget : public QOpenGLWidget, protected QOpenGLExtraFunctions {
    Q_OBJECT
public:
    VolumeWidget(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags{});

    inline auto getImGuiRef() -> QtImGui::RenderRef {
        return ref;
    };
    auto dataRenderer() -> RendererIndex;
    auto transferFunction() -> TransFnIndex;
    auto transferFunctionByIdx(TransFnIndex tIdx) -> TransferFunction*;
    auto cloneTransFn(TransFnIndex tIdx) -> Option<TransFnIndex>;
    auto removeTransFn(TransFnIndex tIdx) -> void;
    auto sampleTransferFunction() -> void;
    auto getTokenByType(PropertyLinkType linkType) -> LinkToken;
    auto notifyNewTransferFunction(TransFnIndex tIdx) -> void;
    auto notifyNewRenderSettings(SettingsUpdateSignal sig) -> void;

signals:
    auto ready() -> void;
    auto updateTransFnWidgetIfCurrentlyDisplayed(TransFnIndex tIdx, Option<LinkToken> tFnLinkToken) -> void;
    auto updateRenderSettingsIfCurrentlyDisplayed(RendererIndex rIdx, SettingsUpdateSignal sig) -> void;
    auto showTransferFunction(TransFnIndex tIdx, Option<LinkToken> tFnLinkToken) -> void;
    auto showRenderSettings(RendererIndex rIdx, SettingsUpdateSignal sig) -> void;

public slots:
    auto update2(PropertyLinkType link) -> void;

    auto link(LinkToken token) -> void;
    auto unlink(LinkToken token) -> void;
    auto detachFromRenderer() -> void;
    auto startAnimation(PropertyLinkType linkType) -> void;
    auto stopAnimation(PropertyLinkType linkType) -> void;
    auto setRenderer(Renderer renderer) -> void;
    auto transferFunctionSelected() -> void;
    auto transferFunctionDeselected() -> void;

    auto updateQuality(RendererIndex idx, GeneralData event) -> void;
    auto updateXray(RendererIndex idx, XRayData event) -> void;
    auto updateVolume(RendererIndex idx, VolumeData event) -> void;
    auto updateSlice(RendererIndex idx, SliceData event) -> void;
    auto updateLight(RendererIndex idx, LightData event) -> void;

protected:
    auto initializeGL() -> void override;
    auto resizeGL(int w, int h) -> void override;
    auto paintGL() -> void override;
    auto mousePressEvent(QMouseEvent* event) -> void override;
    auto mouseReleaseEvent(QMouseEvent* event) -> void override;
    auto mouseMoveEvent(QMouseEvent* event) -> void override;
    auto wheelEvent(QWheelEvent* event) -> void override;
    auto keyPressEvent(QKeyEvent* event) -> void override;
    auto keyReleaseEvent(QKeyEvent* event) -> void override;

private:

    std::shared_ptr<UpdateDispatcher> dispatcher;
    std::shared_ptr<SharedProperties> properties;
    RendererIndex data_renderer;

    static_assert(PROPERTY_LINK_COUNT == 5, "LinkTokens are missing");
    LinkToken camera_token;
    LinkToken zoom_token;
    LinkToken trans_fn_token;
    LinkToken slice_position_token;
    LinkToken light_token;

    QtImGui::RenderRef ref;
};

class VolumeWidgetWrapper : public QWidget {
public:
    explicit VolumeWidgetWrapper(VolumeWidget* volWid, QWidget* parent = nullptr);

};


#endif //VIS_PROJECT_VOLUMEWIDGET_H
