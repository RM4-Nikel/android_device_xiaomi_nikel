/*
 * Copyright (C) 2026 The LineageOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "NikelLiveDisplay"
#include <vendor/lineage/livedisplay/2.0/IDisplayColorCalibration.h>
#include <hidl/HidlTransportSupport.h>
#include <android-base/unique_fd.h>
#include <log/log.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <array>
#include <mutex>

namespace {
using android::hardware::hidl_vec;
using android::hardware::Return;
using vendor::lineage::livedisplay::V2_0::IDisplayColorCalibration;

// MT6797 DISP_CCORR_COEF_T, display 0. Unity is 1024 on each diagonal.
struct Ccorr {
    uint32_t id;
    uint32_t coef[3][3];
};
static_assert(sizeof(Ccorr) == 40, "CCORR ABI size");
constexpr int32_t kMin = 8;
constexpr int32_t kMax = 1024;

class Calibration final : public IDisplayColorCalibration {
    std::mutex lock_;
    std::array<int32_t, 3> applied_{{kMax, kMax, kMax}};

public:
    Return<int32_t> getMinValue() override { return kMin; }
    Return<int32_t> getMaxValue() override { return kMax; }

    Return<void> getCalibration(getCalibration_cb cb) override {
        // MTK provides a setter only. Return the last successful request.
        hidl_vec<int32_t> rgb;
        {
            std::lock_guard<std::mutex> guard(lock_);
            rgb = hidl_vec<int32_t>(applied_.begin(), applied_.end());
        }
        cb(rgb);
        return android::hardware::Void();
    }

    Return<bool> setCalibration(const hidl_vec<int32_t>& rgb) override {
        if (rgb.size() != 3) return false;
        Ccorr matrix{};
        for (size_t i = 0; i < 3; ++i) {
            if (rgb[i] < kMin || rgb[i] > kMax) return false;
            matrix.coef[i][i] = rgb[i];
        }
        std::lock_guard<std::mutex> guard(lock_);
        android::base::unique_fd fd(open("/dev/mtk_disp_mgr", O_RDWR | O_CLOEXEC));
        if (fd.get() < 0 || ioctl(fd.get(), _IOW('x', 24, Ccorr), &matrix) != 0) {
            ALOGE("CCORR update failed: %s", strerror(errno));
            return false;
        }
        applied_ = {{rgb[0], rgb[1], rgb[2]}};
        ALOGV("CCORR RGB %d %d %d", rgb[0], rgb[1], rgb[2]);
        return true;
    }
};
}  // namespace

int main() {
    android::hardware::configureRpcThreadpool(1, true);
    android::sp<Calibration> service = new Calibration();
    // Do not advertise calibration if the kernel cannot accept CCORR.
    if (!service->setCalibration(hidl_vec<int32_t>{kMax, kMax, kMax}).withDefault(false)) {
        ALOGE("Cannot initialize the CCORR matrix");
        return 1;
    }
    if (service->registerAsService() != android::OK) {
        ALOGE("Cannot register LiveDisplay calibration");
        return 1;
    }
    ALOGI("Registered LiveDisplay 2.0 CCORR");
    android::hardware::joinRpcThreadpool();
    return 1;
}
