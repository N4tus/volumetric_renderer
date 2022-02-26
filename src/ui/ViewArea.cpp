//
// Created by janek on 12.02.22.
//

#include <random>
#include <QVBoxLayout>
#include <QPushButton>
#include <iostream>

#include "ViewArea.h"
#include "InstanceSplitter.h"
#include "VolumeWidget.h"

const QColor colors[6] { Qt::GlobalColor::red, Qt::GlobalColor::green, Qt::GlobalColor::blue, Qt::GlobalColor::magenta, Qt::GlobalColor::yellow, Qt::GlobalColor::cyan };

ViewArea::ViewArea(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, QWidget* parent) :
        InstanceSplitter{{
            .parent = parent,
            .orientation = Qt::Orientation::Horizontal,
            .maximum = 3
        }},
        dispatcher{std::move(dispatcher)},
        properties{std::move(properties)},
        camera_token{cameraToken}
{
    connect(this, &InstanceSplitter::contentEmpty, this, &ViewArea::addSingleElement);
    std::cout << "ViewAres: " << camera_token << "\n";
}

fn ViewArea::newElement() -> InstanceElement* {
    return new VerticalElement{dispatcher, properties, camera_token, this};
}

fn ViewArea::addSingleElement() -> void {
    let elem{ newElement() };
    instantiateElement(elem);
    insertWidget(1, elem);
}

fn ViewArea::addVolumeWidget(VolumeWidget* volWidget) -> void {
    if (vol_widgets.indexOf(volWidget) < 0) {
        vol_widgets.push_back(volWidget);
    }
}

fn ViewArea::removeVolumeWidget(VolumeWidget* volWidget) -> void {
    if (let idx{ vol_widgets.indexOf(volWidget) }; idx >= 0) {
        vol_widgets.remove(idx);
    }
}

fn ViewArea::reloadShader() -> void {
    for (let& item : vol_widgets) {
        item->reloadShader();
    }
}

VerticalElement::VerticalElement(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, ViewArea* area) :
    InstanceElement{area},
    dispatcher{std::move(dispatcher)},
    properties{std::move(properties)},
    camera_token{cameraToken},
    area{area}
{
    std::cout << "VerticalElement: " << camera_token << "\n";
}

fn VerticalElement::instantiate() -> void {
    let layout{ new QVBoxLayout{ this } };
    let area{ new VerticalArea{ dispatcher, properties, camera_token, this->area, this} };
    connect(area, &InstanceSplitter::contentEmpty, this, &VerticalElement::remove);
    layout->addWidget(area);
    setLayout(layout);
}

VerticalElement::~VerticalElement() {
    qDebug() << "delete vertical element";
}

VerticalArea::VerticalArea(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, ViewArea* area, QWidget *parent) :
    InstanceSplitter{{ .parent = parent, .maximum = 2}},
    dispatcher{std::move(dispatcher)},
    properties{std::move(properties)},
    camera_token{cameraToken},
    area{area}
{
    std::cout << "VerticalArea: " << camera_token << "\n";
}


fn VerticalArea::newElement() -> InstanceElement* {
    return new VolumeElement{ dispatcher, properties, camera_token, area, this } ;
}

VolumeElement::VolumeElement(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, ViewArea* area, QWidget* parent) :
    InstanceElement{ parent },
    dispatcher{std::move(dispatcher)},
    properties{std::move(properties)},
    camera_token{cameraToken},
    area{area}
{
    std::cout << "VolumeElement: " << camera_token << "\n";
}

fn VolumeElement::instantiate() -> void {
    QPalette p{};
    std::default_random_engine generator{};
    generator.seed(std::chrono::system_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<i32> distribution{0, 5};
    p.setColor(QPalette::Window, colors[distribution(generator)]);
    setPalette(p);

    let layout{ new QVBoxLayout{} };
    let buttonLayout{ new QHBoxLayout{} };
    let removeBtn{ new QPushButton{"remove"} };
    let linkBtn{ new QPushButton{"link"} };
    let vol{ new VolumeWidget{dispatcher, properties, camera_token} };

    buttonLayout->addWidget(removeBtn);
    buttonLayout->addWidget(linkBtn);

    layout->addLayout(buttonLayout);
    layout->addWidget(vol);

    setLayout(layout);
    connect(removeBtn, &QPushButton::pressed, [this, vol](){
        area->removeVolumeWidget(vol);
        vol->detachFromRenderer();
        remove();
    });
    connect(linkBtn, &QPushButton::pressed, [this, vol, linkBtn](){
        if (linkBtn->text() == "link") {
            vol->link(camera_token);
            linkBtn->setText("unlink");
        } else {
            vol->unlink(camera_token);
            linkBtn->setText("link");
        }
    });
    area->addVolumeWidget(vol);
}