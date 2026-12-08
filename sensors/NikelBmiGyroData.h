#pragma once
// BMI160 GYR_RANGE codes 0..4: +/-2000,1000,500,250,125 deg/s.
// Android angular velocity is radians/second, not degrees/second.
static inline float nikel_bmi_gyro_scale(int range) {
    if (range < 0 || range > 4) return 0.0f;
    return (2000.0f / (1 << range)) * (3.14159265358979323846f / 180.0f) / 32768.0f;
}
