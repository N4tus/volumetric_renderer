//
// Created by janek on 08.03.22.
//

#include <iostream>

#include <QVBoxLayout>
#include "SideCard.h"


SideCard::SideCard(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<GeometryEnvironment> geoEnv, std::shared_ptr<ShaderEnvironment> shaderEnv, std::shared_ptr<VolumeTexture> volume, QWidget* parent) :
    QWidget{parent},
    volume_tex{std::move(volume)},
    geo_env{std::move(geoEnv)},
    shader_env{std::move(shaderEnv)},
    dispatcher{std::move(dispatcher)},
    add_segment_btn{nullptr}
{
    setAutoFillBackground(true);
    QPalette p{};
    p.setColor(QPalette::Window, QColor{240, 240, 240});
    setPalette(p);
    QMetaObject::invokeMethod(this, &SideCard::init, Qt::QueuedConnection);
}

fn SideCard::addedSegment() -> void {
    add_segment_btn->setDisabled(false);
}

fn SideCard::addSegment() -> void {
    add_segment_btn->setDisabled(true);
}

fn SideCard::init() -> void {
    let mainLayout{ new QVBoxLayout{} };
    let layout{ new QVBoxLayout{} };
    transfer_fn_widget = new TransferFnWidget{dispatcher, this};
    add_segment_btn = { new QPushButton{"new segment"} };
    add_segment_btn->setDisabled(true);

    layout->addWidget(add_segment_btn);
    layout->addWidget(transfer_fn_widget);

    connect(this, &SideCard::renderTransFn, transfer_fn_widget, &TransferFnWidget::update2);
    connect(add_segment_btn, &QPushButton::pressed, this, &SideCard::addSegment);
    connect(add_segment_btn, &QPushButton::pressed, transfer_fn_widget, &TransferFnWidget::addSegment);
    connect(transfer_fn_widget, &TransferFnWidget::addedSegment, this, &SideCard::addedSegment);
    connect(transfer_fn_widget, &TransferFnWidget::segmentsEmpty, this, &SideCard::addSegment);

    let botWidget{ new QWidget{} };
    mainLayout->addLayout(layout, 1);
    mainLayout->addWidget(botWidget, 1);
    setLayout(mainLayout);
    emit ready();
}

fn SideCard::setTransferFunction(RendererIndex transFn) -> void {
    transfer_fn_widget->setTransferFunction(transFn);
}
