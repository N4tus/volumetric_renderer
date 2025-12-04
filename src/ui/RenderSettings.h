//
// Created by janek on 06.05.22.
//

#ifndef VIS_PROJECT_RENDERSETTINGS_H
#define VIS_PROJECT_RENDERSETTINGS_H

#include <QWidget>
#include <QString>
#include <QVector3D>
#include "render_settings_event.h"
#include "../volume/RendererIndex.h"
#include "../oxidize.h"

QT_BEGIN_NAMESPACE
namespace Ui { class RenderSettings; }
QT_END_NAMESPACE

class RenderSettings : public QWidget {
Q_OBJECT

public:
    explicit RenderSettings(QWidget* parent = nullptr);

    ~RenderSettings() override;

public slots:
    auto showVolumeInfo(QString name, u32 x, u32 y, u32 z) -> void;
    auto updateSettings(RendererIndex idx, SettingsUpdateSignal sig) -> void;

signals:
    auto updateQuality(RendererIndex idx, GeneralData event) -> void;
    auto updateXray(RendererIndex idx, XRayData event) -> void;
    auto updateVolume(RendererIndex idx, VolumeData event) -> void;
    auto updateSlice(RendererIndex idx, SliceData event) -> void;
    auto updateLight(RendererIndex idx, LightData event) -> void;

private slots:
    auto qualityUIUpdate() -> void;
    auto xRayUIUpdate() -> void;
    auto volumeUIUpdate() -> void;
    auto sliceUIUpdate() -> void;
    auto lightUIUpdate() -> void;

private:
    auto enableAll(bool enabled) -> void;

private:
    Ui::RenderSettings* ui;

    RendererIndex r_idx;
};



#endif //VIS_PROJECT_RENDERSETTINGS_H
