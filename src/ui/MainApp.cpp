#include <QVBoxLayout>
#include "MainApp.h"
#include "ui_MainApp.h"
#include "../volume/dat_reader.h"

MainApp::MainApp(QWidget *parent) :
        QMainWindow{parent},
        ui{new Ui::MainApp}
{
    ui->setupUi(this);
    let volTex{     std::make_shared<VolumeTexture>() };
    let dispatcher{ std::make_shared<UpdateDispatcher>(volTex) };
    let properties{ std::make_shared<SharedProperties>() };
    let cameraLinkToken{ properties->requestToken(PropertyLinkType::CAMERA_POS) };
    view_area = new ViewArea{ dispatcher, properties, cameraLinkToken };
    let layout{ new QVBoxLayout{} };
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(view_area);

    let centerWidget{ new QWidget{} };
    centerWidget->setLayout(layout);
    view_area->setSaveLayout(layout);
#ifdef QT_DEBUG
    let reloadAction{ new QAction{"Reload Shader"} };
    ui->menuBar->addAction(reloadAction);
    connect(reloadAction, &QAction::triggered, view_area, &ViewArea::reloadShader);
#endif
    connect(ui->actionQuit,    &QAction::triggered, this, &QMainWindow::close);
    connect(ui->actionLoadDat, &QAction::triggered, this, &MainApp::loadDat);
    connect(this, &MainApp::datLoaded, &*volTex, &VolumeTexture::overrideVolume);
    connect(this, &MainApp::closeRequest, &*volTex, &VolumeTexture::deleteTexture);
    setCentralWidget(centerWidget);
}

MainApp::~MainApp() {
    delete ui;
}

fn MainApp::loadDat() -> void {
    auto vol{ read_volume_dat_with_dialog(this) };
    if (vol.has_value()) {
        if (*vol) {
            emit datLoaded(MoveCell{std::move(**vol)});
        }
    } else {
        switch (vol.error()) {
            case ReadVolumeDatError::FILE_NOT_FOUND:
                qWarning() << "File not found";
                break;
            case ReadVolumeDatError::ERROR_READING_FILE:
                qWarning() << "error reading file";
                break;
            case ReadVolumeDatError::FILE_TOO_BIG:
                qWarning() << "file too big";
                break;
        }
    }
}

fn MainApp::closeEvent(QCloseEvent* event) -> void {
    emit closeRequest();
}

