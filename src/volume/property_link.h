//
// Created by janek on 25.02.22.
//

#ifndef VIS_PROJECT_PROPERTY_LINK_H
#define VIS_PROJECT_PROPERTY_LINK_H

#include <memory>

#include <QMatrix4x4>
#include <QDebug>

#include "RendererIndex.h"
#include "property_link_count.h"
#include "../oxidize.h"

enum class PropertyLinkType {
    CAMERA_POS = 0,
    TRANSFER_FUNCTION = 1,
};

inline QDebug& operator<<(QDebug& debug, const PropertyLinkType& type) {
    QDebugStateSaver saver{debug};
    static_assert(PROPERTY_LINK_COUNT == 2, "switch-case is missing other cases");
    switch (type) {
        case PropertyLinkType::CAMERA_POS:
            debug.nospace() << "CAMERA_POS";
            break;
        case PropertyLinkType::TRANSFER_FUNCTION:
            debug.nospace() << "TRANSFER_FUNCTION";
            break;
    }
    return debug;
}

template<typename T>
concept Property = std::is_default_constructible_v<T>;

struct CameraPosition {
    inline CameraPosition() : data{ [](){
        QMatrix4x4 mat{};
        mat.setToIdentity();
        mat.translate(0.0, 0.0, -2.0f*std::sqrt(3.0f));
        return mat;
    }() } { };

    inline explicit CameraPosition(QMatrix4x4 matrix) : data{ matrix } {};
    QMatrix4x4 data;
};

struct TransFn {
    inline TransFn() : transfer_fn_idx{} {};

    explicit inline TransFn(TransFnIndex transferFnIdx) : transfer_fn_idx{transferFnIdx} {}

    TransFnIndex transfer_fn_idx;
};

using CameraPositionProperty = std::shared_ptr<CameraPosition>;
using TransFnProperty = std::shared_ptr<TransFn>;

using LinkProperty = std::variant<CameraPositionProperty, TransFnProperty>;


#endif //VIS_PROJECT_PROPERTY_LINK_H
