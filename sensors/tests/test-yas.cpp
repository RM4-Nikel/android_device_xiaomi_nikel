#include <cassert>
#include <cmath>
#include <cstring>
#include "NikelYas537Data.h"
int main(){
 float out[3];const char* good="-12345 67890 -1000\n";
 assert(nikel_parse_yas537(good,strlen(good),out));
 assert(std::fabs(out[0]+12.345f)<0.00001f && std::fabs(out[1]-67.89f)<0.00001f && out[2]==-1);
 const char* bad[]={"","1 2","1 2 3 4","1 2 x","2147483648 2 3","-2147483649 2 3","1x 2 3","999999999999999999999999 2 3"};
 for(unsigned i=0;i<sizeof(bad)/sizeof(bad[0]);++i)assert(!nikel_parse_yas537(bad[i],strlen(bad[i]),out));
 assert(!nikel_parse_yas537("1 2 3\0x",7,out));
 assert(nikel_parse_yas537("0 0 0",5,out));assert(out[0]==0 && out[1]==0 && out[2]==0);
}
