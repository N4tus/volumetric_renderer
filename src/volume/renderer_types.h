//
// Created by janek on 18.02.22.
//

#ifndef VIS_PROJECT_RENDERER_TYPES_H
#define VIS_PROJECT_RENDERER_TYPES_H
#include <variant>

struct VolumeRenderer {};
struct XRayRenderer {};
struct SliceRenderer {};
struct ContourRenderer {};

using Renderer = std::variant<VolumeRenderer, XRayRenderer, SliceRenderer, ContourRenderer>;

#endif //VIS_PROJECT_RENDERER_TYPES_H
