// SPDX-License-Identifier: Apache-2.0
#include <healthd/healthd.h>
#include <fcntl.h>
#include <unistd.h>

namespace {
constexpr const char* paths[] = {
    "/sys/class/leds/red/brightness",
    "/sys/class/leds/yellow/brightness",
    "/sys/class/leds/green/brightness",
};

void setLed(int index, bool on) {
    int fd = open(paths[index], O_WRONLY | O_CLOEXEC);
    if (fd < 0) return;
    const ssize_t written = on ? write(fd, "255", 3) : write(fd, "0", 1);
    (void)written;
    close(fd);
}
}  // namespace

void healthd_board_init(struct healthd_config*) {}

int healthd_board_battery_update(android::BatteryProperties* props) {
    const bool connected = props->chargerAcOnline || props->chargerUsbOnline ||
                           props->chargerWirelessOnline;
    const int level = props->batteryLevel;
    const int selected = !connected || level < 0 ? -1 : level < 15 ? 0 : level < 90 ? 1 : 2;
    // Yellow shares PMIC channels with red and green. Enable the selected LED last.
    for (int i = 0; i < 3; ++i) {
        if (i != selected) setLed(i, false);
    }
    if (selected >= 0) setLed(selected, true);
    return 0;
}
