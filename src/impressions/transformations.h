#pragma once

#include "axioms.h"

namespace cosmology {
Point toroidalize(Point origin) {
    auto theta = origin.y;
    auto circumference = scflt(OBSERVATION_HEIGHT);
    Point cardinal{
        cyclic_embind_flt(0, origin.x, scflt(OBSERVATION_WIDTH)),
        scflt(circumference / 2 * std::cos(M_PI * theta / circumference + M_PI) + circumference / 2)
    };
    return cardinal;
}

Point ovufy(Point origin) {
    auto phi = origin.x;
    auto theta = origin.y;
    auto breadth = scflt(OBSERVATION_WIDTH);
    auto depth = scflt(OBSERVATION_HEIGHT);
    Point cardinal{
        scflt(breadth / 2 * std::cos(M_PI * phi / breadth + M_PI) + breadth / 2),
        scflt(depth / 2 * std::cos(M_PI * theta / depth + M_PI) + depth / 2)
    };
    return cardinal;
}

Point ovufy(Point origin, float breadth, float depth) {
    auto phi = origin.x;
    auto theta = origin.y;
    Point cardinal{
        scflt(breadth / 2 * std::cos(M_PI * phi / breadth + M_PI) + breadth / 2),
        scflt(depth / 2 * std::cos(M_PI * theta / depth + M_PI) + depth / 2)
    };
    return cardinal;
}
}
