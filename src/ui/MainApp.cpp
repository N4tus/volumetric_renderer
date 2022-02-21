#include "MainApp.h"
#include "ui_MainApp.h"
#include "../volume/dat_reader.h"

MainApp::MainApp(QWidget *parent) :
        QMainWindow{parent},
        ui{new Ui::MainApp},
        view_area{}
{
    ui->setupUi(this);
#ifdef QT_DEBUG
    let reloadAction{ new QAction{"Reload Shader"} };
    ui->menuBar->addAction(reloadAction);
    connect(reloadAction, &QAction::triggered, &view_area, &ViewArea::reloadShader);
#endif
    connect(ui->actionQuit, &QAction::triggered, this, &QMainWindow::close);
    connect(ui->actionLoadDat, &QAction::triggered, this, &MainApp::load_dat);
    connect(this, &MainApp::dat_loaded, &*view_area.volumeTexture(), &VolumeTexture::overrideVolume);
    setCentralWidget(&view_area);
}

MainApp::~MainApp() {
    delete ui;
}

fn MainApp::load_dat() -> void {
    auto vol{ read_volume_dat_with_dialog(this) };
    std::visit(overloaded{
        [this](Option<Volume>& volume) {
            if (volume){
                emit dat_loaded(MoveCell{std::move(*volume)});
            }
        },
        [](const ReadVolumeDatError& err) {
            switch (err) {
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
    }, vol);
}

fn MainApp::closeEvent(QCloseEvent* event) -> void {
    view_area.volumeTexture()->deleteTexture();
}

