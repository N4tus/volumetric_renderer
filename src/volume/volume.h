//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_VOLUME_H
#define VIS_PROJECT_VOLUME_H

#include <QList>

#include "../oxidize.h"

struct Volume {
    Volume(const Volume& volume) = delete;
    Volume(Volume& volume) = delete;
    Volume(Volume&& volume) = default;
    Volume(QList<u16>&& data, u16 width, u16 height, u16 depth);
    Volume& operator=(const Volume& volume) = delete;
    Volume& operator=(Volume& volume) = delete;
    Volume& operator=(Volume&& volume) = default;

    u16 width{0}, height{0}, depth{0};
    QList<u16> data;
};

#endif //VIS_PROJECT_VOLUME_H
