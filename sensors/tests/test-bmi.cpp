#include <cassert>
#include <cmath>
#include "NikelBmiAccelData.h"
int main() {
 const int ranges[]={3,5,8,12}, counts[]={16384,8192,4096,2048};
 for(int i=0;i<4;i++) {
  int raw[]={0,0,counts[i]};float out[3];
  nikel_bmi_accel_map(raw,nikel_bmi_accel_scale(ranges[i]),out);
  assert(std::fabs(out[2]-9.80665f)<0.0001f);
 }
 int raw[]={100,-200,300};float out[3];nikel_bmi_accel_map(raw,1,out);
 assert(out[0]==200 && out[1]==100 && out[2]==300);
 assert(nikel_bmi_accel_scale(7)==0);
}
