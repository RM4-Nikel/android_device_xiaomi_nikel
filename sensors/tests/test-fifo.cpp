#include <cassert>
#include <cstring>
#include "NikelBmiFifoData.h"
int main() {
 std::vector<NikelBmiFrame> frames;
 const char* good="-32768 0 32767 1 -2 3 5000000\n10 20 30 -1 0 1 10000000\n";
 assert(nikel_parse_bmi_ring(good,strlen(good),&frames));assert(frames.size()==2);
 assert(frames[0].accel[0]==-32768 && frames[0].accel[2]==32767);
 assert(frames[1].intervalNs==10000000);
 const char* bad[]={"1 2 3", "1 2 3 4 5 6 0", "32768 0 0 0 0 0 5000000",
 "1 2 3 4 5 6 999999999999999999999999", "1 2 3 4 5 6 50000001 2 3 4 5 6 5000000",
 "1 2 3 4 5 6 5000000x", "1 2 3 4 5 6 -5000000"};
 for(auto s:bad){assert(!nikel_parse_bmi_ring(s,strlen(s),&frames));assert(frames.empty());}
 assert(nikel_parse_bmi_ring("",0,&frames) && frames.empty());
 const char embedded[]={ '1',0,'2' };assert(!nikel_parse_bmi_ring(embedded,sizeof(embedded),&frames));
 std::string huge(4097,' ');assert(!nikel_parse_bmi_ring(huge.data(),huge.size(),&frames));
}
