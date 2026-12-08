#pragma once
#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <string>
#include <vector>

struct NikelBmiFrame {
    int16_t accel[3];
    int16_t gyro[3];
    int64_t intervalNs;
};

// Interoperability parser for the Bosch text ring ABI, not hardware FIFO bytes.
// Fail the entire chunk on malformed/ambiguous/truncated records.
static inline bool nikel_parse_bmi_ring(const char* data, size_t size,
        std::vector<NikelBmiFrame>* frames) {
    frames->clear();
    if (size > 4096) return false;
    std::string text(data, size);
    if (text.find('\0') != std::string::npos) return false;
    const char* p = text.c_str();
    while (*p) {
        while (isspace(static_cast<unsigned char>(*p))) ++p;
        if (!*p) break;
        NikelBmiFrame frame = {};
        for (int field=0; field<7; ++field) {
            if (!*p) { frames->clear(); return false; }
            errno = 0;
            char* end = NULL;
            long long value = strtoll(p, &end, 10);
            if (end == p || errno == ERANGE ||
                    (*end && !isspace(static_cast<unsigned char>(*end)))) {
                frames->clear(); return false;
            }
            if (field < 6) {
                if (value < -32768 || value > 32767) { frames->clear(); return false; }
                if (field < 3) frame.accel[field] = static_cast<int16_t>(value);
                else frame.gyro[field-3] = static_cast<int16_t>(value);
            } else {
                // Reject invalid intervals; never replace them with a constant.
                if (value < 100000 || value > 1000000000LL) { frames->clear(); return false; }
                frame.intervalNs = value;
            }
            p = end;
            while (isspace(static_cast<unsigned char>(*p))) ++p;
        }
        if (frames->size() == 128) { frames->clear(); return false; }
        frames->push_back(frame);
    }
    return true;
}

// Select existing samples against a stable phase grid; do not accumulate jitter.
static inline bool nikel_bmi_report_due(int64_t timestamp, int64_t period,
        int64_t* next) {
    if (timestamp <= 0 || period <= 0 || (*next && timestamp < *next)) return false;
    int64_t phase = *next ? (timestamp - *next) % period : 0;
    if (period - phase > LLONG_MAX - timestamp) *next = LLONG_MAX;
    else *next = timestamp + period - phase;
    return true;
}
