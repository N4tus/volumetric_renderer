//
// Created by janek on 04.02.22.
//

#include "volume.h"

Volume::Volume(QList<u16>&& data, u16 width, u16 height, u16 depth) :
    data{std::move(data)},
    width{width},
    height{height},
    depth{depth}
{
}

