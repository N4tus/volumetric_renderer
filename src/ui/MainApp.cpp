#include "MainApp.h"
#include "ui_MainApp.h"


MainApp::MainApp(QWidget *parent) :
        QMainWindow{parent}, ui{new Ui::MainApp} {
    ui->setupUi(this);
    connect(ui->actionQuit, &QAction::triggered, this, &QMainWindow::close);
}

MainApp::~MainApp() {
    delete ui;
}

