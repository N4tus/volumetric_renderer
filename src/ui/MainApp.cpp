#include "MainApp.h"
#include "ui_MainApp.h"
#include "../volume/dat_reader.h"


MainApp::MainApp(QWidget *parent) :
        QMainWindow{parent}, ui{new Ui::MainApp} {
    ui->setupUi(this);
    connect(ui->actionQuit, &QAction::triggered, this, &QMainWindow::close);
    connect(ui->actionLoadDat, &QAction::triggered, this, &MainApp::load_dat);
}

MainApp::~MainApp() {
    delete ui;
}

fn MainApp::load_dat() -> void {
    let vol{ read_volume_dat_with_dialog(this) };
    std::visit(overloaded{
        [](const Option<Volume>& vol) {
            if (vol.has_value()) {
                let& v{ vol.value() };
                qDebug() << "width:" << v.width << "height:" << v.height << "depth:" << v.depth;
            } else {
                qDebug() << "no file selected";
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
        },
    }, vol);
}

