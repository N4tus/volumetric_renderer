//
// Created by janek on 14.04.22.
//

#ifndef VIS_PROJECT_VOLUMEHEADER_H
#define VIS_PROJECT_VOLUMEHEADER_H

#include <QWidget>
#include <QButtonGroup>

#include "FlowLayout.h"
#include "LinkTokenWidget.h"
#include "../volume/renderer_types.h"
#include "../oxidize.h"

QT_BEGIN_NAMESPACE
namespace Ui { class VolumeHeader; }
QT_END_NAMESPACE

class VolumeHeader : public QWidget {
Q_OBJECT

public:
    VolumeHeader(std::shared_ptr<ColorStore> colorStore, QButtonGroup* transferFunctionGroup, QWidget *parent = nullptr);

    ~VolumeHeader() override;

    auto hasTransFnSelected() -> bool;

signals:
    auto transferFunctionSelected() -> void;
    auto transferFunctionDeselected() -> void;
    auto removeVolumeWidget() -> void;
    auto linkTokenAdded(LinkToken token) -> void;
    auto linkTokenRemoved(LinkToken token) -> void;
    auto rendererChanges(Renderer renderer) -> void;

protected:
    auto dragEnterEvent(QDragEnterEvent* event) -> void override;
    auto dragMoveEvent(QDragMoveEvent* event) -> void override;
    auto dragLeaveEvent(QDragLeaveEvent* event) -> void override;
    auto dropEvent(QDropEvent* event) -> void override;

private slots:
    auto transferFunctionToggled(bool checked) -> void;
    auto dragStart(LinkTokenWidget* origin) -> void;

private:
    auto checkDropEvent(QDropEvent* event) -> Option<QColor>;

private:
    Ui::VolumeHeader *ui;

    FlowLayout* token_layout;

    std::shared_ptr<ColorStore> color_store;
};



#endif //VIS_PROJECT_VOLUMEHEADER_H
