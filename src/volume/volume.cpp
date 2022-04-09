//
// Created by janek on 04.02.22.
//

#include "volume.h"

Volume::Volume(QList<u16>&& data, u16 width, u16 height, u16 depth, f32 spacingX, f32 spacingY, f32 spacingZ) :
    data{std::move(data)},
    width{width},
    height{height},
    depth{depth},
    spacing_x{spacingX},
    spacing_y{spacingY},
    spacing_z{spacingZ}
{
}

f32 Volume::operator[](VolumeIdx idx) const {
    let index{ idx.x + idx.y*width + idx.z*width*height };
    return static_cast<f32>(data[index]) / std::numeric_limits<u16>::max();
}

