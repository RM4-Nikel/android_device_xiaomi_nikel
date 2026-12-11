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
#include <jni.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <string.h>
#include <log/log.h>

// MT6797 ddp_gamma.h ABI: no pointers, identical in 32- and 64-bit processes.
struct Ccorr { uint32_t id; uint32_t coef[3][3]; };
static_assert(sizeof(Ccorr) == 40, "CCORR ABI size");
static const char* const device = "/dev/mtk_disp_mgr";
extern "C" JNIEXPORT jboolean JNICALL
Java_org_cyanogenmod_hardware_DisplayColorCalibration_nativeIsSupported(JNIEnv*, jclass) {
    int fd = open(device, O_RDWR | O_CLOEXEC);
    if (fd < 0) { ALOGE("Cannot open CCORR: %s", strerror(errno)); return JNI_FALSE; }
    close(fd);
    return JNI_TRUE;
}
extern "C" JNIEXPORT jboolean JNICALL
Java_org_cyanogenmod_hardware_DisplayColorCalibration_nativeSetColors(
        JNIEnv*, jclass, jint r, jint g, jint b) {
    if (r < 8 || r > 1024 || g < 8 || g > 1024 || b < 8 || b > 1024)
        return JNI_FALSE;
    Ccorr value;
    memset(&value, 0, sizeof(value));
    value.coef[0][0] = r; value.coef[1][1] = g; value.coef[2][2] = b;
    int fd = open(device, O_RDWR | O_CLOEXEC);
    if (fd < 0) { ALOGE("Cannot open CCORR: %s", strerror(errno)); return JNI_FALSE; }
    int result = ioctl(fd, _IOW('x', 24, Ccorr), &value);
    int savedErrno = errno;
    close(fd);
    if (result < 0) ALOGE("CCORR ioctl failed: %s", strerror(savedErrno));
    static bool logged = false;
    if (result == 0 && !logged) {
        ALOGI("Hardware CCORR active, RGB=%d,%d,%d (unity=1024)", r, g, b);
        logged = true;
    }
    return result == 0 ? JNI_TRUE : JNI_FALSE;
}
