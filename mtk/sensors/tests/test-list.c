#include <stddef.h>
#include <assert.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
static int testRange=5, testGyroRange=0, gyroFd=0;
static int fake_open(const char* path,int flags,...) {
 (void)flags;
 if(strcmp(path,"/sys/bus/platform/drivers/gyroscope/gyro_range")==0){gyroFd=1;return 43;}
 assert(strcmp(path,"/sys/bus/platform/drivers/gsensor/acc_range")==0);gyroFd=0;return 42;
}
static ssize_t fake_read(int fd,void* data,size_t size) {
 assert(fd==42 || fd==43);return snprintf(data,size,"%d\n",gyroFd?testGyroRange:testRange);
}
static int fake_close(int fd){assert(fd==42 || fd==43);return 0;}
#define open fake_open
#define read fake_read
#define close fake_close
#include "sensors.c"
int init_nusensors(hw_module_t const* module, hw_device_t** device) {
    (void)module; (void)device; return -ENOSYS;
}
int main(void) {
 const struct sensor_t *list=NULL;
 const int n=HAL_MODULE_INFO_SYM.get_sensors_list(&HAL_MODULE_INFO_SYM,&list);
 assert(n==6);unsigned int types=0;
 assert(sSensorList[ACCELEROMETER_NUM].maxRange>39.22f && sSensorList[ACCELEROMETER_NUM].maxRange<39.23f);
 const int ranges[]={3,5,8,12};
 for(int k=0;k<4;k++){
  testRange=ranges[k];HAL_MODULE_INFO_SYM.get_sensors_list(&HAL_MODULE_INFO_SYM,&list);
  assert(sSensorList[ACCELEROMETER_NUM].resolution==nikel_bmi_accel_scale(testRange));
  assert(sSensorList[ACCELEROMETER_NUM].maxRange==32768.0f*nikel_bmi_accel_scale(testRange));
 }

 for(int r=0;r<5;++r){
  testGyroRange=r;HAL_MODULE_INFO_SYM.get_sensors_list(&HAL_MODULE_INFO_SYM,&list);
  int found=0;
  for(int i=0;i<n;++i) {
   if(list[i].type==SENSOR_TYPE_GYROSCOPE) {
    assert(list[i].resolution==nikel_bmi_gyro_scale(0));
    assert(list[i].maxRange==32768.0f*nikel_bmi_gyro_scale(0));found++;
   }
   if(list[i].type==SENSOR_TYPE_MAGNETIC_FIELD) {
    assert(list[i].maxRange==MAGNETOMETER_RANGE);
    assert(list[i].resolution==MAGNETOMETER_RESOLUTION);
   }
  }
  assert(found==1);
 }
 for(int i=0;i<n;i++) {
#ifdef NIKEL_PIE_SENSOR_API
  if(list[i].type==SENSOR_TYPE_PROXIMITY)
   assert(list[i].flags==(SENSOR_FLAG_ON_CHANGE_MODE|SENSOR_FLAG_WAKE_UP));
  if(list[i].type==SENSOR_TYPE_LIGHT)
   assert(list[i].flags==SENSOR_FLAG_ON_CHANGE_MODE);
#endif
  assert(list[i].name && list[i].vendor); assert(list[i].maxRange>0);assert(list[i].resolution>0);
  assert(list[i].type>0 && list[i].type<32);types|=1U<<list[i].type;
  for(int j=0;j<i;j++)assert(list[i].handle!=list[j].handle);
 }
 assert(types==((1U<<SENSOR_TYPE_ACCELEROMETER)|(1U<<SENSOR_TYPE_MAGNETIC_FIELD)|
 (1U<<SENSOR_TYPE_ORIENTATION)|(1U<<SENSOR_TYPE_GYROSCOPE)|
 (1U<<SENSOR_TYPE_LIGHT)|(1U<<SENSOR_TYPE_PROXIMITY)));
 return 0;
}
