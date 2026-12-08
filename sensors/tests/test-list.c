#include <stddef.h>
#include <assert.h>
#include "sensors.c"
int init_nusensors(hw_module_t const* module, hw_device_t** device) {
    (void)module; (void)device; return -ENOSYS;
}
int main(void) {
 const struct sensor_t *list=NULL;
 const int n=HAL_MODULE_INFO_SYM.get_sensors_list(&HAL_MODULE_INFO_SYM,&list);
 assert(n==6);unsigned int types=0;
 for(int i=0;i<n;i++) {
  assert(list[i].name && list[i].vendor); assert(list[i].maxRange>0);assert(list[i].resolution>0);
  assert(list[i].type>0 && list[i].type<32);types|=1U<<list[i].type;
  for(int j=0;j<i;j++)assert(list[i].handle!=list[j].handle);
 }
 assert(types==((1U<<SENSOR_TYPE_ACCELEROMETER)|(1U<<SENSOR_TYPE_MAGNETIC_FIELD)|
 (1U<<SENSOR_TYPE_ORIENTATION)|(1U<<SENSOR_TYPE_GYROSCOPE)|
 (1U<<SENSOR_TYPE_LIGHT)|(1U<<SENSOR_TYPE_PROXIMITY)));
 return 0;
}
