// Copyright (C) 2026 The LineageOS Project
// SPDX-License-Identifier: Apache-2.0
#define LOG_TAG "bluetooth-hci-nikel"
#include <android/hardware/bluetooth/1.0/IBluetoothHci.h>
#include <hidl/LegacySupport.h>
#include <cutils/properties.h>
#include <log/log.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

// ALPS CFG_BT_File.h: ap_nvram_btradio_struct starts with addr[6].
// Read the factory record only; never generate or write calibration data.
static bool publishFactoryAddress() {
    const int fd = open("/nvdata/APCFG/APRDEB/BT_Addr", O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        ALOGE("Factory Bluetooth record is not readable");
        return false;
    }
    uint8_t address[6] = {};
    const ssize_t count = TEMP_FAILURE_RETRY(read(fd, address, sizeof(address)));
    close(fd);
    bool allZero = true, allFF = true;
    for (uint8_t byte : address) {
        allZero = allZero && byte == 0;
        allFF = allFF && byte == 0xff;
    }
    if (count != sizeof(address) || allZero || allFF || (address[0] & 1)) {
        ALOGE("Factory Bluetooth address validation failed");
        return false;
    }
    char text[18];
    snprintf(text, sizeof(text), "%02x:%02x:%02x:%02x:%02x:%02x",
             address[0], address[1], address[2], address[3], address[4], address[5]);
    if (property_set("persist.service.bdroid.bdaddr", text) != 0) {
        ALOGE("Cannot publish factory Bluetooth address");
        return false;
    }
    ALOGI("Factory Bluetooth address ready");
    return true;
}

int main() {
    if (!publishFactoryAddress()) return EXIT_FAILURE;
    if (property_set("bluetooth.h4.single_write", "true") != 0 ||
        property_set("bluetooth.legacy_no_dle_max", "true") != 0) {
        ALOGE("Cannot select legacy Bluetooth compatibility");
        return EXIT_FAILURE;
    }
    using android::hardware::bluetooth::V1_0::IBluetoothHci;
    return android::hardware::defaultPassthroughServiceImplementation<IBluetoothHci>(5);
}
