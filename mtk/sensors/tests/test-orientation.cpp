#include <cassert>
#include <cmath>
#include "NikelOrientation.h"
static bool near(float a,float b){return std::fabs(a-b)<0.001f;}
int main(){
 float a[]={0,0,9.80665f},out[3];
 const float fields[][3]={{0,30,-40},{-30,0,-40},{0,-30,-40},{30,0,-40}};
 for(int i=0;i<4;++i){assert(nikel_orientation(a,100,fields[i],100,out));assert(near(out[0],i*90));assert(near(out[1],0)&&near(out[2],0));}
 float pitchA[]={0,-4.903325f,8.492808f},pitchB[]={0,25.980762f,15};
 assert(nikel_orientation(pitchA,100,pitchB,100,out));assert(near(out[0],0)&&near(out[1],30)&&near(out[2],0));
 float rollA[]={-4.903325f,0,8.492808f},rollB[]={0,30,0};
 assert(nikel_orientation(rollA,100,rollB,100,out));assert(near(out[0],0)&&near(out[1],0)&&near(out[2],30));
 float zero[]={0,0,0},parallel[]={0,0,40},bad[]={NAN,0,1};
 assert(!nikel_orientation(a,100,fields[0],250000101,out));
 assert(!nikel_orientation(a,101,fields[0],100,out));
 assert(!nikel_orientation(zero,100,fields[0],100,out));
 assert(!nikel_orientation(a,100,parallel,100,out));
 assert(!nikel_orientation(a,100,bad,100,out));
}
