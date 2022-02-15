//
// Created by janek on 12.02.22.
//

#ifndef VIS_PROJECT_VIEWAREA_H
#define VIS_PROJECT_VIEWAREA_H

#include <QWidget>

#include "../oxidize.h"
#include "InstanceSplitter.h"

class VolumeElement : public InstanceElement {
    Q_OBJECT
public:
    explicit VolumeElement(QWidget* parent);

protected:
    fn instantiate() -> void override;
};

class VerticalArea : public InstanceSplitter {
    Q_OBJECT
public:
    explicit VerticalArea(QWidget* parent = nullptr);

protected:
    fn newElement() -> InstanceElement* override;
};

class VerticalElement : public InstanceElement {
    Q_OBJECT
public:
    explicit VerticalElement(QWidget* parent = nullptr);

protected:
    fn instantiate() -> void override;
};

class ViewArea : public InstanceSplitter {
Q_OBJECT
public:
    explicit ViewArea(QWidget *parent = nullptr);

public slots:
    fn addSingleElement() -> void;
protected:
    fn newElement() -> InstanceElement* override;
};


#endif //VIS_PROJECT_VIEWAREA_H
