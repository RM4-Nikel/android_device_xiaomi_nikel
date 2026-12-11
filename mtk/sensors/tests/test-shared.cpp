#include <hardware/sensors.h>
#include <linux/hwmsensor.h>
#include <sys/timerfd.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <cstring>
#include <cassert>
#include <cmath>
#include <map>
#include <string>
#include <deque>
#include <vector>
#include <pthread.h>
#include <stdio.h>
#include <stdarg.h>
#define ANDROID_SENSORS_H
static std::map<int,std::string> paths;
static std::map<std::string,int> controls;
static std::string ring,failPath;
static int fakeFd=1000,timerFd=100;
static std::string key(const char* p){return std::string(p).substr(std::string(p).find_last_of('/')+1);}
static int fakeOpen(const char* path,int,...){int fd=fakeFd++;paths[fd]=key(path);return fd;}
static ssize_t fakeRead(int fd,void* out,size_t n){
 if(fd<1000){uint64_t ticks=1;memcpy(out,&ticks,sizeof(ticks));return sizeof(ticks);}
 std::string value=paths[fd]=="bmi_ring_buf"?ring:std::to_string(controls[paths[fd]])+"\n";
 assert(value.size()<=n);memcpy(out,value.data(),value.size());if(paths[fd]=="bmi_ring_buf")ring.clear();return value.size();
}
static ssize_t fakeWrite(int fd,const void* text,size_t n){
 if(paths[fd]==failPath){errno=EIO;return -1;}
 controls[paths[fd]]=atoi(static_cast<const char*>(text));return n;
}
static int fakeClose(int){return 0;}
static int fakeTimerCreate(int,int){return timerFd++;}
static int fakeTimerSet(int,int,const struct itimerspec*,struct itimerspec*){return 0;}
#define open fakeOpen
#define read fakeRead
#define write fakeWrite
#define close fakeClose
#define timerfd_create fakeTimerCreate
#define timerfd_settime fakeTimerSet
#include "../NikelBmiFifo.cpp"
int main(){
 controls["acc_odr"]=9;controls["gyro_odr"]=8;controls["gyro_range"]=2;
 controls["fifo_watermark"]=128;
 NikelBmiFifo acc(9.80665f/8192),gyro(0,true);
 assert(acc.enable(1)==0 && controls["fifo_data_sel"]==1);
 assert(gyro.enable(1)==0 && controls["fifo_data_sel"]==3 && controls["gyro_range"]==0);
 sensors_event_t a[4],g[4];
 ring="0 -8192 0 100 -200 300 10000000\n";
 assert(acc.readEvents(a,4)==1);assert(gyro.hasPendingEvents());assert(gyro.readEvents(g,4)==1);
 assert(a[0].type==SENSOR_TYPE_ACCELEROMETER && a[0].data[1]>9.8f);
 assert(g[0].type==SENSOR_TYPE_GYROSCOPE && g[0].data[0]<0 && g[0].data[1]>0);
 assert(a[0].timestamp==g[0].timestamp);
 assert(acc.enable(0)==0 && controls["accactive"]==1 && controls["fifo_data_sel"]==3);
 ring="0 -8192 0 400 500 600 10000000\n";
 assert(gyro.readEvents(g,4)==1);assert(!acc.hasPendingEvents());
 assert(gyro.enable(0)==0 && controls["accactive"]==0 && controls["gyroactive"]==0);
 assert(controls["fifo_watermark"]==128 && controls["acc_odr"]==9 && controls["gyro_range"]==2);
 assert(acc.enable(1)==0);
 failPath="gyro_odr";assert(gyro.enable(1)<0);failPath.clear();
 assert(controls["fifo_data_sel"]==1 && controls["accactive"]==1);
 assert(gyro.enable(1)==0);assert(gyro.enable(0)==0);
 assert(controls["fifo_data_sel"]==1 && controls["accactive"]==1);
 assert(acc.enable(0)==0);
 assert(NikelBmiFifo::setOrientationEnabled(true)==0);
 assert(controls["accactive"]==1);
 ring="0 -8192 0 0 0 0 10000000\n";
 assert(acc.readEvents(a,4)==0); // Internal dependency must not leak public events.
 float gravity[3];int64_t stamp=0;
 assert(NikelBmiFifo::getLatestAcceleration(gravity,&stamp));
 assert(gravity[1]>9.8 && stamp>0);
 assert(acc.enable(1)==0);
 assert(NikelBmiFifo::setOrientationEnabled(false)==0 && controls["accactive"]==1);
 assert(acc.enable(0)==0 && controls["accactive"]==0);
 assert(!NikelBmiFifo::getLatestAcceleration(gravity,&stamp));
 for(int r=0;r<5;++r)assert(std::fabs(nikel_bmi_gyro_scale(r)*32768-(2000.0f/(1<<r))*3.14159265f/180)<0.00001f);
 assert(nikel_bmi_gyro_scale(-1)==0 && nikel_bmi_gyro_scale(5)==0);
}
