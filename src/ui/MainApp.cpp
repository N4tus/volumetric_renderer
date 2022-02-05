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
    if (std::holds_alternative<Option<Volume>>(vol)) {
        auto volume{ std::move(std::get<Option<Volume>>(vol)) };
        if (volume.has_value()){
            this->vol_wid.setVolume(std::move(volume.value()));
        }
    } else if (std::holds_alternative<ReadVolumeDatError>(vol)) {
        let& err{ std::get<ReadVolumeDatError>(vol) };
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
}

