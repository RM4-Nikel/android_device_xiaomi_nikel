#!/usr/bin/env python3
"""Actual callback/finish bodies, real locks and randomized fake P2 results."""
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[1]
def body(cls,name):
    s=(r/'morpho/shots'/(cls+'.cpp')).read_text();a=s.index('MVOID '+cls+'::'+name);j=s.index('{',a);i=j+1;depth=1
    while depth:
        if s[i]=='{':depth+=1
        elif s[i]=='}':depth-=1
        i+=1
    return s[a:i]
code=r"""
#include <memory>
#include <vector>
#include <map>
#include <mutex>
#include <thread>
#include <functional>
#include <atomic>
#include <algorithm>
#include <random>
#include <cassert>
using MVOID=void;using MUINT32=unsigned;using StreamId_T=int;using MBOOL=bool;
constexpr int eShotMode_HdrShot=6,eSTREAMID_META_APP_DYNAMIC_P1=3,eSTREAMID_META_HAL_DYNAMIC_P2=1,eSTREAMID_META_APP_DYNAMIC_P2=2,eSTREAMID_IMAGE_PIPE_YUV_JPEG=7,eSTREAMID_IMAGE_PIPE_YUV_THUMBNAIL=8;
struct Mutex{std::mutex m;struct Autolock{std::unique_lock<std::mutex>l;Autolock(Mutex&v):l(v.m){}};};
struct Condition{std::atomic<int>signals{0};void broadcast(){++signals;}};
namespace android{template<class T>struct sp:std::shared_ptr<T>{sp(){}sp(T*p):std::shared_ptr<T>(p){}sp&operator=(T*p){this->reset(p);return *this;}};}
using android::sp;
struct IMetadata{int bits=0;IMetadata&operator+=(IMetadata o){bits|=o.bits;return *this;}};
struct Heap{int id;};struct IImageBuffer{Heap heap;IImageBuffer(int i):heap{i}{}Heap*getImageBufferHeap(){return &heap;}};
struct ISelector{std::mutex m;std::map<int,int>returned;std::function<void()> reenter;void returnBuffer(Heap*h){{std::lock_guard<std::mutex>g(m);++returned[h->id];}if(reenter)reenter();}};
struct StreamBufferProvider{sp<ISelector>selector=sp<ISelector>(new ISelector);sp<ISelector>querySelector(){return selector;}};
struct Consumer{sp<StreamBufferProvider>provider=sp<StreamBufferProvider>(new StreamBufferProvider);sp<StreamBufferProvider>promote(){return provider;}};
template<class T>struct Map{std::map<unsigned,T>v;int indexOfKey(unsigned k){return v.count(k)?0:-1;}T&editValueFor(unsigned k){return v.at(k);}T valueFor(unsigned k){return v.at(k);}size_t size(){return v.size();}T&operator[](size_t i){auto it=v.begin();std::advance(it,i);return it->second;}void clear(){v.clear();}};
struct Job{enum{STREAM_HAL_META=1,STREAM_APP_META=2,STREAM_IMAGE_MAIN=4,STREAM_IMAGE_THUMB=8};int mSrcCnt=0,adds=0;std::map<unsigned,int>flags,apps;void setSourceCnt(int n){mSrcCnt=n;}void add(unsigned n,int kind,IMetadata v){++adds;flags[n]|=kind;if(kind==STREAM_APP_META)apps[n]=v.bits;}void add(unsigned n,int kind,sp<IImageBuffer>){++adds;flags[n]|=kind;}bool ready(){if(mSrcCnt<1||flags.size()!=size_t(mSrcCnt))return false;for(auto p:flags)if(p.second!=15)return false;return true;}};
struct Base{using EncJob=Job;struct ResultSet_T{IMetadata halResultMetadata,appResultMetadata,selectorAppMetadata;sp<IImageBuffer>selectorGetBuf;};Mutex mEncJobLock,mResultMetadataSetLock;Map<ResultSet_T>mResultMetadataSetMap;Job mEncJob;std::vector<int>mvFutures;Consumer mpConsumer;Condition mEncDoneCond;int starts=0;void checkStreamAndEncodeLocked(unsigned){if(mvFutures.empty()&&mEncJob.ready()){++starts;mvFutures.push_back(1);}};void prepare(int n){mEncJob.setSourceCnt(n);for(int i=0;i<n;++i){ResultSet_T set;set.selectorAppMetadata.bits=16;set.selectorGetBuf=new IImageBuffer(i);mResultMetadataSetMap.v[i]=set;}};};
struct MorphoHdrShot:Base{int mode=18;int getShotMode(){return mode;}void finishCapture();void onMetaReceived(unsigned,int,bool,IMetadata);void onDataReceived(unsigned,int,sp<IImageBuffer>&);};
struct MorphoHhtShot:Base{void finishCapture();void onMetaReceived(unsigned,int,bool,IMetadata);void onDataReceived(unsigned,int,sp<IImageBuffer>&);};
"""
for cls in ['MorphoHdrShot','MorphoHhtShot']:
    for method in ['finishCapture','onMetaReceived','onDataReceived']:code+=body(cls,method)+'\n'
code+=r"""
template<class Shot>void send(Shot&s,unsigned n,int kind){if(kind<2){IMetadata meta;meta.bits=1<<kind;s.onMetaReceived(n,kind?2:1,false,meta);}else{sp<IImageBuffer>b(new IImageBuffer(100+n));s.onDataReceived(n,kind==2?7:8,b);}}
template<class Shot>void run(){std::mt19937 rng(7);for(int n:{1,2,3})for(int trial=0;trial<60;++trial){Shot s;s.prepare(n);std::vector<std::pair<int,int>>events;for(int i=0;i<n;++i)for(int k=0;k<4;++k)events.push_back({i,k});std::shuffle(events.begin(),events.end(),rng);for(auto e:events)send(s,e.first,e.second);assert(s.starts==1&&s.mEncJob.adds==4*n);for(int i=0;i<n;++i)assert(s.mEncJob.apps.at(i)==18);int adds=s.mEncJob.adds;for(auto e:events)send(s,e.first,e.second);assert(s.mEncJob.adds==adds);s.finishCapture();for(auto e:events)send(s,e.first,e.second);assert(s.mEncJob.adds==adds&&s.starts==1);for(int i=0;i<n;++i)assert(s.mpConsumer.provider->selector->returned.at(i)==1);}
for(bool image:{false,true}){Shot s;s.prepare(3);IMetadata meta;if(image){sp<IImageBuffer>empty;s.onDataReceived(1,7,empty);}else s.onMetaReceived(1,1,true,meta);assert(!s.mEncJob.mSrcCnt&&s.mResultMetadataSetMap.size()==0&&s.starts==0);for(int i=0;i<3;++i)assert(s.mpConsumer.provider->selector->returned.at(i)==1);for(int i=0;i<3;++i)for(int k=0;k<4;++k)send(s,i,k);assert(s.starts==0);s.finishCapture();for(int i=0;i<3;++i)assert(s.mpConsumer.provider->selector->returned.at(i)==1);}
{Shot s;s.prepare(1);IMetadata m;sp<IImageBuffer>empty;s.onMetaReceived(0,999,true,m);s.onDataReceived(0,999,empty);s.onMetaReceived(999,1,true,m);assert(s.mEncJob.mSrcCnt==1&&s.mResultMetadataSetMap.size()==1);s.finishCapture();}
// Multiple app metadata parts must retain P1 and all P2 contributions.
{Shot s;s.prepare(1);IMetadata a;a.bits=2;s.onMetaReceived(0,2,false,a);a.bits=32;s.onMetaReceived(0,2,false,a);send(s,0,0);send(s,0,2);send(s,0,3);assert(s.starts==1&&s.mEncJob.apps.at(0)==50);s.finishCapture();}
// Selector reentry must not happen under the job/results mutexes.
{Shot s;s.prepare(1);s.mpConsumer.provider->selector->reenter=[&]{IMetadata m;s.onMetaReceived(999,1,false,m);};s.finishCapture();assert(!s.mEncJob.mSrcCnt);}
{Shot s;s.prepare(1);s.mpConsumer.provider->selector->reenter=[&]{IMetadata m;s.onMetaReceived(999,1,false,m);};send(s,0,2);s.finishCapture();assert(s.mpConsumer.provider->selector->returned.at(0)==1);}
// Concurrent duplicate callbacks versus abort: no restart or duplicate RAW return.
for(int trial=0;trial<100;++trial){Shot s;s.prepare(3);std::thread a([&]{for(int i=0;i<3;++i)for(int k=0;k<4;++k)send(s,i,k);});std::thread b([&]{for(int i=2;i>=0;--i)for(int k=3;k>=0;--k)send(s,i,k);});std::thread c([&]{s.finishCapture();});a.join();b.join();c.join();s.finishCapture();assert(s.starts<=1&&!s.mEncJob.mSrcCnt);for(int i=0;i<3;++i)assert(s.mpConsumer.provider->selector->returned.at(i)==1);}}
int main(){run<MorphoHdrShot>();run<MorphoHhtShot>();
 {MorphoHdrShot s;s.mode=6;s.prepare(1);s.mResultMetadataSetMap.v[0].selectorGetBuf=nullptr;
  IMetadata p1;p1.bits=64;s.onMetaReceived(0,3,false,p1);
  for(int k=0;k<4;++k)send(s,0,k);
  assert(s.starts==1&&s.mEncJob.apps.at(0)==66);
  s.finishCapture();int adds=s.mEncJob.adds;s.onMetaReceived(0,3,false,p1);assert(s.mEncJob.adds==adds&&s.mResultMetadataSetMap.size()==0);
 }
}
"""
with tempfile.TemporaryDirectory(prefix='morpho-callbacks-') as tmp:
    p=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';p.write_text(code)
    subprocess.run(['g++','-std=c++11','-pthread','-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True,timeout=30)
print('PASS: actual callbacks/finish; shuffled and concurrent duplicates, abort/late/unknown results, P1+P2 metadata, one start, RAW return once and selector reentry; ASan/UBSan. Mock Android providers.')
