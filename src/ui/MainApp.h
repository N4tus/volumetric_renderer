//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_MAINAPP_H
#define VIS_PROJECT_MAINAPP_H

#include <QMainWindow>
#include "VolumeWidget.h"
#include "ViewArea.h"

#include "../util/MoveCell.h"
#include "../oxidize.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainApp; }
QT_END_NAMESPACE

class MainApp : public QMainWindow {
Q_OBJECT

public:
    explicit MainApp(QWidget *parent = nullptr);

    ~MainApp() override;

    fn closeEvent(QCloseEvent* event) -> void override;

public slots:
    fn load_dat() -> void;

signals:
    fn dat_loaded(MoveCell<Volume> volume) -> void;

private:
    ViewArea view_area;
    Ui::MainApp *ui;
};


#endif //VIS_PROJECT_MAINAPP_H
