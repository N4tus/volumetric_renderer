//
// Created by janek on 04.02.22.
//

#ifndef VIS_PROJECT_VOLUME_H
#define VIS_PROJECT_VOLUME_H

#include <QList>

#include "../oxidize.h"

struct VolumeIdx{
    i32 x;
    i32 y;
    i32 z;
};

struct Volume {
    Volume(QList<u16>&& data, u16 width, u16 height, u16 depth, f32 spacingX, f32 spacingY, f32 spacingZ);

    NO_COPY(Volume);
    Volume(Volume&& volume) = default;
    Volume& operator=(Volume&& volume) = default;

    f32 operator[](VolumeIdx idx) const;

    u16 width{0}, height{0}, depth{0};
    f32 spacing_x{1.0}, spacing_y{1.0}, spacing_z{1.0};
    QList<u16> data;
};

#endif //VIS_PROJECT_VOLUME_H
