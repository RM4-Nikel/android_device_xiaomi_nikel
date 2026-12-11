#pragma once
#ifdef NIKEL_SENSOR_DIAGNOSTICS
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
static inline void nikel_trace_controls() {
    const char* paths[] = {
        "/sys/class/misc/m_acc_misc/accactive",
        "/sys/class/misc/m_gyro_misc/gyroactive",
        "/sys/class/misc/m_mag_misc/magactive",
        "/sys/bus/platform/drivers/gsensor/acc_op_mode",
        "/sys/bus/platform/drivers/gsensor/acc_event_mode",
        "/sys/bus/platform/drivers/gsensor/enable_timer",
        "/sys/bus/platform/drivers/gyroscope/gyro_op_mode",
        "/sys/bus/platform/drivers/msensor/op_mode"
    };
    for (unsigned int i=0; i<sizeof(paths)/sizeof(paths[0]); ++i) {
        char buf[128] = {0};
        int fd = open(paths[i], O_RDONLY);
        if (fd < 0) { ALOGD("NIKEL_CTRL %s open errno=%d", paths[i], errno); continue; }
        ssize_t n = read(fd, buf, sizeof(buf)-1);
        int error = errno; close(fd);
        if (n > 0) { buf[n] = 0; ALOGD("NIKEL_CTRL %s = %s", paths[i], buf); }
        else ALOGD("NIKEL_CTRL %s read=%zd errno=%d", paths[i], n, error);
    }
}
static inline void nikel_trace_event(const input_event* e) {
    static unsigned int budget = 0;
    if (budget++ < 24) ALOGD("NIKEL_RAW type=%u code=%u value=%d", e->type,e->code,e->value);
}
#else
static inline void nikel_trace_controls() {}
static inline void nikel_trace_event(const input_event*) {}
#endif
