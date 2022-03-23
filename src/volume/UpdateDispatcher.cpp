//
// Created by janek on 22.02.22.
//

#include "UpdateDispatcher.h"

UpdateDispatcher::UpdateDispatcher(std::shared_ptr<GeometryEnvironment> geoEnv, std::shared_ptr<VolumeTexture> allRenderers, std::shared_ptr<ShaderEnvironment> shaderEnv, QObject* parent) :
    QObject{parent},
    all_renderers{ std::move(allRenderers), std::move(geoEnv), std::move(shaderEnv) },
    animation_timer{},
    active_animations{}
{
    animation_timer.setInterval(41);
    connect(&animation_timer, &QTimer::timeout, this, &UpdateDispatcher::animationUpdate);
}

fn UpdateDispatcher::globalUpdate(RendererIndex idx) -> void {
    if (auto r{ all_renderers.get(idx) }; r) {
        r->update();
        updateAll();
    }
}

fn UpdateDispatcher::updateAll() -> void {
    let now{ std::chrono::system_clock::now() };
    auto it{ all_renderers.begin() };
    let end{ all_renderers.end() };
    for (; it != end; ++it) {
        let later{ std::chrono::system_clock::now() };
        let diff{ std::chrono::duration_cast<std::chrono::milliseconds>(later - now) };
        if (diff.count() >= 200) {
            qDebug() << "render time:" << diff.count();
            break;
        }
        let renderer{ *it };
        if (renderer->needsRedraw()) {
            renderer->update();
        }
    }
    // if state is EventPause, then there is a future re-update already planned so no need to schedule another one.
    let hasUnfinishedUpdates{ std::holds_alternative<UDState::EventPause>(state) };

    auto anyOutdatedRenderers{ false };
    for (; it != end; ++it) {
        anyOutdatedRenderers |= (*it)->needsRedraw();
    }
    if (anyOutdatedRenderers && hasUnfinishedUpdates) {
        state = UDState::EventPause{};
        QMetaObject::invokeMethod(this, &UpdateDispatcher::updateAll, Qt::QueuedConnection);
    } else {
        state = UDState::Idle{};
    }
}

fn UpdateDispatcher::animationUpdate() -> void {
    let end{ active_animations.keyEnd() };
    for (auto keyIt{ active_animations.keyBegin() }; keyIt != end; ++keyIt) {
        for (let renderIdx : active_animations.values(*keyIt)) {
            let dataRenderer{ all_renderers.get(renderIdx) };
            TRY(dataRenderer)->update2(*keyIt);
        }
    }
}


fn UpdateDispatcher::requestRenderer(VolumeWidget* volWidget) -> Option<RendererIndex> {
    return all_renderers.requestNew(volWidget);
}

fn UpdateDispatcher::resize(RendererIndex idx, i32 w, i32 h) -> void {
    if (let r{ all_renderers.get(idx) }; r) {
        r->resize(w, h);
    }
};

fn UpdateDispatcher::render(RendererIndex idx) -> void {
    if (let r{ all_renderers.get(idx) }; r) {
        r->render();
    }
}

fn UpdateDispatcher::mouseRelease(RendererIndex idx, QMouseEvent* event) -> void {
    if (let r{ all_renderers.get(idx) }; r) {
        r->mouseRelease(event);
    }
}

fn UpdateDispatcher::mousePress(RendererIndex idx, QMouseEvent* event) -> void {
    if (let r{ all_renderers.get(idx) }; r) {
        r->mousePress(event);
    }
}

fn UpdateDispatcher::mouseMove(RendererIndex idx, QMouseEvent* event) -> void {
    if (let r{ all_renderers.get(idx) }; r) {
        r->mouseMove(event);
    }
}

fn UpdateDispatcher::markForRedraw(const std::vector<RendererIndex>& other_renderers) -> void {
    for (let indices : other_renderers) {
        if (let r{ all_renderers.get(indices) }; r) {
            r->markForRedraw();
        }
    }
}

fn UpdateDispatcher::link(RendererIndex idx, LinkProperty property, bool firstLink) -> void {
    if(let r{ all_renderers.get(idx) }; r) {
        r->link(std::move(property), firstLink);
    }
}

fn UpdateDispatcher::unlink(RendererIndex idx, PropertyLinkType linkType) -> void {
    if(let r{ all_renderers.get(idx) }; r) {
        r->unlink(linkType);
    }
}

fn UpdateDispatcher::detachFromRenderer(RendererIndex idx) -> void {
    if(let r{ all_renderers.get(idx) }; r) {
        r->detachFromRenderer();
    }
}

fn UpdateDispatcher::getTransFn(RendererIndex idx) -> TransferFunction* {
    return all_renderers.getTransFn(idx);
}

fn UpdateDispatcher::getTransFn(RendererIndex idx) const -> const TransferFunction* {
    return all_renderers.getTransFn(idx);
}

fn UpdateDispatcher::startAnimation(RendererIndex idx, PropertyLinkType linkType) -> void {
    active_animations.insert(linkType, idx);
    if (!animation_timer.isActive()) {
        animation_timer.start();
    }
}

fn UpdateDispatcher::stopAnimation(RendererIndex idx, PropertyLinkType linkType) -> void {
    active_animations.remove(linkType, idx);
    if (active_animations.empty()) {
        animation_timer.stop();
    }
}
