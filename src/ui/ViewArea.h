//
// Created by janek on 12.02.22.
//

#ifndef VIS_PROJECT_VIEWAREA_H
#define VIS_PROJECT_VIEWAREA_H

#include <QWidget>
#include <QVBoxLayout>

#include "InstanceSplitter.h"
#include "../volume/VolumeTexture.h"
#include "../volume/UpdateDispatcher.h"
#include "../volume/SharedProperties.h"
#include "../oxidize.h"

class VolumeWidget;
class ViewArea;

class VolumeElement : public InstanceElement {
    Q_OBJECT
public:
    explicit VolumeElement(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, ViewArea* area, QWidget* parent);

signals:
    fn reloadShader() -> void;

protected:
    fn instantiate() -> void override;

private:
    std::shared_ptr<UpdateDispatcher> dispatcher;
    std::shared_ptr<SharedProperties> properties;
    LinkToken camera_token;
    ViewArea* area;
};

class VerticalArea : public InstanceSplitter {
    Q_OBJECT
public:
    explicit VerticalArea(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, ViewArea* area, QWidget* parent = nullptr);

protected:
    fn newElement() -> InstanceElement* override;

private:
    std::shared_ptr<UpdateDispatcher> dispatcher;
    std::shared_ptr<SharedProperties> properties;
    LinkToken camera_token;
    ViewArea* area;
};

class VerticalElement : public InstanceElement {
    Q_OBJECT
public:
    explicit VerticalElement(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, ViewArea* area);
    ~VerticalElement() override;

protected:
    fn instantiate() -> void override;

private:
    std::shared_ptr<UpdateDispatcher> dispatcher;
    std::shared_ptr<SharedProperties> properties;
    LinkToken camera_token;
    ViewArea* area;
};

class ViewArea : public InstanceSplitter {
Q_OBJECT
public:
    explicit ViewArea(std::shared_ptr<UpdateDispatcher> dispatcher, std::shared_ptr<SharedProperties> properties, LinkToken cameraToken, QWidget *parent = nullptr);

    fn setInitialWidget(VolumeWidget* widget) -> void;
    fn initialWidget() -> VolumeWidget*;
    fn takeNeedInitialWidget() -> bool;
    fn saveVolumeWidget(VolumeWidget* volWid) -> void;
    fn setSaveLayout(QVBoxLayout* saveLayout) -> void;

public slots:
    fn addSingleElement() -> void;

#ifdef QT_DEBUG
    fn addVolumeWidget(VolumeWidget* volWidget) -> void;
    fn removeVolumeWidget(VolumeWidget* volWidget) -> void;
    fn reloadShader() -> void;
#endif

protected:
    fn newElement() -> InstanceElement* override;

private:
    std::shared_ptr<UpdateDispatcher> dispatcher;
    std::shared_ptr<SharedProperties> properties;
    LinkToken camera_token;
#ifdef QT_DEBUG
    QList<VolumeWidget*> vol_widgets;
#endif
    VolumeWidget* initial_widget;
    bool need_initial_widget;
    QVBoxLayout* save_layout;
};


#endif //VIS_PROJECT_VIEWAREA_H
