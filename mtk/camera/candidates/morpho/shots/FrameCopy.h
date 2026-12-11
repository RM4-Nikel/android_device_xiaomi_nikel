#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
namespace nikel_morpho {
// Copy only active pixels. Padded source/destination rows remain untouched.
inline bool copyRows(uint8_t* dst, size_t dstBytes, size_t dstStride,
                     const uint8_t* src, size_t srcBytes, size_t srcStride,
                     size_t width, size_t rows) {
    if (!dst || !src || !width || !rows || dstStride < width || srcStride < width) return false;
    if (dstBytes < width || srcBytes < width ||
        rows-1 > (dstBytes-width)/dstStride || rows-1 > (srcBytes-width)/srcStride) return false;
    for (size_t row=0; row<rows; ++row) memcpy(dst+row*dstStride,src+row*srcStride,width);
    return true;
}
}
