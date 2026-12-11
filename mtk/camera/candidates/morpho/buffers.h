#pragma once
#include "abi.h"
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <memory>
namespace nikel_morpho {
struct Free { void operator()(void* p) const { free(p); } };
using Buffer = std::unique_ptr<void, Free>;
inline bool imageBytes(int width, int height, size_t& y, size_t& total) {
    if (width <= 0 || height <= 0 || (width & 1) || (height & 1)) return false;
    uint64_t area = uint64_t(width) * uint64_t(height);
    // Stock multiplies dimensions as signed int. Stay inside that domain.
    if (area > uint64_t(INT_MAX) / 3 * 2) return false;
    y = size_t(area);
    total = y + y / 2;
    return true;
}
inline morpho_ImageData image(int w,int h,void* y,void* uv) {
    morpho_ImageData result = {}; result.width=w; result.height=h;
    result.dat.semi_planar.y=y; result.dat.semi_planar.uv=uv; return result;
}
}
