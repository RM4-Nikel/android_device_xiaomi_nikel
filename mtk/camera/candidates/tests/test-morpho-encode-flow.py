#!/usr/bin/env python3
"""Actual async encode/JPEG callback bodies with failure-injected providers."""
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[1]
def body(cls,name):
    s=(r/'morpho/shots'/(cls+'.cpp')).read_text();a=s.index(('MERROR ' if name.startswith('check') else 'MBOOL ')+cls+'::'+name);j=s.index('{',a);i=j+1;depth=1
    while depth:
        if s[i]=='{':depth+=1
        elif s[i]=='}':depth-=1
        i+=1
    return s[a:i]
code=r"""
#include <memory>
#include <future>
#include <vector>
#include <atomic>
#include <cassert>
#include <cstdint>
#include <string>
using MERROR=int;using MBOOL=bool;using MUINT32=unsigned;
constexpr int OK=0,NAME_NOT_FOUND=-2,NO_MEMORY=-12,BAD_VALUE=-22,MTRUE=1,MFALSE=0,eBUFFER_USAGE_SW_READ_MASK=15;
#define LOG_TAG "test"
namespace android {template<class T>struct sp:std::shared_ptr<T>{sp(){}sp(T*p):std::shared_ptr<T>(p){}sp&operator=(T*p){this->reset(p);return *this;}};}
using android::sp;
static std::string fail;static std::atomic<int>locks{0},releases{0};
struct IImageBuffer{uint8_t data[10]={};bool lockBuf(const char*,int){if(fail=="lock")return false;++locks;return true;}void unlockBuf(const char*){--locks;}size_t getBitstreamSize(){return fail=="size"?11:10;}uintptr_t getBufVA(int){return fail=="address"?0:reinterpret_cast<uintptr_t>(data);}size_t getBufSizeInBytes(int){return 10;}};
struct IImageBufferHeap{IImageBuffer*createImageBuffer(){return new IImageBuffer;}};
struct Pool{int acquireFromPool(const char*,int,sp<IImageBufferHeap>&dst,unsigned&){if(fail=="pool")return -1;if(fail!="null_pool")dst=new IImageBufferHeap;return 0;}void releaseToPool(const char*,int,sp<IImageBufferHeap>,int,bool){++releases;}};
struct Job{bool ready=true;int HalMetadata=0,AppMetadata=0;sp<IImageBuffer>pSrc_main,pSrc_thumbnail;void setTarget(sp<IImageBufferHeap>){}bool isReady(){return ready;}};
struct ExifJpegUtils{static sp<ExifJpegUtils>createInstance(int,int,int,sp<IImageBufferHeap>,sp<IImageBuffer>,sp<IImageBuffer>){return fail=="exif"?nullptr:new ExifJpegUtils;}int execute(){return fail=="encode"?-1:0;}};
struct Callback{std::vector<int>events;void onCB_Shutter(bool,int){events.push_back(1);}void onCB_RawImage(int,int,void*){events.push_back(2);}void onCB_CompressedImage_packed(int,size_t size,const uint8_t*data,int,bool final){assert(size==10&&data&&final);events.push_back(3);}};
struct Base{Job mEncJob;std::vector<std::future<int>>mvFutures;sp<Pool>mpJpegPool=sp<Pool>(new Pool);sp<Callback>mpShotCallback=sp<Callback>(new Callback);std::atomic<int>finished{0};int getOpenId(){return 0;}void finishCapture(){++finished;}int postProcessing(){return fail=="process"?-1:0;}};
struct MorphoHdrShot:Base{int checkStreamAndEncodeLocked(unsigned);bool handleJpegData(IImageBuffer*);};
struct MorphoHhtShot:Base{int checkStreamAndEncodeLocked(unsigned);bool handleJpegData(IImageBuffer*);};
"""
for cls in ['MorphoHdrShot','MorphoHhtShot']:
    code+=body(cls,'checkStreamAndEncodeLocked')+'\n'+body(cls,'handleJpegData')+'\n'
code+=r"""
template<class Shot>void test(){for(const char*stage:{"","process","pool","null_pool","exif","encode","lock","size","address"}){
 fail=stage;int before=releases;Shot shot;shot.mEncJob.ready=false;assert(shot.checkStreamAndEncodeLocked(0)==NAME_NOT_FOUND&&shot.mvFutures.empty());shot.mEncJob.ready=true;assert(shot.checkStreamAndEncodeLocked(0)==OK);assert(shot.checkStreamAndEncodeLocked(0)==NAME_NOT_FOUND);assert(shot.mvFutures.size()==1);int result=shot.mvFutures[0].get();assert((result==OK)==fail.empty());assert(shot.finished==1&&locks==0);bool acquired=fail!="process"&&fail!="pool"&&fail!="null_pool";assert(releases==before+acquired);if(fail.empty())assert(shot.mpShotCallback->events==std::vector<int>({1,2,3}));else assert(shot.mpShotCallback->events.empty());
 }fail="";Shot shot;assert(!shot.handleJpegData(nullptr));shot.mpShotCallback.reset();IImageBuffer b;assert(!shot.handleJpegData(&b)&&locks==0);}
int main(){test<MorphoHdrShot>();test<MorphoHhtShot>();}
"""
with tempfile.TemporaryDirectory(prefix='morpho-encode-') as tmp:
    p=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';p.write_text(code)
    subprocess.run(['g++','-std=c++11','-pthread','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS: actual async encoder/JPEG callbacks; one job, processing/pool/Exif/encode/lock/bounds failures, completion, pool return and shutter/raw/JPEG order; ASan/UBSan. Mock hardware/Exif providers.')
