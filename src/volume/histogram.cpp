//
// Created by janek on 08.03.22.
//

#include <range/v3/view/zip.hpp>
#include "histogram.h"

fn generateHistogram(const Volume& volTex) -> Histogram {
    auto his{ std::array<u32, HISTOGRAM_SIZE>() };

    for(let d : volTex.data) {
        his[d / 16] += 1;
    }
    assert(std::accumulate(his.begin(), his.end(), 0u) == volTex.data.size());
    let max{ static_cast<f32>(*std::max_element(his.begin(), his.end())) };


    auto his2{ std::make_shared<std::array<f32, HISTOGRAM_SIZE>>() };
    for(i32 i{ 0 }; i < HISTOGRAM_SIZE; ++i) {
        (*his2)[i] = static_cast<f32>(his[i]) / max;
    }
    return his2;
}
