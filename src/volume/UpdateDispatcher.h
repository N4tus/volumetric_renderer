//
// Created by janek on 22.02.22.
//

#ifndef VIS_PROJECT_UPDATEDISPATCHER_H
#define VIS_PROJECT_UPDATEDISPATCHER_H

#include <memory>
#include <variant>

#include <QObject>
#include <QTimer>
#include <QMultiHash>
#include "DataRenderer.h"
#include "DataRendererStore.h"
#include "property_link.h"
#include "LinkToken.h"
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

    fn requestRenderer(VolumeWidget* volWidget) -> Option<RendererIndex>;
    fn globalUpdate(RendererIndex idx) -> void;
    fn link(RendererIndex idx, LinkProperty property, bool firstLink) -> void;
    fn unlink(RendererIndex idx, PropertyLinkType linkType) -> void;

    fn resize(RendererIndex idx, i32 w, i32 h) -> void;
    fn render(RendererIndex idx) -> void;
    fn mouseRelease(RendererIndex idx, QMouseEvent* event) -> void;
    fn mousePress(RendererIndex idx, QMouseEvent* event) -> void;
    fn mouseMove(RendererIndex idx, QMouseEvent* event) -> void;

    fn markForRedraw(const std::vector<RendererIndex>& other_renderers) -> void;
    fn detachFromRenderer(RendererIndex idx) -> void;

    /// get the transfer function associated with the given renderer. This may NOT be the currently used transfer function,
    /// but the transfer function owned by this renderer.
    fn getTransFn(RendererIndex idx) -> TransferFunction*;

    /// get the transfer function associated with the given renderer. This may NOT be the currently used transfer function,
    /// but the transfer function owned by this renderer.
    fn getTransFn(RendererIndex idx) const -> const TransferFunction*;

    fn startAnimation(RendererIndex idx, PropertyLinkType linkType) -> void;
    fn stopAnimation(RendererIndex idx, PropertyLinkType linkType) -> void;

private slots:
    fn updateAll() -> void;
    fn animationUpdate() -> void;

private:
    DataRendererStore all_renderers;

    UDState::State state;

    QTimer animation_timer;

    QMultiHash<PropertyLinkType, RendererIndex> active_animations;

    friend class UpdateDispatcherTest;
};


#endif //VIS_PROJECT_UPDATEDISPATCHER_H
