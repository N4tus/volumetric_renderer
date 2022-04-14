//
// Created by janek on 14.04.22.
//

// You may need to build the project (run Qt uic code generator) to get "ui_VolumeHeader.h" resolved

#include "VolumeHeader.h"
#include "ui_VolumeHeader.h"


VolumeHeader::VolumeHeader(QButtonGroup* transferFunctionGroup, QWidget *parent) :
        QWidget{parent}, ui{new Ui::VolumeHeader} {
    ui->setupUi(this);
    connect(ui->transfer_function, &QCheckBox::toggled, this, &VolumeHeader::transferFunctionToggled);
    connect(ui->remove, &QToolButton::clicked, this, &VolumeHeader::removeVolumeWidget);
    transferFunctionGroup->addButton(ui->transfer_function);
}

VolumeHeader::~VolumeHeader() {
    delete ui;
}

fn VolumeHeader::transferFunctionToggled(bool checked) -> void {
    if (checked) {
        emit transferFunctionSelected();
    } else {
        emit transferFunctionDeselected();
    }
}
