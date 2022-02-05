#include "MainApp.h"
#include "ui_MainApp.h"
#include "../volume/dat_reader.h"


MainApp::MainApp(QWidget *parent) :
        QMainWindow{parent},
        ui{new Ui::MainApp},
        vol_wid{GeometryBuffer{CUBE_VERTEX_DATA, CUBE_INDEX_DATA} }
{
    ui->setupUi(this);
    connect(ui->actionQuit, &QAction::triggered, this, &QMainWindow::close);
    connect(ui->actionLoadDat, &QAction::triggered, this, &MainApp::load_dat);
    setCentralWidget(&vol_wid);
}

MainApp::~MainApp() {
    delete ui;
}

fn MainApp::load_dat() -> void {
    auto vol{ read_volume_dat_with_dialog(this) };
    std::visit(overloaded{
        [this](Option<Volume>& volume) {
            if (volume.has_value()){
                vol_wid.setVolume(std::move(volume.value()));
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

