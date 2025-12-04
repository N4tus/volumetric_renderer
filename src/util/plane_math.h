//
// Created by janek on 26.04.22.
//

#ifndef VIS_PROJECT_PLANE_MATH_H
#define VIS_PROJECT_PLANE_MATH_H

#include <tuple>
#include <array>

#include <QVector3D>
#include "../oxidize.h"

struct IntersectionPolygon {
    IntersectionPolygon(QVector3D normal, QVector3D center);
    auto as_span() -> std::span<QVector3D>;
    auto as_span() const -> std::span<const QVector3D>;

    auto data() -> void*;
    auto data() const -> const void*;
    auto count() const -> i32;
private:
    std::array<QVector3D, 6> points;
    u8 point_count;
};

auto intersectPlaneWithBox(QVector3D normal, QVector3D center) -> std::pair<std::array<QVector3D, 6>, u8>;

#endif //VIS_PROJECT_PLANE_MATH_H
