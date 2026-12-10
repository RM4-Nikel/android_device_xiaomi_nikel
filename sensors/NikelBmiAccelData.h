#pragma once
// BMI160 ACC_RANGE register values; full-scale signed 16-bit samples.
static inline float nikel_bmi_accel_scale(int range) {
    switch (range) {
    case 3: return 9.80665f / 16384.0f;
    case 5: return 9.80665f / 8192.0f;
    case 8: return 9.80665f / 4096.0f;
    case 12: return 9.80665f / 2048.0f;
    default: return 0.0f;
    }
}
// Native BMI160 stream -> Android display coordinates on stock Nikel.
// Measured upright portrait: native -Y; right edge down: native +X.
// The MTK direction index alone does not describe this native stream ABI.
static inline void nikel_bmi_accel_map(const int raw[3], float scale, float out[3]) {
    out[0] = -raw[0] * scale;
    out[1] = -raw[1] * scale;
    out[2] = raw[2] * scale;
}

// Custom source kernel exposes die-frame register samples. Two measured poses:
// upright speaker-up -> raw -X; right edge down -> raw -Y. Screen-up -> +Z.
// Proper 90-degree rotation, shared by acceleration and angular velocity.
static inline void nikel_bmi_register_map(const int raw[3], float scale, float out[3]) {
    out[0] = raw[1] * scale;
    out[1] = -raw[0] * scale;
    out[2] = raw[2] * scale;
}
