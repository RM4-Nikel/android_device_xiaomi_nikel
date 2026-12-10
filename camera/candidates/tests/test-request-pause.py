#!/usr/bin/env python3
"""Exercise actual request/control bodies with a deliberately blocked P1 submission."""
from pathlib import Path
import subprocess,tempfile,os,sys,resource
base=Path(__file__).resolve().parents[1]
source=Path(sys.argv[1]) if len(sys.argv)>1 else base/'remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/LegacyPipeline/request/RequestControllerImp.request.cpp'
s=source.read_text()
def extract(return_type,name):
 start=s.index(return_type+'\nRequestControllerImp::RequestThread::\n'+name+'(')
 a=s.index('{',start);depth=1;i=a+1
 while depth:
  depth+=(s[i]=='{')-(s[i]=='}');i+=1
 return s[start:i]
functions='\n'.join(extract(t,n) for t,n in [('bool','threadLoop'),('MERROR','pausePipeline'),('MERROR','resumePipeline')])
program=r'''
#include <cassert>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <vector>
#include <future>
#include <chrono>
#define FUNC_START ((void)0)
#define FUNC_END ((void)0)
#define MY_LOGD(...) ((void)0)
#define MY_LOGE(...) ((void)0)
using MERROR=int;using MINT32=int;const int OK=0;
struct IMetadata {};
struct BufferSet {int streamId;};
template<class T>using Vector=std::vector<T>;
template<class T>using sp=std::shared_ptr<T>;
struct Mutex:std::mutex {struct Autolock {Mutex&m;Autolock(Mutex&x):m(x){m.lock();}~Autolock(){m.unlock();}};};
struct Condition {std::condition_variable_any cv;std::promise<void> parked;bool first=true;void wait(Mutex&m){if(first){parked.set_value();first=false;}cv.wait(m);}void signal(){cv.notify_one();}};
struct ILegacyPipeline {
 std::mutex lock;std::condition_variable cv;bool entered=false,allow=false,block=false;
 int settings=0,requests=0,lastStream=-1;
 void submitSetting(int,IMetadata&,IMetadata&){std::unique_lock<std::mutex> l(lock);settings++;entered=true;cv.notify_all();if(block)cv.wait(l,[&]{return allow;});}
 void submitRequest(int,IMetadata&,IMetadata&,Vector<BufferSet>&v){requests++;lastStream=v.at(0).streamId;}
};
struct WeakPipeline {sp<ILegacyPipeline> p;sp<ILegacyPipeline> promote(){return p;}};
struct RequestControllerImp {struct RequestThread {
 Mutex mLock,mDesStreamSeForPausetLock;Condition mCondDesStreamSetForPause;
 bool mIsPausingPipeline=false;Vector<BufferSet>mvDstStreamsForPausePipeline,external;
 WeakPipeline mpPipeline;
 bool exitPending(){return false;}
 int waitForNextRequest(IMetadata&,IMetadata&,int&n,Vector<BufferSet>&v){n=1;v=external;return OK;}
 bool threadLoop();int pausePipeline(Vector<BufferSet>&);int resumePipeline();
};};
FUNCTIONS
int main(){using namespace std::chrono;
 {
  RequestControllerImp::RequestThread t;auto p=std::make_shared<ILegacyPipeline>();p->block=true;t.mpPipeline.p=p;
  auto worker=std::async(std::launch::async,[&]{return t.threadLoop();});
  {std::unique_lock<std::mutex> l(p->lock);assert(p->cv.wait_for(l,seconds(2),[&]{return p->entered;}));}
  Vector<BufferSet> paused{{17}};auto control=std::async(std::launch::async,[&]{return t.pausePipeline(paused);});
  bool available=control.wait_for(milliseconds(250))==std::future_status::ready;
  {std::lock_guard<std::mutex> l(p->lock);p->allow=true;p->cv.notify_all();}
  assert(worker.get());assert(control.get()==OK);assert(available); // old lock scope fails here
  assert(t.threadLoop());assert(p->requests==1&&p->lastStream==17);
  t.external={{23}};assert(t.threadLoop());assert(p->lastStream==23);
  assert(t.resumePipeline()==OK);t.external.clear();assert(t.threadLoop());assert(p->settings==2);
 }
 {
  RequestControllerImp::RequestThread t;t.mpPipeline.p=std::make_shared<ILegacyPipeline>();Vector<BufferSet>none;
  assert(t.pausePipeline(none)==OK);auto worker=std::async(std::launch::async,[&]{return t.threadLoop();});
  assert(t.mCondDesStreamSetForPause.parked.get_future().wait_for(seconds(2))==std::future_status::ready);
  assert(t.resumePipeline()==OK);assert(worker.wait_for(seconds(2))==std::future_status::ready);assert(worker.get());
  assert(t.mpPipeline.p->settings==0&&t.mpPipeline.p->requests==0);
 }
}
'''.replace('FUNCTIONS',functions)
with tempfile.TemporaryDirectory(prefix='nikel-pause-') as d:
 p=Path(d)/'test.cpp';p.write_text(program);exe=Path(d)/'test'
 subprocess.run(['g++','-std=c++11','-pthread','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True,preexec_fn=lambda:resource.setrlimit(resource.RLIMIT_CORE,(0,0)),env=dict(os.environ,ASAN_OPTIONS='detect_leaks=0'),timeout=10)
print('PASS: pause returns during blocked submission; paused/default/external/resume routing; ASan/UBSan')
