#pragma once
#include <stdint.h>
namespace nikel {
struct HhtPolicy {
    int32_t lastBv;
    uint32_t sameBvCount;
    bool moving;
    HhtPolicy() : lastBv(0), sameBvCount(0), moving(false) {}
    void update(int32_t bv) {
        if (bv != lastBv) { moving = true; sameBvCount = 0; }
        else { ++sameBvCount; moving = sameBvCount <= 7; }
        lastBv = bv;
    }
    uint32_t query(int32_t antiMotion) const {
        return ((static_cast<uint32_t>(lastBv) + 50u) << 8) |
               ((!antiMotion && !moving) ? 3u : 1u);
    }
};
}
