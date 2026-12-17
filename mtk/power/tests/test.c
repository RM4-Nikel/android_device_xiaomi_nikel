#define _GNU_SOURCE
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <stdarg.h>
static int pulses;
static int ppm=2,cpu=0,writes,fail_cpu,short_cpu,missing,readonly;
static void test_log(const char* fmt,...){(void)fmt;}
static int fake_open(const char* path,int flags,...){
 if(readonly && (flags&O_ACCMODE)==O_WRONLY){errno=EACCES;return -1;}
 if(missing){errno=ENOENT;return -1;}
 if(!strcmp(path,"/sys/devices/system/cpu/cpufreq/interactive/boostpulse"))return 12;
 if(!strcmp(path,"/proc/ppm/mode"))return 10;
 assert(!strcmp(path,"/proc/cpufreq/cpufreq_power_mode"));return 11;
}
static ssize_t fake_read(int fd,void* p,size_t n){
 const char* pp[]={"Low_Power\n","Just_Make\n","Performance\n"};
 const char* cc[]={"Default\n","Low_power_Mode\n","Just_Make_Mode\n","Performance_Mode\n"};
 const char* s=fd==10?pp[ppm]:cc[cpu];size_t len=strlen(s);assert(n>=len);memcpy(p,s,len);return len;
}
static ssize_t fake_write(int fd,const void* p,size_t n){
 char text[32]={0};assert(n<sizeof(text));memcpy(text,p,n);writes++;
 if(fd==12){assert(!strcmp(text,"1\n"));pulses++;return n;}
 if(fd==10){
  if(!strcmp(text,"low_power"))ppm=0;
  else if(!strcmp(text,"just_make"))ppm=1;
  else {assert(!strcmp(text,"performance"));ppm=2;}
 }else{
  assert(fd==11);
  if(fail_cpu){fail_cpu--;errno=EACCES;return -1;}
  assert(text[0]>='0' && text[0]<='3');cpu=text[0]-'0';
  if(short_cpu){short_cpu--;return n-1;}
 }
 return n;
}
static int fake_close(int fd){assert(fd==10 || fd==11 || fd==12);return 0;}
#define open fake_open
#define read fake_read
#define write fake_write
#define close fake_close
static long ms;
static int fake_time(clockid_t id,struct timespec* ts){
 assert(id==CLOCK_MONOTONIC);ts->tv_sec=ms/1000;ts->tv_nsec=ms%1000*1000000;return 0;
}
#define clock_gettime fake_time
#include "../power.c"
int main(void){
 int v=1;power_module_t* m=&HAL_MODULE_INFO_SYM;
 m->init(m);assert(writes==0 && ready);
 m->setInteractive(m,0);m->powerHint(m,POWER_HINT_INTERACTION,NULL);assert(!writes);
 m->setInteractive(m,1);m->powerHint(m,POWER_HINT_INTERACTION,NULL);assert(pulses==1);
 ms=79;m->powerHint(m,POWER_HINT_INTERACTION,&v);assert(pulses==1);
 ms=80;m->powerHint(m,POWER_HINT_INTERACTION,&v);assert(pulses==2);
 m->powerHint(m,POWER_HINT_LOW_POWER,&v);assert(ppm==0 && cpu==1);
 ms=200;m->powerHint(m,POWER_HINT_INTERACTION,NULL);assert(pulses==2);
 m->powerHint(m,(power_hint_t)ALPS_PERFORMANCE,NULL);assert(ppm==0 && cpu==1 && profile==2);
 m->powerHint(m,POWER_HINT_LOW_POWER,NULL);assert(!saver && ppm==2 && cpu==3);
 m->powerHint(m,(power_hint_t)ALPS_BALANCED,NULL);assert(ppm==2 && cpu==0);
 fail_cpu=1;m->powerHint(m,POWER_HINT_LOW_POWER,&v);assert(ppm==2 && cpu==0 && !saver);
 short_cpu=1;m->powerHint(m,POWER_HINT_LOW_POWER,&v);assert(ppm==2 && cpu==0 && !saver);
 m->powerHint(m,(power_hint_t)ALPS_POWER_SAVING,NULL);assert(ppm==0 && cpu==1);
 m->powerHint(m,POWER_HINT_INTERACTION,NULL);assert(pulses==2);
 m->powerHint(m,(power_hint_t)ALPS_BALANCED,NULL);assert(ppm==2 && cpu==0);
 missing=1;m->powerHint(m,POWER_HINT_INTERACTION,NULL);missing=0;
 ms=1199;m->powerHint(m,POWER_HINT_INTERACTION,NULL);assert(pulses==2);
 ms=1200;m->powerHint(m,POWER_HINT_INTERACTION,NULL);assert(pulses==3);
 ready=0;readonly=1;v=writes;assert(ensure_ready()<0);assert(writes==v);readonly=0;
 ready=0;missing=1;assert(ensure_ready()<0);
 m->powerHint(m,(power_hint_t)ALPS_PERFORMANCE,NULL);assert(writes==v);
 puts("PASS: Pie hints, pulse timing, saver, screen, rollback and missing nodes");
}
