//
// Created by janek on 12.02.22.
//

#include <random>
#include <QVBoxLayout>
#include <QPushButton>

#include "ViewArea.h"
#include "InstanceSplitter.h"
#include "VolumeWidget.h"

const QColor colors[6] { Qt::GlobalColor::red, Qt::GlobalColor::green, Qt::GlobalColor::blue, Qt::GlobalColor::magenta, Qt::GlobalColor::yellow, Qt::GlobalColor::cyan };

ViewArea::ViewArea(QWidget* parent) :
        InstanceSplitter{{
            .parent = parent,
            .orientation = Qt::Orientation::Horizontal,
            .maximum = 3
        }},
        vol_tex{ std::move(std::make_shared<VolumeTexture>()) }
{
    connect(this, &InstanceSplitter::contentEmpty, this, &ViewArea::addSingleElement);
}

fn ViewArea::newElement() -> InstanceElement* {
    return new VerticalElement{ vol_tex, this};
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

VerticalElement::VerticalElement(std::shared_ptr<VolumeTexture> volTex, ViewArea* area) :
    InstanceElement{area},
    vol_tex{std::move(volTex)},
    area{area}
{}

fn VerticalElement::instantiate() -> void {
    let layout{ new QVBoxLayout{ this } };
    let area{ new VerticalArea{ vol_tex, this->area, this} };
    connect(area, &InstanceSplitter::contentEmpty, this, &VerticalElement::remove);
    layout->addWidget(area);
    setLayout(layout);
}

VerticalElement::~VerticalElement() {
    qDebug() << "delete vertical element";
}

VerticalArea::VerticalArea(std::shared_ptr<VolumeTexture> volTex, ViewArea* area, QWidget *parent) :
    InstanceSplitter{{ .parent = parent, .maximum = 2}},
    vol_tex{ std::move(volTex) },
    area{area}
{}


fn VerticalArea::newElement() -> InstanceElement* {
    return new VolumeElement{ vol_tex, area, this };
}

VolumeElement::VolumeElement(std::shared_ptr<VolumeTexture> volTex, ViewArea* area, QWidget* parent) :
    InstanceElement{ parent },
    vol_tex{ std::move(volTex) },
    area{area}
{}

fn VolumeElement::instantiate() -> void {
    QPalette p{};
    std::default_random_engine generator{};
    generator.seed(std::chrono::system_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<i32> distribution{0, 5};
    p.setColor(QPalette::Window, colors[distribution(generator)]);
    setPalette(p);
    let layout{ new QVBoxLayout{this} };
    setLayout(layout);
    let removeBtn{ new QPushButton{this} };
    removeBtn->setText("remove");
    layout->addWidget(removeBtn);
    let vol{ new VolumeWidget{ GeometryBuffer{CUBE_VERTEX_DATA, CUBE_INDEX_DATA}, vol_tex, this} };
    layout->addWidget(vol);
    connect(removeBtn, &QPushButton::pressed, [this, vol](){
        area->removeVolumeWidget(vol);
        remove();
    });
    area->addVolumeWidget(vol);
}