#define LOG_TAG "NikelBmiFifo"
#include "NikelBmiFifo.h"
#include "NikelBmiFifoData.h"
#include "NikelBmiAccelData.h"
#include "nusensors.h"
#include <linux/hwmsensor.h>
#include <cutils/log.h>
#include <utils/SystemClock.h>
#include <sys/timerfd.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

namespace {
const char* const BASE = "/sys/bus/platform/drivers/gsensor/";
struct Lock {
    explicit Lock(pthread_mutex_t* mutex) : mutex(mutex) { pthread_mutex_lock(mutex); }
    ~Lock() { pthread_mutex_unlock(mutex); }
    pthread_mutex_t* mutex;
};
int writeControl(const char* name, int value) {
    char path[192], text[32];
    snprintf(path, sizeof(path), "%s%s", BASE, name);
    int fd = open(path, O_WRONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    int length = snprintf(text, sizeof(text), "%d\n", value);
    ssize_t n = TEMP_FAILURE_RETRY(write(fd, text, length));
    int result = n < 0 ? -errno : (n == length ? 0 : -EIO);
    close(fd); return result;
}
int readControl(const char* name, int* value) {
    char path[192], text[64] = {0};
    snprintf(path, sizeof(path), "%s%s", BASE, name);
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    ssize_t n = TEMP_FAILURE_RETRY(read(fd, text, sizeof(text)-1));
    int result = n < 0 ? -errno : 0;
    close(fd);
    if (!result && (n <= 0 || sscanf(text, "%d", value) != 1)) result = -EINVAL;
    return result;
}
int setActive(int enabled) {
    int fd = open("/sys/class/misc/m_acc_misc/accactive", O_WRONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    const char* text = enabled ? "1\n" : "0\n";
    ssize_t n = TEMP_FAILURE_RETRY(write(fd, text, 2));
    int result = n < 0 ? -errno : (n == 2 ? 0 : -EIO);
    close(fd); return result;
}
}

NikelBmiFifo::NikelBmiFifo(float scale)
    : mFd(timerfd_create(CLOCK_BOOTTIME, TFD_NONBLOCK | TFD_CLOEXEC)),
      mEnabled(false), mScale(scale), mPreviousSelection(0), mPreviousWatermark(0), mPreviousOdr(0),
      mPeriodNs(20000000), mLastFrameNs(0), mNextReportNs(0), mBadChunks(0), mEmptyReads(0) {
    pthread_mutex_init(&mLock, NULL);
}
NikelBmiFifo::~NikelBmiFifo() {
    enable(0);
    if (mFd >= 0) close(mFd);
    pthread_mutex_destroy(&mLock);
}
int NikelBmiFifo::enable(int enabled) {
    Lock lock(&mLock);
    if (!!enabled == mEnabled) return 0;
    if (mFd < 0) return -ENODEV;
    itimerspec timer = {};
    if (enabled) {
        int running = 0;
        int err = readControl("enable_timer", &running);
        if (err) return err;
        // There must be only one ring consumer/producer owner.
        if (running) return -EBUSY;
        if ((err = readControl("fifo_data_sel", &mPreviousSelection)) ||
                (err = readControl("fifo_watermark", &mPreviousWatermark)) ||
                (err = readControl("acc_odr", &mPreviousOdr))) return err;
        // A suspended/cold native device may report ODR 0 before activation.
        // It is not a valid rate to restore; initialize the owned stream below.
        if (mPreviousOdr < 0 || mPreviousOdr > 12) {
            ALOGE("Unsupported previous BMI160 ODR: %d", mPreviousOdr);
            return -EINVAL;
        }
        ALOGI("BMI160 FIFO prior controls: selection=%d watermark=%d odr=%d",
                mPreviousSelection, mPreviousWatermark, mPreviousOdr);
        if ((err = setActive(1))) return err;
        // MTK activation can power the chip without updating the native Bosch
        // worker's cached power state. Use the native normal-mode interface too.
        err = writeControl("acc_op_mode", 0);
        // The native FIFO decoder derives intervals from its cached ODR. MTK
        // setDelay bypasses that cache; initialize it through the native node.
        if (!err) err = writeControl("acc_odr", 8); // 100 Hz, matching HAL max rate.
        if (!err) err = writeControl("fifo_data_sel", 1);
        if (!err)
            err = writeControl("fifo_watermark", 4); // 4-byte units; enable watermark IRQ.
        // enable_timer is a debug reader that steals FIFO bytes; leave it off.
        timer.it_value.tv_nsec = timer.it_interval.tv_nsec = 20000000;
        if (!err && timerfd_settime(mFd, 0, &timer, NULL) < 0) err = -errno;
        if (err) {
            writeControl("fifo_data_sel", mPreviousSelection);
            writeControl("fifo_watermark", mPreviousWatermark);
            setActive(0);
            writeControl("acc_op_mode", 2);
            if (mPreviousOdr > 0) writeControl("acc_odr", mPreviousOdr);
            return err;
        }
        mEnabled = true;
        mLastFrameNs = mNextReportNs = 0;
        mBadChunks = mEmptyReads = 0;
        mPending.clear();
        ALOGI("native BMI160 FIFO enabled; scale=%g", mScale);
        return 0;
    }
    timerfd_settime(mFd, 0, &timer, NULL);
    int err = 0;
    int activeErr = setActive(0);
    int powerErr = writeControl("acc_op_mode", 2);
    if (mPreviousOdr > 0) writeControl("acc_odr", mPreviousOdr);
    writeControl("fifo_data_sel", mPreviousSelection);
    writeControl("fifo_watermark", mPreviousWatermark);
    mEnabled = false;
    mPending.clear();
    mLastFrameNs = mNextReportNs = 0;
    ALOGI("native BMI160 FIFO disabled");
    return err ? err : (activeErr ? activeErr : powerErr);
}
int NikelBmiFifo::setDelay(int64_t ns) {
    if (ns <= 0) return -EINVAL;
    Lock lock(&mLock);
    mPeriodNs = ns < 10000000 ? 10000000 : ns;
    mNextReportNs = 0;
    return 0;
}
bool NikelBmiFifo::hasPendingEvents() const {
    Lock lock(&mLock);
    return !mPending.empty();
}
int NikelBmiFifo::readEvents(sensors_event_t* data, int count) {
    if (count <= 0) return -EINVAL;
    Lock lock(&mLock);
    uint64_t ticks;
    ssize_t result = read(mFd, &ticks, sizeof(ticks));
    if (mEnabled && result == sizeof(ticks)) {
        char text[4097] = {0};
        int fd = open("/sys/bus/platform/drivers/gsensor/bmi_ring_buf", O_RDONLY | O_CLOEXEC);
        ssize_t n = fd < 0 ? -1 : TEMP_FAILURE_RETRY(read(fd, text, sizeof(text)-1));
        int error = errno;
        if (fd >= 0) close(fd);
        std::vector<NikelBmiFrame> frames;
        if (n > 0 && !nikel_parse_bmi_ring(text, n, &frames)) {
            if (++mBadChunks <= 3) ALOGE("Invalid BMI160 ring chunk, bytes=%zd prefix=%.160s", n, text);
        } else if (n < 0) {
            if (++mBadChunks <= 3) ALOGE("BMI160 ring read failed: %d", error);
        } else if (n == 0 && mEmptyReads < 3) {
            ++mEmptyReads;
            int running=-1, selection=-1, bytes=-1;
            readControl("enable_timer", &running);
            readControl("fifo_data_sel", &selection);
            readControl("fifo_bytecount", &bytes);
            ALOGD("Empty ring: timer=%d selection=%d fifo_bytes=%d", running, selection, bytes);
        } else if (!frames.empty()) {
            int64_t timestamp = android::elapsedRealtimeNano();
            for (size_t i=1; i<frames.size(); ++i) timestamp -= frames[i].intervalNs;
            for (size_t i=0; i<frames.size(); ++i) {
                if (i) timestamp += frames[i].intervalNs;
                if (timestamp <= mLastFrameNs) continue;
                mLastFrameNs = timestamp;
                if (!nikel_bmi_report_due(timestamp, mPeriodNs, &mNextReportNs)) continue;
                sensors_event_t event = {};
                event.version = sizeof(event);
                event.sensor = ID_ACCELEROMETER;
                event.type = SENSOR_TYPE_ACCELEROMETER;
                event.timestamp = timestamp;
                int raw[3] = { frames[i].accel[0], frames[i].accel[1], frames[i].accel[2] };
                nikel_bmi_accel_map(raw, mScale, event.data);
                event.acceleration.status = SENSOR_STATUS_UNRELIABLE;
                if (mPending.size() == 128) mPending.pop_front();
                mPending.push_back(event);
            }
        }
    }
    int written = 0;
    while (written < count && !mPending.empty()) {
        data[written++] = mPending.front(); mPending.pop_front();
    }
    return written;
}
