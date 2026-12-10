#define LOG_TAG "NikelBmiFifo"
#include "NikelBmiFifo.h"
#include "NikelBmiFifoData.h"
#include "NikelBmiAccelData.h"
#include "NikelBmiGyroData.h"
#include "nusensors.h"
#include <linux/hwmsensor.h>
#include <cutils/log.h>
#include <utils/SystemClock.h>
#include <sys/timerfd.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

namespace {
const char* const BASE = "/sys/bus/platform/drivers/gsensor/";
const char* const GYRO_MODE = "/sys/bus/platform/drivers/gyroscope/gyro_op_mode";
const char* const GYRO_ODR = "/sys/bus/platform/drivers/gyroscope/gyro_odr";
const char* const GYRO_RANGE = "/sys/bus/platform/drivers/gyroscope/gyro_range";
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
struct Lock {
    Lock() { pthread_mutex_lock(&mutex); }
    ~Lock() { pthread_mutex_unlock(&mutex); }
};
int mask = 0, savedSelection = 0, savedWatermark = 0, savedAccOdr = 0, savedGyroOdr = 0, savedGyroRange = 0;
int64_t lastFrame = 0, latestAccTime = 0;
float latestAcc[3]={0,0,0};
unsigned badChunks = 0, emptyReads = 0;
int writeControl(const char* name, int value) {
    char path[192], text[32];
    snprintf(path, sizeof(path), "%s%s", name[0] == '/' ? "" : BASE, name);
    int fd = open(path, O_WRONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    int length = snprintf(text, sizeof(text), "%d\n", value);
    ssize_t n = TEMP_FAILURE_RETRY(write(fd, text, length));
    int result = n < 0 ? -errno : (n == length ? 0 : -EIO);
    close(fd); return result;
}
int readControl(const char* name, int* value) {
    char path[192], text[64] = {0};
    snprintf(path, sizeof(path), "%s%s", name[0] == '/' ? "" : BASE, name);
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    ssize_t n = TEMP_FAILURE_RETRY(read(fd, text, sizeof(text)-1));
    int result = n < 0 ? -errno : 0;
    close(fd);
    if (!result && (n <= 0 || sscanf(text, "%d", value) != 1)) result = -EINVAL;
    return result;
}
int setActive(int enabled, bool gyro = false) {
    int fd = open(gyro ? "/sys/class/misc/m_gyro_misc/gyroactive" : "/sys/class/misc/m_acc_misc/accactive", O_WRONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    const char* text = enabled ? "1\n" : "0\n";
    ssize_t n = TEMP_FAILURE_RETRY(write(fd, text, 2));
    int result = n < 0 ? -errno : (n == 2 ? 0 : -EIO);
    close(fd); return result;
}
int startBase() {
    int running=0, err=readControl("enable_timer", &running);
    if (err) return err;
    if (running) return -EBUSY;
    if ((err=readControl("fifo_data_sel", &savedSelection)) ||
        (err=readControl("fifo_watermark", &savedWatermark)) ||
        (err=readControl("acc_odr", &savedAccOdr))) return err;
    if (savedAccOdr < 0 || savedAccOdr > 12) return -EINVAL;
    if ((err=setActive(1))) return err;
    if (!(err=writeControl("acc_op_mode",0))) err=writeControl("acc_odr",8);
    if (err) { setActive(0); writeControl("acc_op_mode",2); }
    lastFrame=0; badChunks=emptyReads=0;
    return err;
}
void stopBase() {
    writeControl("fifo_data_sel",savedSelection);
    writeControl("fifo_watermark",savedWatermark);
    setActive(0); writeControl("acc_op_mode",2);
    if (savedAccOdr > 0) writeControl("acc_odr",savedAccOdr);
}
int startGyro(float* scale) {
    int range=-1, err=readControl(GYRO_ODR,&savedGyroOdr);
    if (err) return err;
    if (savedGyroOdr < 0 || savedGyroOdr > 13) return -EINVAL;
    if ((err=setActive(1,true))) return err;
    if (!(err=writeControl(GYRO_MODE,0))) err=writeControl(GYRO_ODR,8);
    if (!err) err=readControl(GYRO_RANGE,&savedGyroRange);
    if (!err && !nikel_bmi_gyro_scale(savedGyroRange)) err=-EINVAL;
    if (!err) err=writeControl(GYRO_RANGE,0); // Stable descriptor: +/-2000 deg/s.
    if (!err) err=readControl(GYRO_RANGE,&range);
    if (!err && range!=0) err=-EIO;
    if (!err) { *scale=nikel_bmi_gyro_scale(range); if (!*scale) err=-EINVAL; }
    if (err) { setActive(0,true); writeControl(GYRO_MODE,2);
        if (savedGyroOdr > 0) writeControl(GYRO_ODR,savedGyroOdr);
        if (nikel_bmi_gyro_scale(savedGyroRange)) writeControl(GYRO_RANGE,savedGyroRange); }
    else ALOGI("BMI160 gyro range=%d scale=%g rad/s/LSB",range,*scale);
    return err;
}
void stopGyro() {
    writeControl(GYRO_RANGE,savedGyroRange);
    setActive(0,true); writeControl(GYRO_MODE,2);
    if (savedGyroOdr > 0) writeControl(GYRO_ODR,savedGyroOdr);
}
}
NikelBmiFifo* NikelBmiFifo::sClients[2] = {NULL,NULL};
NikelBmiFifo::NikelBmiFifo(float scale, bool gyro)
    : mFd(timerfd_create(CLOCK_BOOTTIME, TFD_NONBLOCK | TFD_CLOEXEC)),
      mKind(gyro ? 1 : 0), mEnabled(false), mUserEnabled(false), mOrientationEnabled(false), mScale(scale),
      mPeriodNs(20000000), mNextReportNs(0) {
    Lock lock;
    if (sClients[mKind]) { if (mFd>=0) close(mFd); mFd=-1; }
    else sClients[mKind]=this;
}
NikelBmiFifo::~NikelBmiFifo() {
    Lock lock;
    mOrientationEnabled=mUserEnabled=false;
    applyEnabled(0);
    if (sClients[mKind]==this) sClients[mKind]=NULL;
    if (mFd>=0) close(mFd);
}
int NikelBmiFifo::enable(int enabled) {
    Lock lock;
    int err=applyEnabled(!!enabled || mOrientationEnabled);
    if(!err){mUserEnabled=!!enabled;if(!enabled)mPending.clear();}
    return err;
}
int NikelBmiFifo::setOrientationEnabled(bool enabled) {
    Lock lock;NikelBmiFifo* c=sClients[0];if(!c)return -ENODEV;
    int err=c->applyEnabled(enabled || c->mUserEnabled);
    if(!err)c->mOrientationEnabled=enabled;
    return err;
}
bool NikelBmiFifo::getLatestAcceleration(float out[3],int64_t* timestamp) {
    Lock lock;
    if(!sClients[0] || !sClients[0]->mEnabled || !latestAccTime)return false;
    for(int i=0;i<3;++i)out[i]=latestAcc[i];
    *timestamp=latestAccTime;return true;
}
int NikelBmiFifo::applyEnabled(int enabled) {
    if (!!enabled==mEnabled) return 0;
    if (mFd<0) return -ENODEV;
    const int bit=1<<mKind;
    const int next=enabled ? mask|bit : mask&~bit;
    int err=0;
    if (enabled) {
        if (!mask && (err=startBase())) return err;
        if (mKind && (err=startGyro(&mScale))) {
            if (!mask) stopBase();
            return err;
        }
        // Keep ACC in the hardware stream even for gyro-only clients: the
        // native decoder's time base depends on its configured ACC ODR.
        err=writeControl("fifo_data_sel",(next&2) ? 3 : 1);
        if (!err) err=writeControl("fifo_watermark",4);
        itimerspec timer={};
        timer.it_value.tv_nsec=timer.it_interval.tv_nsec=20000000;
        if (!err && timerfd_settime(mFd,0,&timer,NULL)<0) err=-errno;
        if (err) {
            if (mKind) stopGyro();
            if (!mask) stopBase();
            else { writeControl("fifo_data_sel",(mask&2)?3:1); writeControl("fifo_watermark",4); }
            return err;
        }
    } else {
        itimerspec timer={}; timerfd_settime(mFd,0,&timer,NULL);
        if (!next) { if (mKind) stopGyro(); stopBase(); }
        else if (mKind) { writeControl("fifo_data_sel",1); stopGyro(); }
    }
    mask=next; mEnabled=!!enabled; mPending.clear(); mNextReportNs=0;
    ALOGI("BMI160 shared FIFO mask=%d changed=%s enabled=%d",mask,mKind?"gyro":"accel",enabled);
    return 0;
}
int NikelBmiFifo::setDelay(int64_t ns) {
    if (ns<=0) return -EINVAL;
    Lock lock; mPeriodNs=ns<10000000?10000000:ns; mNextReportNs=0; return 0;
}
bool NikelBmiFifo::hasPendingEvents() const {
    Lock lock; return !mPending.empty();
}
void NikelBmiFifo::pump() {
    char text[4097]={0};
    int fd=open("/sys/bus/platform/drivers/gsensor/bmi_ring_buf",O_RDONLY|O_CLOEXEC);
    ssize_t n=fd<0?-1:TEMP_FAILURE_RETRY(read(fd,text,sizeof(text)-1));
    int error=errno; if (fd>=0) close(fd);
    std::vector<NikelBmiFrame> frames;
    if (n>0 && !nikel_parse_bmi_ring(text,n,&frames)) {
        if (++badChunks<=3) ALOGE("Invalid BMI160 ring chunk bytes=%zd prefix=%.160s",n,text);
        return;
    }
    if (n<0) { if (++badChunks<=3) ALOGE("BMI160 ring read failed: %d",error); return; }
    if (!n) { if (emptyReads++<3) ALOGD("Empty shared BMI160 ring mask=%d",mask); return; }
    int64_t timestamp=android::elapsedRealtimeNano();
    for (size_t i=1;i<frames.size();++i) timestamp-=frames[i].intervalNs;
    for (size_t i=0;i<frames.size();++i) {
        if (i) timestamp+=frames[i].intervalNs;
        if (timestamp<=lastFrame) continue;
        lastFrame=timestamp;
        for (int kind=0;kind<2;++kind) {
            NikelBmiFifo* c=sClients[kind];
            if (!c || !c->mEnabled) continue;
            sensors_event_t event={};
            event.version=sizeof(event); event.timestamp=timestamp;
            event.sensor=kind?ID_GYROSCOPE:ID_ACCELEROMETER;
            event.type=kind?SENSOR_TYPE_GYROSCOPE:SENSOR_TYPE_ACCELEROMETER;
            int raw[3];
            for (int axis=0;axis<3;++axis) raw[axis]=kind?frames[i].gyro[axis]:frames[i].accel[axis];
            // Both sets of raw FIFO axes belong to the same BMI160 die.
#ifdef NIKEL_CUSTOM_KERNEL_BMI_FRAME
            nikel_bmi_register_map(raw,c->mScale,event.data);
#else
            nikel_bmi_accel_map(raw,c->mScale,event.data);
#endif
            if(!kind){
                for(int axis=0;axis<3;++axis)latestAcc[axis]=event.data[axis];
                latestAccTime=timestamp;
            }
            if(!c->mUserEnabled || !nikel_bmi_report_due(timestamp,c->mPeriodNs,&c->mNextReportNs))continue;
            event.acceleration.status=SENSOR_STATUS_UNRELIABLE;
            if (c->mPending.size()==128) c->mPending.pop_front();
            c->mPending.push_back(event);
        }
    }
}
int NikelBmiFifo::readEvents(sensors_event_t* data,int count) {
    if (count<=0) return -EINVAL;
    Lock lock;
    uint64_t ticks;
    ssize_t n=read(mFd,&ticks,sizeof(ticks));
    if (mEnabled && n==sizeof(ticks)) pump();
    int written=0;
    while (written<count && !mPending.empty()) { data[written++]=mPending.front(); mPending.pop_front(); }
    return written;
}
