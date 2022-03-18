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

