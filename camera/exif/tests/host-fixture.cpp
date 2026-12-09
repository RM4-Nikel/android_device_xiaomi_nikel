#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <cassert>
#include <vector>
#include "IBaseExif.h"
#include "Exif.h"
extern "C" int property_get(const char*,char* v,const char* d){strcpy(v,d?d:"");return strlen(v);}
extern "C" int __android_log_print(int,const char*,const char*,...){return 0;}
extern "C" void __android_log_assert(const char*,const char*,const char*,...){abort();}
int main(int argc,char**argv){assert(argc==2);for(int gps=0;gps<=1;++gps){ExifUtils ex;assert(ex.init(gps));std::vector<unsigned char> data(131072,0xa5);exifImageInfo_t im={};im.bufAddr=(uintptr_t)data.data();im.mainWidth=2560;im.mainHeight=1920;exifAPP1Info_t tags={};tags.exposureTime[0]=1;tags.exposureTime[1]=60;tags.fnumber[0]=20;tags.fnumber[1]=10;tags.focalLength[0]=35;tags.focalLength[1]=10;tags.digitalZoomRatio[0]=1;tags.digitalZoomRatio[1]=1;tags.exposureBiasValue[1]=1;tags.orientation=6;tags.isoSpeedRatings=200;strcpy((char*)tags.strMake,"Xiaomi");strcpy((char*)tags.strModel,"Redmi Note 4");strcpy((char*)tags.strDateTime,"2026:12:09 12:00:00");tags.gpsIsOn=gps;tags.gpsLatitudeRef[0]='N';tags.gpsLongitudeRef[0]='E';for(int i=0;i<8;++i){tags.gpsLatitude[i]=1;tags.gpsLongitude[i]=1;tags.gpsTimeStamp[i]=1;}tags.gpsAltitude[1]=1;strcpy((char*)tags.gpsDateStamp,"2026:12:09");unsigned int size=0;assert(ex.exifApp1Make(&im,&tags,&size)==0);assert(size<65536);assert(data[0]==255&&data[1]==216&&data[2]==255&&data[3]==225);assert(memcmp(data.data()+6,"Exif\0\0",6)==0);for(size_t i=size;i<data.size();++i)assert(data[i]==0xa5);char fn[4096];snprintf(fn,sizeof(fn),"%s/gps%d.app1",argv[1],gps);FILE*f=fopen(fn,"wb");assert(f);fwrite(data.data(),1,size,f);fclose(f);ex.uninit();printf("GPS=%d APP1=%u bytes passed\n",gps,size);}return 0;}
