//
// Created by janek on 24.02.22.
//

#ifndef VIS_PROJECT_RENDERERINDEX_H
#define VIS_PROJECT_RENDERERINDEX_H

#include <QDebug>
#include "../oxidize.h"

struct TransFnIndex {
    TransFnIndex();
    TransFnIndex(const TransFnIndex& other) = default;
    TransFnIndex& operator=(const TransFnIndex& other) = default;

    bool operator==(const TransFnIndex& other) const = default;
    bool operator!=(const TransFnIndex& other) const = default;

    friend QDebug operator<<(QDebug debug, const TransFnIndex& tIdx);
private:
    TransFnIndex(u8 index, u8 generation);
    u8 index;
    u8 generation;

    friend class DataRendererStore;
};

struct RendererIndex {
    RendererIndex();
    RendererIndex(const RendererIndex& other) = default;
    RendererIndex& operator=(const RendererIndex& other) = default;

    bool operator==(const RendererIndex& other) const = default;
    bool operator!=(const RendererIndex& other) const = default;

    friend QDebug operator<<(QDebug debug, const RendererIndex& rIdx);
private:
    RendererIndex(u8 index, u8 generation);
    u8 index;
    u8 generation;

    friend class DataRendererStore;
};

QDebug operator<<(QDebug debug, const RendererIndex& rIdx);
QDebug operator<<(QDebug debug, const TransFnIndex& tIdx);

#endif //VIS_PROJECT_RENDERERINDEX_H
