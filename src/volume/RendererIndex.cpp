//
// Created by janek on 24.02.22.
//

#include "RendererIndex.h"

RendererIndex::RendererIndex(u8 index, u8 generation): index{index}, generation{generation} {

}

RendererIndex::RendererIndex(): index{7}, generation{255} {

}

TransFnIndex::TransFnIndex(): index{255}, generation{255} {

}

TransFnIndex::TransFnIndex(u8 index, u8 generation) : index{index}, generation{generation}{

}

