#include "abi.h"
#include "wrappers.h"
#include <assert.h>
#include <string.h>
#include <string>
#include <vector>
#include <map>
#include <climits>
static std::string failure;
static int finalized, processed, expectedCount;
static bool corrupt;
static int expectedLuma=2;
extern "C" int get_hht_param(const char*);
static std::vector<const morpho_ImageData*> frames;
static morpho_ImageData* destination;
static std::map<std::string,std::string> properties;
static int hit(const char* name){return failure==name ? -7:0;}
extern "C" int property_get(const char* key,char* value,const char* fallback){auto i=properties.find(key);const char* p=i==properties.end()?fallback:i->second.c_str();strcpy(value,p);return strlen(p);}
static void checkImage(const morpho_ImageData* p){assert(p&&p->width==8&&p->height==4&&p->dat.semi_planar.y&&p->dat.semi_planar.uv);}
static void paint(morpho_ImageData* p){checkImage(p);memset(p->dat.semi_planar.y,0x55,32);memset(p->dat.semi_planar.uv,0xaa,16);if(corrupt)p->width=4;}
extern "C" int morpho_EasyHDR_getBufferSize(int w,int h,const char* f){assert(w==8&&h==4&&!strcmp(f,"YUV420_SEMIPLANAR"));return hit("hdr.size")? -7:128;}
extern "C" int morpho_EasyHDR_initialize(morpho_EasyHDR* p,void* work,int size,int threads,const morpho_EasyHDR_Callback* cb){assert(work&&size==128&&threads==1&&!cb);p->p=(void*)1;return hit("hdr.init");}
extern "C" int morpho_EasyHDR_finalize(morpho_EasyHDR* p){assert(p->p);++finalized;return hit("hdr.final");}
extern "C" int morpho_EasyHDR_setImageFormat(morpho_EasyHDR*,const char* f){assert(!strcmp(f,"YUV420_SEMIPLANAR"));return hit("hdr.format");}
#define HDR_SETTING(name,value,key) extern "C" int name(morpho_EasyHDR*,int n){assert(n==value);return hit(key);}
HDR_SETTING(morpho_EasyHDR_setImageAlignmentStatus,1,"hdr.align")
HDR_SETTING(morpho_EasyHDR_setGhostRemovalStatus,1,"hdr.ghost")
HDR_SETTING(morpho_EasyHDR_setGhostDetectionSensitivityLevel,7,"hdr.sensitivity")
HDR_SETTING(morpho_EasyHDR_setAutoScalingStatus,1,"hdr.scale")
HDR_SETTING(morpho_EasyHDR_setFailSoftMergingStatus,1,"hdr.soft")
extern "C" int morpho_EasyHDR_setFMColorCorrectionLevels(morpho_EasyHDR*,int a,int b){assert(a==8&&b==2);return hit("hdr.color");}
extern "C" int morpho_EasyHDR_merge(morpho_EasyHDR*,morpho_ImageData* output,morpho_ImageData* inputs[],int count){assert(count==expectedCount);for(int i=0;i<count;++i){checkImage(inputs[i]);assert(((uint8_t*)inputs[i]->dat.semi_planar.y)[0]==i+1);}paint(output);return hit("hdr.merge") ? -7:1;}
extern "C" int morpho_EasyHDR_process(morpho_EasyHDR*){++processed;return hit("hdr.process") ? -7:(processed==1?1:0);}
extern "C" int morpho_EasyHDR_getMergeStatus(morpho_EasyHDR*){return 2;}
extern "C" int morpho_ImageStabilizer4_getBufferSize(int w,int h,int n,const char* f){assert(w==8&&h==4&&n==expectedCount&&!strcmp(f,"YUV420_SEMIPLANAR"));return hit("hht.size")?-7:128;}
extern "C" int morpho_ImageStabilizer4_initialize(NikelHhtContext* p,void* work,int size,int w,int h){assert(work&&size==128&&w==8&&h==4);p->impl=(void*)1;return hit("hht.init");}
extern "C" int morpho_ImageStabilizer4_finalize(NikelHhtContext* p){assert(p->impl);for(auto f:frames)checkImage(f);++finalized;return hit("hht.final");}
extern "C" int morpho_ImageStabilizer4_setCoreSetting(NikelHhtContext*,int cores,int mask){assert(cores==5&&mask==31);return hit("hht.cores");}
extern "C" int morpho_ImageStabilizer4_setImageFormat(NikelHhtContext*,const char* f){assert(!strcmp(f,"YUV420_SEMIPLANAR"));return hit("hht.format");}
extern "C" int morpho_ImageStabilizer4_setNumberOfMergeImages(NikelHhtContext*,int n){assert(n==expectedCount);return hit("hht.count");}
#define HHT_SETTING(name,value,key) extern "C" int name(NikelHhtContext*,int n){assert(n==value);return hit(key);}
HHT_SETTING(morpho_ImageStabilizer4_setObjBlurCorrectionLevel,1,"hht.blur")
HHT_SETTING(morpho_ImageStabilizer4_setLumaNoiseReductionLevel,expectedLuma,"hht.luma")
HHT_SETTING(morpho_ImageStabilizer4_setChromaNoiseReductionLevel,4,"hht.chroma")
HHT_SETTING(morpho_ImageStabilizer4_setRemoveSpikeNoiseLevel,32,"hht.spike")
HHT_SETTING(morpho_ImageStabilizer4_setGain,110,"hht.gain")
HHT_SETTING(morpho_ImageStabilizer4_setGamma,90,"hht.gamma")
HHT_SETTING(morpho_ImageStabilizer4_setSharpnessEnhanceLevel,400,"hht.sharp")
extern "C" int morpho_ImageStabilizer4_start(NikelHhtContext*,morpho_ImageData* output,int count){assert(count==expectedCount);checkImage(output);destination=output;return hit("hht.start");}
extern "C" int morpho_ImageStabilizer4_addImage(NikelHhtContext*,morpho_ImageData* input){checkImage(input);frames.push_back(input);return hit("hht.add");}
extern "C" int morpho_ImageStabilizer4_getResult(NikelHhtContext*){assert(frames.size()==size_t(expectedCount));for(int i=0;i<expectedCount;++i){checkImage(frames[i]);assert(((uint8_t*)frames[i]->dat.semi_planar.y)[0]==i+1);for(int j=0;j<i;++j)assert(frames[i]!=frames[j]);}paint(destination);return hit("hht.result");}
extern "C" int morpho_ImageStabilizer4_reset(NikelHhtContext*){for(auto f:frames)checkImage(f);return hit("hht.reset");}
static void init(uint8_t (&data)[3][48],int n){for(int i=0;i<3;++i)memset(data[i],i+1,48);expectedCount=n;finalized=processed=0;frames.clear();destination=nullptr;corrupt=false;}
static bool painted(const uint8_t* p){for(int i=0;i<48;++i)if(p[i]!=(i<32?0x55:0xaa))return false;return true;}
int main(){uint8_t data[3][48];
for(int n:{2,3}){failure="";init(data,n);assert(HDR_Function(n,data[0],data[1],data[2],4,8)==1);assert(painted(data[0])&&finalized==1&&processed==2);}
for(const char* fail:{"hdr.size","hdr.init","hdr.format","hdr.align","hdr.ghost","hdr.sensitivity","hdr.scale","hdr.soft","hdr.color","hdr.merge","hdr.process","hdr.final"}){failure=fail;init(data,3);assert(HDR_Function(3,data[0],data[1],data[2],4,8)==0);assert(finalized==((failure=="hdr.size"||failure=="hdr.init")?0:1));if(failure!="hdr.final")assert(data[0][0]==1);}
failure="";init(data,3);corrupt=true;assert(HDR_Function(3,data[0],data[1],data[2],4,8)==0&&data[0][0]==1&&finalized==1);
assert(HDR_Function(4,data[0],data[1],data[2],4,8)==-1);assert(HDR_Function(3,nullptr,data[1],data[2],4,8)==-1);assert(HDR_Function(3,data[0],data[1],data[2],3,8)==-1);assert(HDR_Function(3,data[0],data[1],data[2],INT_MAX-1,INT_MAX-1)==-1);
for(int n:{1,2,3}){failure="";init(data,n);assert(PhotoSolid_Function(data[0],data[0]+32,data[1],data[1]+32,data[2],data[2]+32,8,4,0,12,n,5,2)==0);assert(painted(data[0])&&finalized==1);}
for(const char* fail:{"hht.size","hht.init","hht.cores","hht.format","hht.count","hht.blur","hht.luma","hht.chroma","hht.spike","hht.gain","hht.gamma","hht.sharp","hht.start","hht.add","hht.result","hht.reset","hht.final"}){failure=fail;init(data,3);assert(PhotoSolid_Function(data[0],data[0]+32,data[1],data[1]+32,data[2],data[2]+32,8,4,0,12,3,5,2)==-1);assert(finalized==((failure=="hht.size"||failure=="hht.init")?0:1));if(failure!="hht.final")assert(data[0][0]==1);}
failure="";init(data,3);corrupt=true;assert(PhotoSolid_Function(data[0],data[0]+32,data[1],data[1]+32,data[2],data[2]+32,8,4,0,12,3,5,2)==-1&&data[0][0]==1);
failure="";properties["persist.camera.hht.luma"]="9";expectedLuma=9;init(data,3);assert(PhotoSolid_Function(data[0],data[0]+32,data[1],data[1]+32,data[2],data[2]+32,8,4,0,12,3,5,2)==0);
properties["persist.camera.hht.luma"]="-3";expectedLuma=-3;init(data,3);assert(PhotoSolid_Function(data[0],data[0]+32,data[1],data[1]+32,data[2],data[2]+32,8,4,0,12,3,5,2)==0);
assert(get_hht_param("luma")==-3);properties.clear();assert(get_hht_param("luma")==0&&get_hht_param(nullptr)==0);std::string longKey(100,'x');assert(get_hht_param(longKey.c_str())==0);expectedLuma=2;

assert(PhotoSolid_Function(data[0],data[0]+32,nullptr,data[1]+32,data[2],data[2]+32,8,4,0,12,3,5,2)==-1);
}
