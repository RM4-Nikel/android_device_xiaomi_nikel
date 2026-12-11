#include <hardware/sensors.h>
#include <linux/hwmsensor.h>
#include <sys/timerfd.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <dirent.h>
#include <cstring>
#include <cassert>
#include <map>
#include <string>
#include <pthread.h>
#include <stdio.h>
#include <stdarg.h>
#include "NikelBmiFifo.h"
#define ANDROID_SENSORS_H
static bool lease=false,failLease=false;
int NikelBmiFifo::setOrientationEnabled(bool enabled){if(failLease)return -EIO;lease=enabled;return 0;}
bool NikelBmiFifo::getLatestAcceleration(float a[3],int64_t* t){if(!lease)return false;a[0]=a[1]=0;a[2]=9.80665f;*t=1000000000;return true;}
static int nextFd=1000,mode=2,dirIndex=0;
static std::map<int,std::string> paths;
static const char* raw="0 30000 -40000\n";
static int fakeOpen(const char* path,int,...){int fd=nextFd++;paths[fd]=path;return fd;}
static ssize_t fakeRead(int fd,void* out,size_t n){
 if(fd<1000){uint64_t tick=1;memcpy(out,&tick,sizeof(tick));return sizeof(tick);}
 std::string p=paths[fd],value;
 if(p.find("input10/name")!=std::string::npos)value="yas537_cal\n";
 else if(p.find("input11/name")!=std::string::npos)value="yas537_euler\n";
 else if(p.find("rawdata")!=std::string::npos)value=raw;
 else if(p.find("op_mode")!=std::string::npos)value=std::to_string(mode);
 else value="0\n";
 assert(value.size()<=n);memcpy(out,value.data(),value.size());return value.size();
}
static ssize_t fakeWrite(int,const void* p,size_t n){mode=atoi(static_cast<const char*>(p));return n;}
static int fakeClose(int){return 0;}
static int fakeTimerCreate(int,int){return 100;}
static int fakeTimerSet(int,int,const struct itimerspec*,struct itimerspec*){return 0;}
static DIR* fakeOpenDir(const char*){dirIndex=0;return reinterpret_cast<DIR*>(1);}
static struct dirent* fakeReadDir(DIR*){static struct dirent e;if(dirIndex>=2)return NULL;strcpy(e.d_name,dirIndex++?"input11":"input10");return &e;}
static int fakeCloseDir(DIR*){return 0;}
#define open fakeOpen
#define read fakeRead
#define write fakeWrite
#define close fakeClose
#define timerfd_create fakeTimerCreate
#define timerfd_settime fakeTimerSet
#define opendir fakeOpenDir
#define readdir fakeReadDir
#define closedir fakeCloseDir
#include "../NikelYas537.cpp"
int main(){
 NikelYas537 yas(9);sensors_event_t out[4];
 failLease=true;assert(yas.enable(ID_ORIENTATION,1)<0 && mode==2);failLease=false;
 assert(yas.enable(ID_ORIENTATION,1)==0 && lease && mode==1);
 assert(yas.readEvents(out,4)==1 && out[0].type==SENSOR_TYPE_ORIENTATION);
 assert(out[0].data[0]==0); // North, no public magnetic event.
 // A genuine timer tick may complete early relative to the previous read.
 // Do not drop the fastest client's valid sample through a second phase gate.
 assert(yas.readEvents(out,4)==1 && out[0].type==SENSOR_TYPE_ORIENTATION);
 assert(yas.enable(ID_MAGNETIC,1)==0);
 android::elapsedRealtimeNano(); // Advance the fake clock beyond both phase deadlines.
 assert(yas.readEvents(out,1)==1 && out[0].type==SENSOR_TYPE_MAGNETIC_FIELD);
 assert(yas.hasPendingEvents());
 // Malformed next measurement must not erase already queued orientation.
 raw="bad";assert(yas.readEvents(out,1)==1 && out[0].type==SENSOR_TYPE_ORIENTATION);raw="0 30000 -40000\n";
 assert(yas.enable(ID_ORIENTATION,0)==0 && !lease && mode==1);
 android::elapsedRealtimeNano();
 assert(yas.readEvents(out,4)==1 && out[0].type==SENSOR_TYPE_MAGNETIC_FIELD);
 assert(yas.enable(ID_MAGNETIC,0)==0 && mode==2);
 assert(!yas.hasPendingEvents());
}
