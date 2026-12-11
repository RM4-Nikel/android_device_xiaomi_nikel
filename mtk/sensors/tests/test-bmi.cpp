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
 assert(out[0]==-100 && out[1]==200 && out[2]==300);
 // Captured native dominant axes in user-confirmed physical poses.
 int portrait[]={0,-8192,0};
 nikel_bmi_accel_map(portrait,nikel_bmi_accel_scale(5),out);
 assert(out[0]==0 && std::fabs(out[1]-9.80665f)<0.0001f && out[2]==0);
 int rightEdgeDown[]={8192,0,0};
 nikel_bmi_accel_map(rightEdgeDown,nikel_bmi_accel_scale(5),out);
 assert(std::fabs(out[0]+9.80665f)<0.0001f && out[1]==0 && out[2]==0);
 assert(nikel_bmi_accel_scale(7)==0);
 // Regression poses measured on the source-built kernel (native register axes).
 const int upright[]={-8192,0,0}, registerRightEdgeDown[]={0,-8192,0}, flat[]={0,0,8192};
 nikel_bmi_register_map(upright,nikel_bmi_accel_scale(5),out);
 assert(std::fabs(out[0])<0.001f && std::fabs(out[1]-9.80665f)<0.001f);
 nikel_bmi_register_map(registerRightEdgeDown,nikel_bmi_accel_scale(5),out);
 assert(std::fabs(out[0]+9.80665f)<0.001f && std::fabs(out[1])<0.001f);
 nikel_bmi_register_map(flat,nikel_bmi_accel_scale(5),out);
 assert(std::fabs(out[2]-9.80665f)<0.001f);
}
