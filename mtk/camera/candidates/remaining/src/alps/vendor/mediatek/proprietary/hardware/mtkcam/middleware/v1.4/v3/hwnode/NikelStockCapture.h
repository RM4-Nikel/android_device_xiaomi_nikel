#pragma once
#include <stdint.h>
#include <string.h>
namespace nikel {
// Nikel stock 3A callback supplies only the capture-type word, not the
// ALPS CapParam_T exposure/IMetadata extension. Do not read beyond 4 bytes.
inline uint32_t stockCaptureType(void const* payload) {
    uint32_t value;
    memcpy(&value, payload, sizeof(value));
    return value;
}
}
