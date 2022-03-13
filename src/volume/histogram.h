//
// Created by janek on 08.03.22.
//

#ifndef VIS_PROJECT_HISTOGRAM_H
#define VIS_PROJECT_HISTOGRAM_H

#include <memory>
#include <array>
#include <QOpenGLTexture>

#include "volume.h"
#include "../oxidize.h"

constexpr static usize HISTOGRAM_SIZE = 4096;
using Histogram = std::shared_ptr<std::array<f32, HISTOGRAM_SIZE>>;

fn generateHistogram(const Volume& volTex) -> Histogram;

#endif //VIS_PROJECT_HISTOGRAM_H
