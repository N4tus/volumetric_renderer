//
// Created by janek on 25.02.22.
//

#ifndef VIS_PROJECT_PROPERTY_LINK_H
#define VIS_PROJECT_PROPERTY_LINK_H

#include <memory>

#include <QMatrix4x4>

#include "../oxidize.h"

enum class PropertyLinkType {
    CAMERA_POS = 0,
};

template<typename T>
concept Property = std::is_default_constructible_v<T>;

struct CameraPosition {
    inline CameraPosition() : data{ std::make_shared<QMatrix4x4>([](){
        QMatrix4x4 mat{};
        mat.setToIdentity();
        mat.translate(0.0, 0.0, -2.0f*std::sqrt(3.0f));
        return mat;
    }()) } { };

    inline explicit CameraPosition(QMatrix4x4 matrix) : data{ std::make_shared<QMatrix4x4>(matrix) } {};
    std::shared_ptr<QMatrix4x4> data;
};

using LinkProperty = std::variant<CameraPosition>;


#endif //VIS_PROJECT_PROPERTY_LINK_H
