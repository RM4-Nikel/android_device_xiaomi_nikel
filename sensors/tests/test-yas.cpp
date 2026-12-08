#include <cassert>
#include <cmath>
#include "NikelYas537Data.h"
static int feed(NikelYas537Data& d,int type,int code,int value){
 input_event e={};e.type=type;e.code=code;e.value=value;return d.accept(e);
}
int main(){
 NikelYas537Data d;float out[3];
 assert(feed(d,EV_SYN,SYN_REPORT,0)==0);
 feed(d,EV_ABS,ABS_X,-12345);feed(d,EV_ABS,ABS_Y,67890);feed(d,EV_ABS,ABS_Z,-1000);
 assert(feed(d,EV_SYN,SYN_REPORT,0)==0); // No new-measurement marker.
 feed(d,EV_ABS,ABS_RUDDER,1);assert(feed(d,EV_SYN,SYN_REPORT,0)==1);
 d.microtesla(out);assert(std::fabs(out[0]+12.345f)<0.00001f);
 assert(std::fabs(out[1]-67.890f)<0.00001f && out[2]==-1);
 // Unchanged axes are suppressed by input core; retain them across reports.
 feed(d,EV_ABS,ABS_X,20000);feed(d,EV_ABS,ABS_RUDDER,2);
 assert(feed(d,EV_SYN,SYN_REPORT,0)==1);d.microtesla(out);
 assert(out[0]==20 && std::fabs(out[1]-67.890f)<0.00001f);
 feed(d,EV_SYN,SYN_DROPPED,0);feed(d,EV_ABS,ABS_Y,999);
 feed(d,EV_ABS,ABS_RUDDER,3);assert(feed(d,EV_SYN,SYN_REPORT,0)==-1);
 assert(d.raw[1]==67890); // Ignore incomplete frames until resync.
 d.raw[0]=1;d.raw[1]=2;d.raw[2]=3; // Simulated EVIOCGABS snapshot.
 assert(feed(d,EV_SYN,SYN_REPORT,0)==0);
 feed(d,EV_ABS,ABS_RUDDER,4);assert(feed(d,EV_SYN,SYN_REPORT,0)==1);
 d.reset();assert(!d.fresh && !d.dropping && d.raw[0]==0);
}
