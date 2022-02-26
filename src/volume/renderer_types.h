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

#ifdef Q_TEST
struct EmptyRenderer {};
using Renderer = std::variant<VolumeRenderer, XRayRenderer, SliceRenderer, ContourRenderer, EmptyRenderer>;
#else
using Renderer = std::variant<VolumeRenderer, XRayRenderer, SliceRenderer, ContourRenderer>;
#endif


#endif //VIS_PROJECT_RENDERER_TYPES_H
