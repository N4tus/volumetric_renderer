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

ViewArea::ViewArea(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, QWidget* parent) :
        InstanceSplitter{{
            .parent = parent,
            .orientation = Qt::Orientation::Horizontal,
            .maximum = 3
        }},
        dispatcher{std::move(dispatcher)},
        properties{std::move(properties)},
        camera_token{cameraToken},
        initial_widget{nullptr},
        need_initial_widget{false}
{
    connect(this, &InstanceSplitter::contentEmpty, this, &ViewArea::addSingleElement);

    setAutoFillBackground(true);
    QPalette p{};
    p.setColor(QPalette::Window, QColor{170, 170, 127});
    setPalette(p);
    setHandleWidth(10);
}

fn ViewArea::newElement() -> InstanceElement* {
    return new VerticalElement{dispatcher, properties, camera_token, this};
}

fn ViewArea::addSingleElement() -> void {
    let elem{ newElement() };
    instantiateElement(elem);
    insertWidget(1, elem);
}

fn ViewArea::setInitialWidget(VolumeWidget* widget) -> void{
    if (!initial_widget) {
        initial_widget = widget;
    }
}

fn ViewArea::initialWidget() -> VolumeWidget* {
    TRY(initial_widget)->show();
    return initial_widget;
}

fn ViewArea::takeNeedInitialWidget() -> bool {
    let res{ need_initial_widget };
    need_initial_widget = false;
    return res;
}

fn ViewArea::saveVolumeWidget(VolumeWidget *volWid) -> void {
    save_layout->addWidget(volWid);
    need_initial_widget = true;
    volWid->hide();
}

fn ViewArea::volumeWidgetReady() -> void {
    emit ready();
}

fn ViewArea::setSaveLayout(QVBoxLayout* saveLayout) -> void {
    save_layout = saveLayout;
}

VerticalElement::VerticalElement(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, ViewArea* area) :
    InstanceElement{area},
    dispatcher{std::move(dispatcher)},
    properties{std::move(properties)},
    camera_token{cameraToken},
    area{area}
{
    setContentsMargins(0, 0, 0, 0);
    setAutoFillBackground(true);
    QPalette p{};
    p.setColor(QPalette::Window, QColor{127, 170, 170});
    setPalette(p);
}

fn VerticalElement::instantiate() -> void {
    let layout{ new QVBoxLayout{ this } };
    layout->setContentsMargins(0, 0, 0, 0);
    let newArea{ new VerticalArea{ dispatcher, properties, camera_token, this->area, this} };
    connect(newArea, &InstanceSplitter::contentEmpty, this, &VerticalElement::remove);
    layout->addWidget(newArea);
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
    setContentsMargins(0, 0, 0, 0);
    setHandleWidth(10);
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
    setAutoFillBackground(true);
    setContentsMargins(0, 0, 0, 0);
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
    let selectTransFnBtn{ new QPushButton{"trans fn"} };
    let vol{ area->takeNeedInitialWidget() ? area->initialWidget() : new VolumeWidget{dispatcher, properties} };
    connect(vol, &VolumeWidget::ready, area, &ViewArea::volumeWidgetReady);
    area->setInitialWidget(vol);

    buttonLayout->addWidget(removeBtn);
    buttonLayout->addWidget(selectTransFnBtn);
    buttonLayout->addWidget(linkBtn);

    layout->addLayout(buttonLayout);
    layout->addWidget(new VolumeWidgetWrapper{vol, this});

    setLayout(layout);
    connect(removeBtn, &QPushButton::pressed, [this, vol](){
        vol->detachFromRenderer();
        if (area->initialWidget() == vol) {
            area->saveVolumeWidget(vol);
        }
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
    connect(selectTransFnBtn, &QPushButton::pressed, [this, vol](){
        emit area->selectTransferFunction(vol->transferFunction());
    });
}