#define LOG_TAG "NikelYas537"
#include "NikelYas537.h"
#include "NikelYas537Data.h"
#include "NikelBmiFifo.h"
#include "NikelBmiFifoData.h"
#include "NikelOrientation.h"
#include "nusensors.h"
#include <linux/hwmsensor.h>
#include <utils/SystemClock.h>
#include <cutils/log.h>
#include <sys/timerfd.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <dirent.h>
#include <string.h>

namespace {
const char* MODE="/sys/bus/platform/drivers/msensor/op_mode";
const char* RAW="/sys/bus/platform/drivers/msensor/rawdata";
struct Lock{pthread_mutex_t* p;explicit Lock(pthread_mutex_t* m):p(m){pthread_mutex_lock(p);}~Lock(){pthread_mutex_unlock(p);}};
int readInt(const char* path,int* value){
 char text[64]={0};int fd=open(path,O_RDONLY|O_CLOEXEC);if(fd<0)return -errno;
 ssize_t n=TEMP_FAILURE_RETRY(read(fd,text,sizeof(text)-1));int err=n<0?-errno:0;close(fd);
 if(!err && (n<=0 || sscanf(text,"%d",value)!=1))err=-EINVAL;
 return err;
}
int writeMode(int value){
 int fd=open(MODE,O_WRONLY|O_CLOEXEC);if(fd<0)return -errno;
 char text[8];int len=snprintf(text,sizeof(text),"%d\n",value);
 ssize_t n=TEMP_FAILURE_RETRY(write(fd,text,len));int err=n<0?-errno:(n==len?0:-EIO);close(fd);return err;
}
// Refuse simultaneous ownership with the kernel worker or a calibrated daemon.
int checkWorker(const char* name,const char* attr){
 DIR* dir=opendir("/sys/class/input");if(!dir)return -errno;
 int result=-ENODEV;struct dirent* e;
 while((e=readdir(dir))){
  if(strncmp(e->d_name,"input",5))continue;
  char path[256],text[80]={0};
  if(snprintf(path,sizeof(path),"/sys/class/input/%s/name",e->d_name)>=(int)sizeof(path))continue;
  int fd=open(path,O_RDONLY|O_CLOEXEC);if(fd<0)continue;
  ssize_t n=read(fd,text,sizeof(text)-1);close(fd);if(n<=0)continue;
  text[strcspn(text,"\r\n")]=0;if(strcmp(text,name))continue;
  if(snprintf(path,sizeof(path),"/sys/class/input/%s/%s",e->d_name,attr)>=(int)sizeof(path)){result=-ENAMETOOLONG;break;}
  int enabled=0;result=readInt(path,&enabled);if(!result && enabled)result=-EBUSY;break;
 }
 closedir(dir);return result;
}
}
NikelYas537::NikelYas537(int nativeInputFd):
 mFd(timerfd_create(CLOCK_BOOTTIME,TFD_NONBLOCK|TFD_CLOEXEC)),mEnabled(false),mMask(0),
 mPreviousMode(2),mPeriodNs(40000000),mLastNs(0),mErrors(0){
 close(nativeInputFd);pthread_mutex_init(&mLock,NULL);
 mPeriods[0]=mPeriods[1]=40000000;mNext[0]=mNext[1]=0;
 ALOGI("native YAS537 direct measurement backend");
}
NikelYas537::~NikelYas537(){
 enable(ID_ORIENTATION,0);enable(ID_MAGNETIC,0);
 if(mFd>=0)close(mFd);
 pthread_mutex_destroy(&mLock);
}
int NikelYas537::configureTimer(int64_t ns){
 itimerspec timer={};
 if(ns>0){timer.it_value.tv_sec=timer.it_interval.tv_sec=ns/1000000000LL;
 timer.it_value.tv_nsec=timer.it_interval.tv_nsec=ns%1000000000LL;}
 return timerfd_settime(mFd,0,&timer,NULL)<0?-errno:0;
}
int NikelYas537::enable(int handle,int enabled){
 int index=handle==ID_MAGNETIC?0:(handle==ID_ORIENTATION?1:-1);
 if(index<0)return -EINVAL;
 Lock lock(&mLock);unsigned bit=1U<<index;
 unsigned next=enabled?mMask|bit:mMask&~bit;
 if(next==mMask)return 0;
 if(mFd<0)return -ENODEV;
 bool acquire=(next&2) && !(mMask&2);
 bool release=(mMask&2) && !(next&2);
 int err=0;
 if(!mMask && next){
  err=checkWorker("yas537_cal","mag_enable");
  if(!err)err=checkWorker("yas537_euler","euler_enable");
  if(!err)err=readInt(MODE,&mPreviousMode);
  if(!err && mPreviousMode!=0 && mPreviousMode!=1 && mPreviousMode!=2)err=-EINVAL;
  if(err)return err;
 }
 if(acquire && (err=NikelBmiFifo::setOrientationEnabled(true)))return err;
 if(!mMask && next){
  err=writeMode(1);
  int actual=0;if(!err)err=readInt(MODE,&actual);if(!err && actual!=1)err=-EIO;
 }
 int64_t period=next==3?(mPeriods[0]<mPeriods[1]?mPeriods[0]:mPeriods[1]):mPeriods[index];
 if(next==1)period=mPeriods[0];
 if(next==2)period=mPeriods[1];
 if(!err)err=configureTimer(next?period:0);
 if(!err && !next)err=writeMode(mPreviousMode);
 if(err){
  if(!mMask)writeMode(mPreviousMode);else configureTimer(mPeriodNs);
  if(acquire)NikelBmiFifo::setOrientationEnabled(false);
  return err;
 }
 if(release)NikelBmiFifo::setOrientationEnabled(false);
 mMask=next;mEnabled=next!=0;mPeriodNs=period;mNext[index]=0;
 if(!enabled){
  for(std::deque<sensors_event_t>::iterator i=mPending.begin();i!=mPending.end();){
   if(i->sensor==handle)i=mPending.erase(i);else ++i;
  }
 }
 if(next==bit && enabled){mLastNs=0;mErrors=0;}
 ALOGI("native YAS537 mask=%u changed=%s enabled=%d previous_mode=%d",mMask,index?"orientation":"magnetic",enabled,mPreviousMode);
 return 0;
}
int NikelYas537::setDelay(int handle,int64_t ns){
 int index=handle==ID_MAGNETIC?0:(handle==ID_ORIENTATION?1:-1);
 if(index<0)return -EINVAL;
 if(ns<=0)return -EINVAL;
 Lock lock(&mLock);ns=ns<40000000?40000000:ns;
 int64_t old=mPeriods[index];mPeriods[index]=ns;
 int64_t period=mMask==3?(mPeriods[0]<mPeriods[1]?mPeriods[0]:mPeriods[1]):((mMask&1)?mPeriods[0]:mPeriods[1]);
 int err=mEnabled?configureTimer(period):0;
 if(err){mPeriods[index]=old;return err;}
 mPeriodNs=period;mNext[index]=0;return 0;
}
bool NikelYas537::hasPendingEvents() const {Lock lock(&mLock);return !mPending.empty();}
int NikelYas537::readEvents(sensors_event_t* out,int count){
 if(count<=0)return -EINVAL;
 Lock lock(&mLock);
 uint64_t ticks;ssize_t got=read(mFd,&ticks,sizeof(ticks));
 if(got<0 && errno!=EAGAIN)return -errno;
 if(mEnabled && got==sizeof(ticks)){
  char text[129]={0};int fd=open(RAW,O_RDONLY|O_CLOEXEC);
  ssize_t n=fd<0?-1:TEMP_FAILURE_RETRY(read(fd,text,sizeof(text)-1));
  int error=errno;if(fd>=0)close(fd);
  float magnetic[3];
  if(n>0 && nikel_parse_yas537(text,n,magnetic)){
   int64_t now=android::elapsedRealtimeNano();
   if(now>mLastNs){
    mLastNs=now;
    for(int kind=0;kind<2;++kind){
     if(!(mMask&(1U<<kind)))continue;
     sensors_event_t event={};
     event.version=sizeof(event);event.sensor=kind?ID_ORIENTATION:ID_MAGNETIC;
     event.type=kind?SENSOR_TYPE_ORIENTATION:SENSOR_TYPE_MAGNETIC_FIELD;
     event.timestamp=now;event.magnetic.status=SENSOR_STATUS_UNRELIABLE;
     if(kind){
      float gravity[3];int64_t time=0;
      if(!NikelBmiFifo::getLatestAcceleration(gravity,&time) ||
         !nikel_orientation(gravity,time,magnetic,now,event.data))continue;
     }else for(int axis=0;axis<3;++axis)event.data[axis]=magnetic[axis];
     // The timer already limits the fastest clients. A second phase
     // gate at that same rate loses valid samples on ordinary read jitter.
     if(mPeriods[kind]>mPeriodNs && !nikel_bmi_report_due(now,mPeriods[kind],&mNext[kind]))continue;
     if(mPending.size()==128)mPending.pop_front();
     mPending.push_back(event);
    }
   }
  }else if(mErrors++<3)ALOGE("YAS537 measurement rejected bytes=%zd error=%d prefix=%.100s",n,error,text);
 }
 int written=0;
 while(written<count && !mPending.empty()){out[written++]=mPending.front();mPending.pop_front();}
 return written;
}
