//
// Created by janek on 14.04.22.
//

#ifndef VIS_PROJECT_VOLUMEHEADER_H
#define VIS_PROJECT_VOLUMEHEADER_H

#include <QWidget>
#include <QButtonGroup>

#include "../oxidize.h"

QT_BEGIN_NAMESPACE
namespace Ui { class VolumeHeader; }
QT_END_NAMESPACE

class VolumeHeader : public QWidget {
Q_OBJECT

public:
    explicit VolumeHeader(QButtonGroup* transferFunctionGroup, QWidget *parent = nullptr);

    ~VolumeHeader() override;

signals:
    fn transferFunctionSelected() -> void;
    fn transferFunctionDeselected() -> void;
    fn removeVolumeWidget() -> void;

private slots:
    fn transferFunctionToggled(bool checked) -> void;

private:
    Ui::VolumeHeader *ui;
};


#endif //VIS_PROJECT_VOLUMEHEADER_H
