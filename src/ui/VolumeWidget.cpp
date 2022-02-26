//
// Created by janek on 04.02.22.
//
#include "VolumeWidget.h"

#include <utility>


VolumeWidget::VolumeWidget(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, QWidget *parent, Qt::WindowFlags f) :
    QOpenGLWidget{parent, f},
    data_renderer{},
    dispatcher{std::move(dispatcher)},
    properties{std::move(properties)},
    camera_token{cameraToken}
{
}

fn VolumeWidget::initializeGL() -> void {
    initializeOpenGLFunctions();
    if (let idx{ dispatcher->requestRenderer(this) }; idx) {
        let i{ *idx };
        data_renderer = i;
    }
}

fn VolumeWidget::resizeGL(i32 w, i32 h) -> void {
    dispatcher->resize(data_renderer, w, h);
}

fn VolumeWidget::paintGL() -> void {
    dispatcher->render(data_renderer);
}

fn VolumeWidget::mouseReleaseEvent(QMouseEvent* event) -> void {
    dispatcher->mouseRelease(data_renderer, event);
}

fn VolumeWidget::mousePressEvent(QMouseEvent* event) -> void {
    dispatcher->mousePress(data_renderer, event);
}

fn VolumeWidget::mouseMoveEvent(QMouseEvent* event) -> void {
    dispatcher->mouseMove(data_renderer, event);
}

fn VolumeWidget::update2(PropertyLinkType link) -> void {
    if (let linkedRenderers{ properties->getLinkedRenderers(getTokenByType(link)) }; linkedRenderers) {
        dispatcher->markForRedraw(**linkedRenderers);
    } else {
        dispatcher->markForRedraw(std::vector<RendererIndex>{ data_renderer });
    }
    dispatcher->globalUpdate(data_renderer);
}

fn VolumeWidget::reloadShader() -> void {
    dispatcher->reloadShader(data_renderer);
}

fn VolumeWidget::getTokenByType(PropertyLinkType linkType) -> LinkToken {
    static_assert(PROPERTY_LINK_COUNT == 1, "switch-case is missing cases");
    switch(linkType) {
        case PropertyLinkType::CAMERA_POS:
            return camera_token;
        default:
            qFatal("switch-case is missing cases");
    }
}

fn VolumeWidget::link(LinkToken token) -> void {
    if (let res{ properties->addLink(token, data_renderer) }; res){
        auto[property, firstLink]{ *res };
        dispatcher->link(data_renderer, std::move(property), firstLink);
    }
}

fn VolumeWidget::unlink(LinkToken token) -> void {
    properties->removeLink(token, data_renderer);
    dispatcher->unlink(data_renderer, token.linkType());
}

fn VolumeWidget::detachFromRenderer() -> void {
    dispatcher->detachFromRenderer(data_renderer);
    properties->removeAllLinks(data_renderer);
}
