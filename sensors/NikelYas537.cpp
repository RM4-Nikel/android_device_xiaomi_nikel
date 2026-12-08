#define LOG_TAG "NikelYas537"
#include "NikelYas537.h"
#include "NikelYas537Data.h"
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
 if(!err && (n<=0 || sscanf(text,"%d",value)!=1))err=-EINVAL;return err;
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
 mFd(timerfd_create(CLOCK_BOOTTIME,TFD_NONBLOCK|TFD_CLOEXEC)),mEnabled(false),
 mPreviousMode(2),mPeriodNs(40000000),mLastNs(0),mErrors(0){
 close(nativeInputFd);pthread_mutex_init(&mLock,NULL);
 ALOGI("native YAS537 direct measurement backend");
}
NikelYas537::~NikelYas537(){enable(ID_MAGNETIC,0);if(mFd>=0)close(mFd);pthread_mutex_destroy(&mLock);}
int NikelYas537::enable(int handle,int enabled){
 if(handle!=ID_MAGNETIC)return enabled?-ENOSYS:0;
 Lock lock(&mLock);if(!!enabled==mEnabled)return 0;if(mFd<0)return -ENODEV;
 itimerspec timer={};
 if(enabled){
  int err=checkWorker("yas537_cal","mag_enable");
  if(!err)err=checkWorker("yas537_euler","euler_enable");
  if(!err)err=readInt(MODE,&mPreviousMode);
  if(!err && mPreviousMode!=0 && mPreviousMode!=1 && mPreviousMode!=2)err=-EINVAL;
  if(err)return err;
  if((err=writeMode(1)))return err;
  int actual=0;err=readInt(MODE,&actual);if(!err && actual!=1)err=-EIO;
  timer.it_value.tv_sec=timer.it_interval.tv_sec=mPeriodNs/1000000000LL;
  timer.it_value.tv_nsec=timer.it_interval.tv_nsec=mPeriodNs%1000000000LL;
  if(!err && timerfd_settime(mFd,0,&timer,NULL)<0)err=-errno;
  if(err){writeMode(mPreviousMode);return err;}
  mLastNs=0;mErrors=0;
 }else{
  if(timerfd_settime(mFd,0,&timer,NULL)<0)return -errno;
  int err=writeMode(mPreviousMode);
  mEnabled=false;if(err)return err;
 }
 mEnabled=!!enabled;ALOGI("native YAS537 enabled=%d previous_mode=%d",enabled,mPreviousMode);return 0;
}
int NikelYas537::setDelay(int handle,int64_t ns){
 if(handle!=ID_MAGNETIC)return -ENOSYS;if(ns<=0)return -EINVAL;
 Lock lock(&mLock);ns=ns<40000000?40000000:ns;
 if(mEnabled){
  itimerspec timer={};timer.it_value.tv_sec=timer.it_interval.tv_sec=ns/1000000000LL;
  timer.it_value.tv_nsec=timer.it_interval.tv_nsec=ns%1000000000LL;
  if(timerfd_settime(mFd,0,&timer,NULL)<0)return -errno;
 }
 mPeriodNs=ns;return 0;
}
int NikelYas537::readEvents(sensors_event_t* out,int count){
 if(count<=0)return -EINVAL;Lock lock(&mLock);
 uint64_t ticks;ssize_t got=read(mFd,&ticks,sizeof(ticks));
 if(got<0 && errno!=EAGAIN)return -errno;
 if(!mEnabled || got!=sizeof(ticks))return 0;
 char text[129]={0};int fd=open(RAW,O_RDONLY|O_CLOEXEC);
 ssize_t n=fd<0?-1:TEMP_FAILURE_RETRY(read(fd,text,sizeof(text)-1));
 int error=errno;if(fd>=0)close(fd);
 sensors_event_t event={};
 if(n<=0 || !nikel_parse_yas537(text,n,event.data)){
  if(mErrors++<3)ALOGE("YAS537 measurement rejected bytes=%zd error=%d prefix=%.100s",n,error,text);
  return 0;
 }
 // Stock ABI has no sample timestamp. Use actual completion time; never
 // synthesize missed samples for timer overruns or claim hardware clock sync.
 int64_t now=android::elapsedRealtimeNano();if(now<=mLastNs)return 0;mLastNs=now;
 event.version=sizeof(event);event.sensor=ID_MAGNETIC;event.type=SENSOR_TYPE_MAGNETIC_FIELD;
 event.timestamp=now;event.magnetic.status=SENSOR_STATUS_UNRELIABLE;out[0]=event;return 1;
}
