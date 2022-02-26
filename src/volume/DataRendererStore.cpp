//
// Created by janek on 22.02.22.
//

#include "DataRendererStore.h"

DataRendererStore::DataRendererStore(std::shared_ptr<VolumeTexture> volTex) :
    r0{volTex, GeometryBuffer{CUBE_VERTEX_DATA, CUBE_INDEX_DATA}},
    r1{volTex, GeometryBuffer{CUBE_VERTEX_DATA, CUBE_INDEX_DATA}},
    r2{volTex, GeometryBuffer{CUBE_VERTEX_DATA, CUBE_INDEX_DATA}},
    r3{volTex, GeometryBuffer{CUBE_VERTEX_DATA, CUBE_INDEX_DATA}},
    r4{volTex, GeometryBuffer{CUBE_VERTEX_DATA, CUBE_INDEX_DATA}},
    r5{std::move(volTex), GeometryBuffer{CUBE_VERTEX_DATA, CUBE_INDEX_DATA}},
    g0{0},
    g1{0},
    g2{0},
    g3{0},
    g4{0},
    g5{0},
    free{ ALL }
{

}


fn DataRendererStore::requestNew(VolumeWidget* volWidget) -> Option<RendererIndex> {
    if (let freeIdx{ findFree() }; freeIdx){
        RendererIndex newIdx { *freeIdx, getGenerationByIdx(*freeIdx) };
        getRendererByIdx(*freeIdx)->init(volWidget);
        free &= ~getFreeByIdx(*freeIdx);
        return newIdx;
    } else {
        return None;
    }
}

fn DataRendererStore::get(RendererIndex idx) -> DataRenderer* {
    if (getGenerationByIdx(idx.index) == idx.generation){
        return getRendererByIdx(idx.index);
    }
    return nullptr;
}

fn DataRendererStore::get(RendererIndex idx) const -> const DataRenderer* {
    if (getGenerationByIdx(idx.index) == idx.generation){
        return getRendererByIdx(idx.index);
    }
    return nullptr;
}

fn DataRendererStore::operator[](RendererIndex idx) -> DataRenderer* {
    if (getGenerationByIdx(idx.index) == idx.generation){
        return getRendererByIdx(idx.index);
    }
    return nullptr;
}

fn DataRendererStore::operator[](RendererIndex idx) const -> const DataRenderer* {
    if (getGenerationByIdx(idx.index) == idx.generation){
        return getRendererByIdx(idx.index);
    }
    return nullptr;
}

fn DataRendererStore::findFree() const -> Option<u8> {
    if (free & F0) {
        return 0;
    }
    if (free & F1) {
        return 1;
    }
    if (free & F2) {
        return 2;
    }
    if (free & F3) {
        return 3;
    }
    if (free & F4) {
        return 4;
    }
    if (free & F5) {
        return 5;
    }
    return None;
}

fn DataRendererStore::getRendererByIdx(u8 idx) -> DataRenderer* {
    switch(idx) {
        case 0:
            return &r0;
        case 1:
            return &r1;
        case 2:
            return &r2;
        case 3:
            return &r3;
        case 4:
            return &r4;
        case 5:
            return &r5;
        default:
            qFatal("request for DataRenderer with out of bounds index: %d", idx);
    }
}

fn DataRendererStore::getRendererByIdx(u8 idx) const -> const DataRenderer* {
    switch(idx) {
        case 0:
            return &r0;
        case 1:
            return &r1;
        case 2:
            return &r2;
        case 3:
            return &r3;
        case 4:
            return &r4;
        case 5:
            return &r5;
        default:
            qFatal("request for DataRenderer with out of bounds index: %d", idx);
    }
}

fn DataRendererStore::getGenerationByIdx(u8 idx) const -> u8 {
    switch(idx) {
        case 0:
            return g0;
        case 1:
            return g1;
        case 2:
            return g2;
        case 3:
            return g3;
        case 4:
            return g4;
        case 5:
            return g5;
        default:
            qFatal("request for generation with out of bounds index: %d", idx);
    }
}

fn DataRendererStore::getFreeByIdx(u8 idx) const -> u8 {
    switch(idx) {
        case 0:
            return F0;
        case 1:
            return F1;
        case 2:
            return F2;
        case 3:
            return F3;
        case 4:
            return F4;
        case 5:
            return F5;
        default:
            qFatal("request for free with out of bounds index: %d", idx);
    }
}

fn DataRendererStore::remove(RendererIndex idx) -> bool {
    switch (idx.index) {
        case 0:
            if (g0 == idx.generation) {
				g0++;
                free |= F0;
                return true;
			}
            break;
        case 1:
            if (g1 == idx.generation) {
				g1++;
                free |= F1;
                return true;
			}
            break;
        case 2:
            if (g2 == idx.generation) {
				g2++;
                free |= F2;
                return true;
			}
            break;
        case 3:
            if (g3 == idx.generation) {
				g3++;
                free |= F3;
                return true;
			}
            break;
        case 4:
            if (g4 == idx.generation) {
				g4++;
                free |= F4;
                return true;
			}
            break;
        case 5:
            if (g5 == idx.generation) {
				g5++;
                free |= F5;
                return true;
			}
            break;
        default:
            qFatal("request for generation with out of bounds index: %d", idx.index);
    }
    return false;
}

fn DataRendererStore::begin() -> DataRendererStore::DataRendererStoreIter {
    return DataRendererStore::DataRendererStoreIter(this, 0);
}

fn DataRendererStore::end() -> DataRendererStore::DataRendererStoreIter {
    return DataRendererStore::DataRendererStoreIter(this, 6);
}

DataRendererStore::DataRendererStoreIter::DataRendererStoreIter(DataRendererStore* store, u8 idx) : store{store}, idx{idx} {

}

DataRendererStore::DataRendererStoreIter& DataRendererStore::DataRendererStoreIter::operator++() {
    idx++;
    return *this;
}

DataRenderer* DataRendererStore::DataRendererStoreIter::operator*() {
    return store->getRendererByIdx(idx);
}

bool DataRendererStore::DataRendererStoreIter::operator==(const DataRendererStore::DataRendererStoreIter& other) const {
    return store == other.store && idx == other.idx;
}

bool DataRendererStore::DataRendererStoreIter::operator!=(const DataRendererStore::DataRendererStoreIter& other) const {
    return store != other.store || idx != other.idx;
}
