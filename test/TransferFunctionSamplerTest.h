//
// Created by janek on 20.03.22.
//

#ifndef VIS_PROJECT_TRANSFERFUNCTIONSAMPLERTEST_H
#define VIS_PROJECT_TRANSFERFUNCTIONSAMPLERTEST_H

#include <QObject>
#include "../src/oxidize.h"

class TransferFunctionSamplerTest : public QObject{
    Q_OBJECT
private slots:
    auto sample_empty() -> void;
    auto sample_one_element() -> void;
    auto sample_two_element() -> void;
    auto sample_multiple_element() -> void;

    auto sample_empty_multi_seg() -> void;
    auto sample_one_element_multi_seg() -> void;
    auto sample_two_element_multi_seg() -> void;

    auto sample_multiple_element_multi_seg_overlapping() -> void;
};


#endif //VIS_PROJECT_TRANSFERFUNCTIONSAMPLERTEST_H
