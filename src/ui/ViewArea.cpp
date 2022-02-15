//
// Created by janek on 12.02.22.
//

#include <random>
#include <QVBoxLayout>
#include <QPushButton>

#include "ViewArea.h"
#include "InstanceSplitter.h"

const QColor colors[6] { Qt::GlobalColor::red, Qt::GlobalColor::green, Qt::GlobalColor::blue, Qt::GlobalColor::magenta, Qt::GlobalColor::yellow, Qt::GlobalColor::cyan };

ViewArea::ViewArea(QWidget* parent) :
        InstanceSplitter{{
            .parent = parent,
            .orientation = Qt::Orientation::Horizontal,
            .maximum = 3
        }}
{
    connect(this, &InstanceSplitter::contentEmpty, this, &ViewArea::addSingleElement);
}

fn ViewArea::newElement() -> InstanceElement* {
    return new VerticalElement{this};
}

fn ViewArea::addSingleElement() -> void {
    let elem{ newElement() };
    instantiateElement(elem);
    insertWidget(1, elem);
}

VerticalElement::VerticalElement(QWidget* parent) : InstanceElement{parent} {}

fn VerticalElement::instantiate() -> void {
    let layout{ new QVBoxLayout{ this } };
    let area{ new VerticalArea{this} };
    connect(area, &InstanceSplitter::contentEmpty, this, &VerticalElement::remove);
    layout->addWidget(area);
    setLayout(layout);
}

VerticalArea::VerticalArea(QWidget *parent) :
        InstanceSplitter{{ .parent = parent, .maximum = 2}}
{}

fn VerticalArea::newElement() -> InstanceElement* {
    return new VolumeElement{ this };
}

VolumeElement::VolumeElement(QWidget* parent) : InstanceElement{ parent } {}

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

    connect(removeBtn, &QPushButton::pressed, this, &VolumeElement::remove);
}