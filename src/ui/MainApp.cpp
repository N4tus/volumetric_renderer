#include <QVBoxLayout>
#include "MainApp.h"
#include "ui_MainApp.h"
#include "../volume/dat_reader.h"
#include "SideCard.h"

MainApp::MainApp(QWidget *parent) :
        QMainWindow{parent},
        ui{new Ui::MainApp}
{
    ui->setupUi(this);
    let volTex{     std::make_shared<VolumeTexture>() };
    let shaderEnv{  std::make_shared<ShaderEnvironment>() };
    let geoEnv{  std::make_shared<GeometryEnvironment>() };
    let dispatcher{ std::make_shared<UpdateDispatcher>(geoEnv, volTex, shaderEnv) };
    let properties{ std::make_shared<SharedProperties>() };
    let cameraLinkToken{ properties->requestToken(PropertyLinkType::CAMERA_POS) };
    view_area = new ViewArea{ dispatcher, properties, cameraLinkToken };
    let layout{ new QVBoxLayout{} };
    layout->setSpacing(0);
    layout->addWidget(view_area);
    layout->setContentsMargins(0, 0, 0, 0);

    view_area->setSaveLayout(layout);
#ifdef QT_DEBUG
    let reloadAction{ new QAction{"Reload Shader"} };
    ui->menuBar->addAction(reloadAction);
    connect(reloadAction, &QAction::triggered, &*shaderEnv, &ShaderEnvironment::reload);
#endif
    connect(ui->actionQuit,    &QAction::triggered, this, &QMainWindow::close);
    connect(ui->actionLoadDat, &QAction::triggered, this, &MainApp::loadDat);
    connect(this, &MainApp::datLoaded, &*volTex, &VolumeTexture::overrideVolume);
    connect(this, &MainApp::closeRequest, &*volTex, &VolumeTexture::deleteTexture);

    let sideCardWidget{ new SideCard{geoEnv, shaderEnv, volTex} };

    let areaWidget{ new QWidget{} };
    areaWidget->setLayout(layout);

    let mainLayout{ new QSplitter{} };
    mainLayout->setHandleWidth(10);
    mainLayout->addWidget(areaWidget);
    mainLayout->addWidget(sideCardWidget);
    mainLayout->setAutoFillBackground(true);
    QPalette p{};
    p.setColor(QPalette::Window, QColor{170, 127, 170});
    mainLayout->setPalette(p);

    setCentralWidget(mainLayout);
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

