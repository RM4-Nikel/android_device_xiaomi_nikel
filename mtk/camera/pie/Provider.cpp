// SPDX-License-Identifier: Apache-2.0
#define LOG_TAG "NikelCameraProvider"
#include <android/hardware/camera/provider/2.4/ICameraProvider.h>
#include <binder/ProcessState.h>
#include <hidl/LegacySupport.h>

int main() {
    using android::hardware::camera::provider::V2_4::ICameraProvider;
    // MTK's HAL1 sensor listener is a framework SensorManager client.
    // Keep HIDL on hwbinder, and look up sensorservice on system Binder.
    android::ProcessState::initWithDriver("/dev/binder")->startThreadPool();
    return android::hardware::defaultPassthroughServiceImplementation<ICameraProvider>(
            "legacy/0", 6);
}
