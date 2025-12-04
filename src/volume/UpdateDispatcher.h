//
// Created by janek on 22.02.22.
//

#ifndef VIS_PROJECT_UPDATEDISPATCHER_H
#define VIS_PROJECT_UPDATEDISPATCHER_H

#include <memory>
#include <variant>
#include <span>

#include <QObject>
#include <QTimer>
#include <QMultiHash>
#include "DataRenderer.h"
#include "DataRendererStore.h"
#include "property_link.h"
#include "LinkToken.h"
#include "../ui/render_settings_event.h"
#include "../oxidize.h"

namespace UDState {

struct Idle{};
struct EventPause{};

using State = std::variant<Idle, EventPause>;

}

class UpdateDispatcher : public QObject{
    Q_OBJECT

    NO_COPY(UpdateDispatcher);
public:
    UpdateDispatcher(std::shared_ptr<GeometryEnvironment> geoEnv, std::shared_ptr<VolumeTexture> volTex, std::shared_ptr<ShaderEnvironment> shaderEnv, QObject* parent = nullptr);

    auto requestRenderer(VolumeWidget* volWidget) -> Option<RendererIndex>;
    auto removeRender(RendererIndex rIdx) -> bool;
    auto cloneTransFn(TransFnIndex tIdx) -> Option<TransFnIndex>;
    auto globalUpdate(RendererIndex idx) -> void;
    auto updateAll() -> void;
    auto link(RendererIndex idx, LinkProperty property, bool firstLink) -> void;
    auto unlink(RendererIndex idx, PropertyLinkType linkType, bool lastLink) -> void;
    auto setRenderer(RendererIndex rIdx, Renderer renderer) -> void;

    auto resize(RendererIndex idx, i32 w, i32 h) -> void;
    auto render(RendererIndex idx) -> void;
    auto mouseRelease(RendererIndex idx, QMouseEvent* event) -> void;
    auto mousePress(RendererIndex idx, QMouseEvent* event) -> void;
    auto mouseMove(RendererIndex idx, QMouseEvent* event) -> void;
    auto mouseScroll(RendererIndex idx, QWheelEvent* event) -> void;
    auto keyPress(RendererIndex idx, QKeyEvent* event) -> void;
    auto keyRelease(RendererIndex idx, QKeyEvent* event) -> void;

    auto markForRedraw(std::span<const RendererIndex> other_renderers) -> void;
    auto detachFromRenderer(RendererIndex idx) -> void;

//    auto getTransFn(RendererIndex idx) ->
    auto getTransFn(TransFnIndex idx) -> TransferFunction*;
    auto getTransFn(TransFnIndex idx) const -> const TransferFunction*;
    auto removeTransFn(TransFnIndex idx) -> void;

    auto startAnimation(RendererIndex idx, PropertyLinkType linkType) -> void;
    auto stopAnimation(RendererIndex idx, PropertyLinkType linkType) -> void;

    auto sampleTransFn(TransFnIndex idx) -> void;
    auto getTransferFunctionIndexForRenderer(RendererIndex rIdx) -> Option<TransFnIndex>;
    auto createSettingsUpdateSignal(RendererIndex rIdx) -> Option<SettingsUpdateSignal>;
    auto qualityUpdate(RendererIndex rIdx, GeneralData data) -> void;
    auto xRayUpdate(RendererIndex rIdx, XRayData data) -> void;
    auto volumeUpdate(RendererIndex rIdx, VolumeData data) -> void;
    auto sliceUpdate(RendererIndex rIdx, SliceData data) -> void;
    auto lightUpdate(RendererIndex rIdx, LightData data) -> void;

public slots:
    auto deleteTextures() -> void;

private slots:
    auto animationUpdate() -> void;

private:
    DataRendererStore all_renderers;

    UDState::State state;

    QTimer animation_timer;

    QMultiHash<PropertyLinkType, RendererIndex> active_animations;

    friend class UpdateDispatcherTest;
};


#endif //VIS_PROJECT_UPDATEDISPATCHER_H
