#define LOG_TAG "NikelYas537"
#include "NikelYas537.h"
#include "NikelBmiFifoData.h"
#include "nusensors.h"
#include <linux/hwmsensor.h>
#include <utils/SystemClock.h>
#include <cutils/log.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>

namespace {
struct Lock {
    pthread_mutex_t* p;
    explicit Lock(pthread_mutex_t* mutex):p(mutex){pthread_mutex_lock(p);}
    ~Lock(){pthread_mutex_unlock(p);}
};
int control(const char* node,int64_t value) {
    char path[160],text[32];
    snprintf(path,sizeof(path),"/sys/class/misc/m_mag_misc/%s",node);
    int fd=open(path,O_WRONLY|O_CLOEXEC);
    if(fd<0) return -errno;
    int len=snprintf(text,sizeof(text),"%lld\n",(long long)value);
    ssize_t n=TEMP_FAILURE_RETRY(write(fd,text,len));
    int err=n<0?-errno:(n==len?0:-EIO);close(fd);return err;
}
}
NikelYas537::NikelYas537(int fd):mFd(fd),mEnabled(false),mBootClock(false),
    mPeriodNs(40000000),mNextNs(0),mLastNs(0),mErrors(0) {
    pthread_mutex_init(&mLock,NULL);
    int flags=fcntl(mFd,F_GETFL);
    if(flags<0 || fcntl(mFd,F_SETFL,flags|O_NONBLOCK)<0){close(mFd);mFd=-1;return;}
    int clock=CLOCK_BOOTTIME;
    mBootClock=ioctl(mFd,EVIOCSCLOCKID,&clock)==0;
    ALOGI("native YAS537 input clock=%s",mBootClock?"boottime":"host-read-time");
}
NikelYas537::~NikelYas537(){enable(ID_MAGNETIC,0);if(mFd>=0)close(mFd);pthread_mutex_destroy(&mLock);}
bool NikelYas537::resync(){
    for(int axis=0;axis<3;++axis){
        input_absinfo info;
        if(ioctl(mFd,EVIOCGABS(ABS_X+axis),&info)<0)return false;
        mInput.raw[axis]=info.value;
    }
    return true;
}
int NikelYas537::enable(int handle,int enabled){
    if(handle!=ID_MAGNETIC)return enabled?-ENOSYS:0;
    Lock lock(&mLock);
    if(!!enabled==mEnabled)return 0;
    if(mFd<0)return -ENODEV;
    if(enabled){
        input_event old[64];
        // Discard stale fd events with a bounded nonblocking drain.
        for(int i=0;i<16;++i)if(read(mFd,old,sizeof(old))<=0)break;
        mInput.reset();mPending.clear();mNextNs=0;mLastNs=android::elapsedRealtimeNano();
        int err=control("magdelay",mPeriodNs);
        if(!err)err=control("magactive",1);
        if(err)return err;
        if(!resync()){control("magactive",0);return -EIO;}
    }else{
        int err=control("magactive",0);if(err)return err;
        mPending.clear();mInput.reset();
    }
    mEnabled=!!enabled;ALOGI("native YAS537 enabled=%d",enabled);return 0;
}
int NikelYas537::setDelay(int handle,int64_t ns){
    if(handle!=ID_MAGNETIC)return -ENOSYS;
    if(ns<=0)return -EINVAL;
    Lock lock(&mLock);
    ns=ns<40000000?40000000:ns;
    // Kernel magdelay takes nanoseconds; its YAS adapter converts to ms.
    int err=control("magdelay",ns);if(err)return err;
    mPeriodNs=ns;mNextNs=0;return 0;
}
bool NikelYas537::hasPendingEvents() const {Lock lock(&mLock);return !mPending.empty();}
int NikelYas537::readEvents(sensors_event_t* out,int count){
    if(count<=0)return -EINVAL;
    Lock lock(&mLock);
    input_event events[64];
    ssize_t n=TEMP_FAILURE_RETRY(read(mFd,events,sizeof(events)));
    if(n<0 && errno!=EAGAIN)return -errno;
    if(n>0 && n%sizeof(input_event))return -EIO;
    int64_t now=android::elapsedRealtimeNano();
    for(ssize_t i=0;n>0 && i<n/(ssize_t)sizeof(input_event);++i){
        int result=mInput.accept(events[i]);
        if(result<0){
            if(!resync()) {mInput.dropping=true;if(mErrors++<3)ALOGE("YAS537 input resync failed");}
            continue;
        }
        if(result!=1 || !mEnabled)continue;
        int64_t timestamp=mBootClock?(int64_t)events[i].time.tv_sec*1000000000LL+(int64_t)events[i].time.tv_usec*1000:now;
        if(timestamp<=mLastNs || timestamp>now)continue;
        mLastNs=timestamp;
        if(!nikel_bmi_report_due(timestamp,mPeriodNs,&mNextNs))continue;
        sensors_event_t event={};
        event.version=sizeof(event);event.sensor=ID_MAGNETIC;event.type=SENSOR_TYPE_MAGNETIC_FIELD;
        event.timestamp=timestamp;mInput.microtesla(event.data);
        event.magnetic.status=SENSOR_STATUS_UNRELIABLE;
        if(mPending.size()==128)mPending.pop_front();mPending.push_back(event);
    }
    int written=0;
    while(written<count && !mPending.empty()){out[written++]=mPending.front();mPending.pop_front();}
    return written;
}
