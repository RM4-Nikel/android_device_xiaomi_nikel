// SPDX-License-Identifier: Apache-2.0
#include <camera/CameraParameters.h>

extern "C" const char kSnapshotFlip[]
    asm("_ZN7android16CameraParameters21SNAPSHOT_PICTURE_FLIPE") = "snapshot-picture-flip";

// Xiaomi's camera client stores this integer in the normal parameter map.
extern "C" void setPictureFlip(android::CameraParameters*, int)
    asm("_ZN7android16CameraParameters20setCameraPictureFlipEi");
void setPictureFlip(android::CameraParameters* params, int value) {
    params->set(kSnapshotFlip, value);
}
