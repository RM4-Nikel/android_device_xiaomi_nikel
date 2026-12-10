#pragma once
#include <stdint.h>
// Recovered C call shapes. Buffers are contiguous, tightly packed YUV420 SP.
extern "C" int HDR_Function(int count, uint8_t* first, uint8_t* second,
                             uint8_t* third, int height, int width);
// The first six pointers are separate Y/UV planes. The two tuning inputs are
// kept numeric: their complete camera-side semantics remain unverified.
extern "C" int PhotoSolid_Function(uint8_t* y0, uint8_t* uv0,
    uint8_t* y1, uint8_t* uv1, uint8_t* y2, uint8_t* uv2,
    int width, int height, int nr, int tuningLevel, int count, int cores, int profile);
