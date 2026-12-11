#!/usr/bin/env python3
"""Actual non-ZSD capture orchestration with failed providers and async completion."""
from pathlib import Path
import subprocess,tempfile,os
r=Path(__file__).resolve().parents[1]
s=(r/'morpho/shots/MorphoHdrShot.cpp').read_text();a=s.index('bool MorphoHdrShot::captureFromSensor()');j=s.index('{',a);i=j+1;depth=1
while depth:
 depth+=(s[i]=='{')-(s[i]=='}');i+=1
body=s[a:i]
code=r'''
#include <memory>
#include <vector>
#include <future>
#include <map>
#include <string>
#include <cassert>
#include <cstring>
#include <cstdint>
#define LOG_TAG "test"
using MINT32=int;using MUINT32=unsigned;using MINT=int;
const int OK=0,eTransform_ROT_90=1,SENSOR_SCENARIO_ID_NORMAL_CAPTURE=1;
const int eSTREAMID_IMAGE_PIPE_RAW_OPAQUE=1,eSTREAMTYPE_IMAGE_INOUT=1,eBUFFER_USAGE_SW_READ_OFTEN=1,eBUFFER_USAGE_HW_CAMERA_READWRITE=2,MTK_3A_AE_CAP_PARAM=0x30002,MTK_HAL_REQUEST_SENSOR_SIZE=0x1000;
struct MSize{int w=0,h=0;MSize(){}MSize(int a,int b):w(a),h(b){}};
template<class T>using Vector=std::vector<T>;template<class T>struct Type2Type{};
template<class T>struct sp:std::shared_ptr<T>{sp(){}sp(T*p):std::shared_ptr<T>(p){}sp&operator=(T*p){this->reset(p);return *this;}void clear(){this->reset();}};
struct Mutex{struct Autolock{Autolock(Mutex&){}};};
struct CaptureParam_T{unsigned exposure=0,rest[8]={};};
struct IMetadata{std::map<int,unsigned> values;struct Memory{std::vector<char>b;void resize(size_t n){b.resize(n);}char*editArray(){return b.data();}};struct IEntry{int key;unsigned value=0;IEntry(int k):key(k){}int tag(){return key;}void push_back(Memory b,Type2Type<Memory>){assert(b.b.size()==36);memcpy(&value,b.b.data(),4);}void push_back(MSize,Type2Type<MSize>){value=1;}};void update(int k,IEntry e){values[k]=e.value;}};
std::string fail;int submitted=0,finished=0,flushed=0,expected=0,created=0;
struct Info{int getMaxBufNum(){return 3;}int getMinInitBufNum(){return 1;}};
struct BufferPoolImp{BufferPoolImp(sp<Info>){++created;}~BufferPoolImp(){--created;}int allocateBuffer(const char*,int,int){return fail=="pool"?-1:0;}};
struct MorphoMetadataListener{template<class T>MorphoMetadataListener(T*){}};
struct ResultProcessor{void registerListener(int a,int b,bool,sp<MorphoMetadataListener>){assert(a==0&&b==expected);}};
struct WeakProcessor{sp<ResultProcessor>promote(){return fail=="processor"?sp<ResultProcessor>():sp<ResultProcessor>(new ResultProcessor);}};
struct Pipeline{void waitUntilDrainedAndFlush(){++flushed;}WeakProcessor getResultProcessor(){return {};}
 int submitSetting(int n,IMetadata&,IMetadata&hal){assert(n==submitted);assert(hal.values.at(MTK_3A_AE_CAP_PARAM)==unsigned(100+n));++submitted;return fail=="submit"?-1:0;}};
struct HwInfoHelper{HwInfoHelper(int){}bool updateInfos(){return fail!="helper";}bool getSensorSize(unsigned,MSize&s){s={4208,3120};return true;}bool getSensorFps(unsigned,int&f){f=30;return true;}bool queryPixelMode(unsigned,int,unsigned&m){m=1;return true;}bool getImgoFmt(unsigned,int&f){f=1;return fail!="format";}bool alignPass1HwLimitation(unsigned,int,bool,MSize&,size_t&s){s=5264;return true;}};
sp<Info>createRawImageStreamInfo(const char*,int,int,int n,int,int,int,MSize,size_t){assert(n==expected);return fail=="raw"?sp<Info>():sp<Info>(new Info);}
struct MorphoHdrShot{
 struct ResultSet_T{unsigned requestNo;};struct Results:std::map<int,ResultSet_T>{void add(int k,ResultSet_T v){emplace(k,v);}}mResultMetadataSetMap;
 struct{unsigned mu4Transform=0;int mi4PictureHeight=1920,mi4PictureWidth=2560;IMetadata mAppSetting,mHalSetting;}mShotParam;
 struct Job{void clear(){}void setSourceCnt(int n){assert(n==expected);}}mEncJob;
 sp<Info>mpConsumer,mpInfo_FullRaw,mpInfo_ResizedRaw,mpInfo_Jpeg=sp<Info>(new Info);
 sp<BufferPoolImp>mpJpegPool;sp<Pipeline>mpPipeline;sp<MorphoMetadataListener>mpMetadataListener;Mutex mResultMetadataSetLock;
 Vector<std::future<int>>mvFutures;int mCapReqNo=0,mFrameCount=3;unsigned mu4Scenario=0,mu4Bitdepth=0;MSize mJpegsize,mSensorSize;
 int getOpenId(){return 0;}void decideSettingType(int&t){t=2;mFrameCount=expected;}
 void finishCapture(){++finished;mResultMetadataSetMap.clear();}
 bool createStreams(int n){assert(n==expected);return fail!="streams";}
 int updateCaptureParams(int n,Vector<CaptureParam_T>&v){v.resize(n+2);for(int i=0;i<n;++i)v[i].exposure=100+i;return fail=="3a"?-1:0;}
 bool createPipeline(){mpPipeline=new Pipeline;return fail!="pipeline";}
 void endCapture(){assert(mResultMetadataSetMap.size()==unsigned(expected));if(fail!="callbacks")mvFutures.push_back(std::async(std::launch::async,[]{return fail=="encode"?-1:0;}));}
 bool captureFromSensor();
};
'''+body+r'''
int main(){for(int n:{1,2,3})for(const char*stage:{"","helper","format","raw","streams","pool","3a","pipeline","processor","submit","callbacks","encode"}){
 expected=n;fail=stage;submitted=finished=flushed=0;
 {MorphoHdrShot shot;bool ok=shot.captureFromSensor();assert(ok==fail.empty());assert(finished==1&&shot.mvFutures.empty()&&!shot.mpPipeline&&!shot.mpConsumer&&shot.mResultMetadataSetMap.empty());if(ok)assert(submitted==n&&shot.mCapReqNo==n);}
 assert(created==0);
}}
'''
with tempfile.TemporaryDirectory(prefix='morpho-sensor-') as d:
 p=Path(d)/'test.cpp';p.write_text(code);exe=Path(d)/'test'
 subprocess.run(['g++','-std=gnu++11','-pthread','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True,env=dict(os.environ,ASAN_OPTIONS='detect_leaks=0'),timeout=10)
print('PASS: actual sensor capture orchestration, 1-3 exposure requests, provider/submit/async failures and cleanup; mocked hardware, ASan/UBSan')
