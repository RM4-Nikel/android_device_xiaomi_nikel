#!/usr/bin/env python3
"""Actual capture command bodies with failure-injected pipeline providers."""
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[1]
def body(cls):
    s=(r/'morpho/shots'/(cls+'.cpp')).read_text();a=s.index('bool\n'+cls+'::\nonCmd_capture()');j=s.index('{',a);i=j+1;depth=1
    while depth:
        if s[i]=='{':depth+=1
        elif s[i]=='}':depth-=1
        i+=1
    return s[a:i]
code=r"""
#include <memory>
#include <vector>
#include <future>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#define CAM_TRACE_NAME(...) ((void)0)
#define MY_LOGE(...) ((void)0)
#define LOG_TAG "test"
using MINT32=int;using MUINT8=uint8_t;using MBOOL=bool;using status_t=int;
constexpr int OK=0,MTRUE=1,MFALSE=0,eShotMode_HdrShot=6;
constexpr int MTK_3A_AE_CAP_PARAM=0x30002,MTK_FOCUS_PAUSE=0x3000c,MTK_CONTROL_SCENE_MODE=0x10010,MTK_CONTROL_SCENE_MODE_HDR=18;
namespace NS3Av3 {struct CaptureParam_T{uint32_t values[9];};}
template<class T>using Vector=std::vector<T>;template<class T>struct Type2Type{};
namespace android {template<class T>struct sp:std::shared_ptr<T>{sp(){}sp(T*p):std::shared_ptr<T>(p){}sp&operator=(T*p){this->reset(p);return *this;}};}
using android::sp;
struct IMetadata {struct Memory{std::vector<char>data;void resize(size_t n){data.resize(n);}char*editArray(){return data.data();}};struct IEntry{int key,value=-1;IEntry(int k):key(k){}int tag(){return key;}void push_back(Memory,Type2Type<Memory>){value=36;}void push_back(uint8_t v,Type2Type<uint8_t>){value=v;}};std::map<int,int> values;void update(int tag,IEntry e){values[tag]=e.value;}};
struct SettingSet{IMetadata appSetting,halSetting;};
static std::string fail;static int allocated=0,flushes=0,restores=0;
struct ZsdSelector{};struct StreamBufferProvider{void setSelector(ZsdSelector*p){++restores;delete p;}};struct Consumer{sp<StreamBufferProvider>promote(){if(fail=="provider")return {};return sp<StreamBufferProvider>(new StreamBufferProvider);}};
struct Pipeline{void waitUntilDrainedAndFlush(){++flushes;}};
struct Info{int getMaxBufNum(){return 1;}int getMinInitBufNum(){return 1;}};
struct BufferPoolImp{BufferPoolImp(sp<Info>){++allocated;}~BufferPoolImp(){--allocated;}int allocateBuffer(const char*,int,int){return fail=="pool"?-1:0;}};
struct IImageBuffer{};
struct Job {int count=0,clears=0;void clear(){count=0;++clears;}void setSourceCnt(int n){count=n;}};
struct Base {
 enum {SETTING_FLASH_ACQUIRE=1,SETTING_HDR=2};int mFrameCount=3,mCapReqNo=0,type=2,selected=0,submitted=0,finished=0,ended=0;
 struct{IMetadata mAppSetting,mHalSetting;}mShotParam;
 Consumer mpConsumer;sp<Pipeline>mpPipeline;sp<Info>mpInfo_Jpeg=sp<Info>(new Info);sp<BufferPoolImp>mpJpegPool;Job mEncJob;std::vector<std::future<int>>mvFutures;std::vector<int>prefixes;
 void decideSettingType(int&t){t=type;}void beginCapture(int){}
 int updateCaptureParams(int n,Vector<NS3Av3::CaptureParam_T>&v){if(fail=="3a")return -1;v.resize(n+2);return 0;}
 bool applyRawBufferSettings(Vector<SettingSet>v,int n){prefixes.push_back(v.size());assert(n==mFrameCount);for(size_t i=0;i<v.size();++i){assert(v[i].halSetting.values.at(MTK_FOCUS_PAUSE)==(i?1:0));assert(v[i].halSetting.values.at(MTK_3A_AE_CAP_PARAM)==36);assert(v[i].appSetting.values.at(MTK_CONTROL_SCENE_MODE)==18);}return fail!="settings";}
 bool createStreams(int n){assert(n==mFrameCount);return fail!="streams";}
 bool constructCapturePipeline(){mpPipeline=sp<Pipeline>(new Pipeline);return fail!="pipeline";}
 int getSelectorData(IMetadata&,IMetadata&,sp<IImageBuffer>&buf){if(fail=="selector")return -1;++selected;buf=new IImageBuffer;return 0;}
 int submitCaptureSetting(IMetadata,IMetadata){++submitted;return fail=="submit"?-1:0;}
 void endCapture(){++ended;if(fail!="callbacks")mvFutures.push_back(std::async(std::launch::async,[]{return fail=="encode"?-1:0;}));}
 void finishCapture(){++finished;}
};
struct MorphoHdrShot:Base{int getShotMode(){return 18;}bool captureFromSensor(){assert(false);return false;}bool onCmd_capture();};struct MorphoHhtShot:Base{bool onCmd_capture();};
"""+body('MorphoHdrShot')+body('MorphoHhtShot')+r"""
template<class Shot>void test(){for(int count:{1,2,3})for(int type:{2,3}){fail="";Shot s;s.type=type;s.mFrameCount=count;int old=restores;assert(s.onCmd_capture());assert(s.selected==count&&s.submitted==count&&s.mCapReqNo==count&&s.ended==1&&s.finished==1&&s.mEncJob.count==0&&restores==old+1);if(type==2){assert(s.prefixes.size()==size_t(count+2));for(int i=0;i<count+2;++i)assert(s.prefixes[i]==i+1);}else assert(s.prefixes.empty());}
for(const char*stage:{"provider","3a","settings","streams","pool","pipeline","selector","submit","callbacks","encode"}){fail=stage;{Shot s;assert(!s.onCmd_capture());assert(s.finished==1&&s.mEncJob.count==0&&s.mvFutures.empty());fail="";assert(s.onCmd_capture());assert(s.finished==2&&s.mvFutures.empty());}assert(allocated==0);}
for(int n:{0,-1,4}){fail="";Shot s;s.mFrameCount=n;assert(!s.onCmd_capture()&&s.finished==1);}}
int main(){test<MorphoHdrShot>();test<MorphoHhtShot>();}
"""
with tempfile.TemporaryDirectory(prefix='morpho-capture-') as tmp:
    p=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';p.write_text(code)
    subprocess.run(['g++','-std=gnu++11','-pthread','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS: actual HDR/HHT capture commands; request prefixes/delay exclusion, frame submission, async result, cleanup and injected failures. Mock pipeline/callback provider; not real camera validation.')
