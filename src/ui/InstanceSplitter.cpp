//
// Created by janek on 12.02.22.
//
#include <QColor>
#include <QChildEvent>

#include "InstanceSplitter.h"

InstanceSplitter::InstanceSplitter(Param param) :
   QSplitter{param.orientation, param.parent},
   maximum{param.maximum},
   instantiated_elements{0},
   creators{ None }
{
    setChildrenCollapsible(false);
    connect(this, &QSplitter::splitterMoved, this, &InstanceSplitter::handleSplitterMoved);
    QMetaObject::invokeMethod(this, &InstanceSplitter::init, Qt::QueuedConnection);
}


fn InstanceSplitter::handleSplitterMoved(i32 pos, i32 index) -> void {
    if (creators) {
        if (index == 1) {
            instantiateElement(creators->left);
            creators->left = newElementInit();
            insertWidget(0, creators->left);
        } else if (index == count()-1) {
            instantiateElement(creators->right);
            creators->right = newElementInit();
            addWidget(creators->right);
        }
    }

    if (instantiated_elements >= maximum && creators) {
        creators->deleteLater();
        creators = None;
    }
}

fn InstanceSplitter::init() -> void {
    creators = Creators {
        .left = newElementInit(),
        .right = newElementInit(),
    };
    let center_element{ newElementInit() };
    addWidget(creators->left);
    addWidget(center_element);
    addWidget(creators->right);
    instantiateElement(center_element);
}

fn InstanceSplitter::removeWidget(InstanceElement* widget) -> void {
    if (indexOf(widget) >= 0) {
        instantiated_elements--;
        widget->deleteLater();
        if (instantiated_elements == 0) {
            emit contentEmpty();
        } else if (!creators) {
            creators = Creators {
                .left = newElementInit(),
                .right = newElementInit(),
            };
            insertWidget(0, creators->left);
            addWidget(creators->right);
        }
    }
}

fn InstanceSplitter::instantiateElement(InstanceElement* element) -> void {
    element->instantiateView(this);
    instantiated_elements++;
}

fn InstanceSplitter::newElementInit() -> InstanceElement* {
    let newElem{ newElement() };
    newElem->init(orientation());
    return newElem;
}

InstanceElement::InstanceElement(QWidget* parent) :
    QWidget{parent},
    orientation{Qt::Orientation::Horizontal}
{
    setAutoFillBackground(true);
    QPalette p{};
    p.setColor(QPalette::Window, QColor{170, 170, 127});
    setPalette(p);
}

fn InstanceElement::init(Qt::Orientation orientation) -> void {
    this->orientation = orientation;
    switch (orientation) {
        case Qt::Horizontal:
            setMinimumWidth(0);
            setMaximumWidth(0);
            break;
        case Qt::Vertical:
            setMinimumHeight(0);
            setMaximumHeight(0);
            break;
    }
}

fn InstanceElement::instantiateView(InstanceSplitter* mvs) -> void {
    switch (orientation) {
        case Qt::Horizontal:
            setMaximumWidth(16777215);
            break;
        case Qt::Vertical:
            setMaximumHeight(16777215);
            break;
    }
    connect(this, &InstanceElement::removeWidget, mvs, &InstanceSplitter::removeWidget);
    instantiate();
}

fn InstanceElement::remove() -> void {
    emit removeWidget(this);
}

