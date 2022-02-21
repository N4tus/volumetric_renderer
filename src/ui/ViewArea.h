//
// Created by janek on 12.02.22.
//

#ifndef VIS_PROJECT_VIEWAREA_H
#define VIS_PROJECT_VIEWAREA_H

#include <QWidget>

#include "InstanceSplitter.h"
#include "../volume/VolumeTexture.h"
#include "../oxidize.h"

class VolumeWidget;
class ViewArea;

class VolumeElement : public InstanceElement {
    Q_OBJECT
public:
    explicit VolumeElement(std::shared_ptr<VolumeTexture> volTex, ViewArea* area, QWidget* parent);

signals:
    fn reloadShader() -> void;

protected:
    fn instantiate() -> void override;

private:
    std::shared_ptr<VolumeTexture> vol_tex;
    ViewArea* area;
};

class VerticalArea : public InstanceSplitter {
    Q_OBJECT
public:
    explicit VerticalArea(std::shared_ptr<VolumeTexture> volTex, ViewArea* area, QWidget* parent = nullptr);

protected:
    fn newElement() -> InstanceElement* override;

private:
    std::shared_ptr<VolumeTexture> vol_tex;
    ViewArea* area;
};

class VerticalElement : public InstanceElement {
    Q_OBJECT
public:
    explicit VerticalElement(std::shared_ptr<VolumeTexture> volTex, ViewArea* area);
    ~VerticalElement() override;

protected:
    fn instantiate() -> void override;

private:
    std::shared_ptr<VolumeTexture> vol_tex;
    ViewArea* area;
};

class ViewArea : public InstanceSplitter {
Q_OBJECT
public:
    explicit ViewArea(QWidget *parent = nullptr);

    inline fn volumeTexture() -> std::shared_ptr<VolumeTexture> {
        return this->vol_tex;
    }

public slots:
    fn addSingleElement() -> void;
    fn addVolumeWidget(VolumeWidget* volWidget) -> void;
    fn removeVolumeWidget(VolumeWidget* volWidget) -> void;
    fn reloadShader() -> void;

protected:
    fn newElement() -> InstanceElement* override;

private:
    std::shared_ptr<VolumeTexture> vol_tex;
    QList<VolumeWidget*> vol_widgets;
};


#endif //VIS_PROJECT_VIEWAREA_H
