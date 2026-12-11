/*
 * Copyright (C) 2012 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
/* Nikel CM13 adapter of ALPS Legacy PowerHAL. See validation audit. */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#define LOG_TAG "NikelPowerHAL"
#include <cutils/log.h>
#include <hardware/hardware.h>
#include <hardware/power.h>

#define PPM_PATH "/proc/ppm/mode"
#define CPU_PATH "/proc/cpufreq/cpufreq_power_mode"
#define ALPS_POWER_SAVING 0x101
#define ALPS_PERFORMANCE 0x102
#define ALPS_BALANCED 0x103
static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
static int ready,profile=1,saver;
static unsigned failures;
struct modes { int ppm,cpu; };
static const char* const ppm_names[]={"low_power","just_make","performance"};
static const char* const cpu_names[]={"Default","Low_power_Mode","Just_Make_Mode","Performance_Mode"};

static int read_mode(const char* path,int cpu,int* value) {
 char text[128]={0},token[32];int i,fd=open(path,O_RDONLY|O_CLOEXEC);
 if(fd<0)return -errno;
 ssize_t n=TEMP_FAILURE_RETRY(read(fd,text,sizeof(text)-1));int err=n<0?-errno:0;close(fd);
 if(err)return err;
 if(n<=0 || sscanf(text,"%31s",token)!=1)return -EINVAL;
 for(i=0;i<(cpu?4:3);++i)if(!strcasecmp(token,cpu?cpu_names[i]:ppm_names[i])){*value=i;return 0;}
 return -EINVAL;
}
static int read_modes(struct modes* m) {
 int err=read_mode(PPM_PATH,0,&m->ppm);
 return err?err:read_mode(CPU_PATH,1,&m->cpu);
}
static int write_node(const char* path,const char* value) {
 int fd=open(path,O_WRONLY|O_CLOEXEC);if(fd<0)return -errno;
 size_t len=strlen(value);ssize_t n=TEMP_FAILURE_RETRY(write(fd,value,len));
 int err=n<0?-errno:((size_t)n==len?0:-EIO);close(fd);return err;
}
static int write_cpu(int mode) {
 char text[8];snprintf(text,sizeof(text),"%d\n",mode);return write_node(CPU_PATH,text);
}
static void report_error(const char* operation,int err) {
 if(failures++<4)ALOGE("%s failed: %d",operation,err);
}
static int ensure_ready(void) {
 struct modes m;int err;
 if(ready)return 0;
 err=read_modes(&m);
 if(err){report_error("read supported policy nodes",err);return err;}
 /* A partial installation without matching init/policy must not advertise
  * profiles that system_server cannot apply. Opening does not change policy. */
 {
  int fd=open(PPM_PATH,O_WRONLY|O_CLOEXEC);
  if(fd<0){err=-errno;report_error("PPM write access",err);return err;}close(fd);
  fd=open(CPU_PATH,O_WRONLY|O_CLOEXEC);
  if(fd<0){err=-errno;report_error("CPU write access",err);return err;}close(fd);
 }
 ready=1;ALOGI("native MT6797 policies available; initial PPM=%s CPU=%s",ppm_names[m.ppm],cpu_names[m.cpu]);return 0;
}
static int apply_policy(int selected,int low_power) {
 struct modes old,want;int err,rollback;
 if((err=ensure_ready()) || (err=read_modes(&old)))return err;
 if(low_power || selected==0){want.ppm=0;want.cpu=1;}
 else if(selected==2){want.ppm=2;want.cpu=3;}
 else {want.ppm=2;want.cpu=0;} /* Verified normal policy, not permanent boost. */
 if(old.ppm==want.ppm && old.cpu==want.cpu)return 0;
 err=old.ppm==want.ppm?0:write_node(PPM_PATH,ppm_names[want.ppm]);
 if(!err && old.cpu!=want.cpu)err=write_cpu(want.cpu);
 if(!err){
  struct modes actual;err=read_modes(&actual);
  if(!err && (actual.ppm!=want.ppm || actual.cpu!=want.cpu))err=-EIO;
 }
 if(err){
  /* Restore both live values even after a partial/ambiguous proc write. */
  rollback=write_cpu(old.cpu);if(rollback)report_error("CPU rollback",rollback);
  rollback=write_node(PPM_PATH,ppm_names[old.ppm]);if(rollback)report_error("PPM rollback",rollback);
  return err;
 }
 ALOGI("policy profile=%d saver=%d PPM=%s CPU=%d",selected,low_power,ppm_names[want.ppm],want.cpu);return 0;
}
static void power_init(struct power_module* module) {
 (void)module;pthread_mutex_lock(&lock);ensure_ready();pthread_mutex_unlock(&lock);
}
static void power_interactive(struct power_module* module,int on) {
 (void)module;(void)on; /* Framework autosuspend and existing governors retain ownership. */
}
static void power_hint(struct power_module* module,power_hint_t hint,void* data) {
 int next_profile,next_saver,err;(void)module;
 pthread_mutex_lock(&lock);next_profile=profile;next_saver=saver;
 switch((int)hint){
 case POWER_HINT_LOW_POWER:
  if(!data || (*(int*)data!=0 && *(int*)data!=1))goto done;
  next_saver=*(int*)data;break;
 case POWER_HINT_SET_PROFILE:
  if(!data || *(int*)data<0 || *(int*)data>2)goto done;
  next_profile=*(int*)data;break;
 case ALPS_POWER_SAVING:next_profile=0;break;
 case ALPS_PERFORMANCE:next_profile=2;break;
 case ALPS_BALANCED:next_profile=1;break;
 default:goto done;
 }
 err=apply_policy(next_profile,next_saver);
 if(!err){profile=next_profile;saver=next_saver;}else report_error("apply policy",err);
 done:pthread_mutex_unlock(&lock);
}
static int power_feature(struct power_module* module,feature_t feature) {
 int result=0;(void)module;
 if(feature!=POWER_FEATURE_SUPPORTED_PROFILES)return 0;
 pthread_mutex_lock(&lock);if(!ensure_ready())result=3;pthread_mutex_unlock(&lock);return result;
}
static struct hw_module_methods_t methods={.open=NULL};
struct power_module HAL_MODULE_INFO_SYM={
 .common={.tag=HARDWARE_MODULE_TAG,.module_api_version=POWER_MODULE_API_VERSION_0_2,
 .hal_api_version=HARDWARE_HAL_API_VERSION,.id=POWER_HARDWARE_MODULE_ID,
 .name="Nikel ALPS MT6797 Power HAL",.author="The Android Open Source Project / Nikel",
 .methods=&methods},
 .init=power_init,.setInteractive=power_interactive,.powerHint=power_hint,.getFeature=power_feature,
};
