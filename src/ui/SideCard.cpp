//
// Created by janek on 08.03.22.
//

#include <iostream>

#include <QVBoxLayout>
#include "SideCard.h"
#include "TransferFnWidget.h"


SideCard::SideCard(std::shared_ptr<GeometryEnvironment> geoEnv, std::shared_ptr<ShaderEnvironment> shaderEnv, std::shared_ptr<VolumeTexture> volume, QWidget* parent) :
    QWidget{parent},
    volume_tex{std::move(volume)},
    histogram_tex{},
    geo_env{std::move(geoEnv)},
    shader_env{std::move(shaderEnv)},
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

fn SideCard::recreateHistogram() -> void {
    if (let& volume{ volume_tex->getVolume() }; volume) {
        histogram = std::move(generateHistogram(*volume));

        auto& t{ *histogram_tex };
        if (t.isCreated()) {
            t.destroy();
        }
        t.setWrapMode(QOpenGLTexture::ClampToBorder);
        t.setFormat(QOpenGLTexture::R32F);
        t.setMinificationFilter(QOpenGLTexture::Linear);
        t.setMagnificationFilter(QOpenGLTexture::Linear);
        t.setAutoMipMapGenerationEnabled(false);
        t.setSize(HISTOGRAM_SIZE);
        t.allocateStorage();

        let data{ reinterpret_cast<const void*>(histogram->data()) };
        t.setData(QOpenGLTexture::Red, QOpenGLTexture::Float32, data);

        TransferFunction transFn{histogram_tex, std::move(geo_env), std::move(shader_env), 10, 10};
        emit setTransferFunction(MoveCell{std::move(transFn)});

        emit renderTransFn();
    }
}

fn SideCard::init() -> void {
    let mainLayout{ new QVBoxLayout{} };
    let layout{ new QVBoxLayout{} };
    let transFnWidget{ new TransferFnWidget{this} };
    add_segment_btn = { new QPushButton{"new segment"} };
    add_segment_btn->setDisabled(true);

    layout->addWidget(add_segment_btn);
    layout->addWidget(transFnWidget);

    histogram_tex = std::make_shared<QOpenGLTexture>(QOpenGLTexture::Target1D);
    connect(&*volume_tex, &VolumeTexture::requestUpdate, this, &SideCard::recreateHistogram);
    connect(this, &SideCard::renderTransFn, transFnWidget, &TransferFnWidget::update2);
    connect(this, &SideCard::setTransferFunction, transFnWidget, &TransferFnWidget::setTransferFunction);
    connect(add_segment_btn, &QPushButton::pressed, this, &SideCard::addSegment);
    connect(add_segment_btn, &QPushButton::pressed, transFnWidget, &TransferFnWidget::addSegment);
    connect(transFnWidget, &TransferFnWidget::addedSegment, this, &SideCard::addedSegment);
    connect(transFnWidget, &TransferFnWidget::segmentsEmpty, this, &SideCard::addSegment);

    let botWidget{ new QWidget{} };
    mainLayout->addLayout(layout, 1);
    mainLayout->addWidget(botWidget, 1);
    setLayout(mainLayout);
    emit ready();
}