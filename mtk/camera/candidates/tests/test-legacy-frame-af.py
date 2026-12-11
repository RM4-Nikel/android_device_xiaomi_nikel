#!/usr/bin/env python3
"""Exercise the ordinary frame-result entry and actual precapture AF handler."""
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[1]
p=r/'remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/LegacyPipeline/processor/StreamingProcessor.cpp';s=p.read_text()
a=s.index('void\nStreamingProcessorImp::\nonMetaReceived(');j=s.index('{',a);i=j+1;depth=1
while depth:
 if s[i]=='{':depth+=1
 if s[i]=='}':depth-=1
 i+=1
handler=s[a:i]
a=s.index('void\nStreamingProcessorImp::\nonResultReceived(');b=s.index('    // update request number',a);entry=s[a:b]+'}\n'
code=r'''
#include <mutex>
#include <cassert>
#include <initializer_list>
using MUINT32=unsigned;using MUINT8=unsigned char;using StreamId_T=int;using MBOOL=bool;
constexpr bool MFALSE=false;
constexpr int MTK_CONTROL_AF_STATE=1,MTK_CONTROL_AF_STATE_FOCUSED_LOCKED=4,MTK_CONTROL_AF_STATE_NOT_FOCUSED_LOCKED=5;
#define MY_LOGD_IF(...) ((void)0)
#define MY_LOGD2(...) ((void)0)
struct Mutex{std::mutex m;struct Autolock{std::unique_lock<std::mutex>l;Autolock(Mutex&v):l(v.m){}};};
struct Condition{int calls=0;void signal(){++calls;}};
struct IMetadata{bool present=true;int af=0;};
template<class T>bool tryGetMetadata(IMetadata m,int,T&out){if(!m.present)return false;out=m.af;return true;}
struct StreamingProcessorImp{Mutex mPreCaptureLock;Condition mPreCaptureCond;bool mListenPreCapture=true,mListenPreCaptureStart=true,mListenAfResultPreCapture=true,mListenAeResult=false;int mLogLevel=0;void onMetaReceived(unsigned,int,bool,IMetadata);void onResultReceived(unsigned,int,bool,IMetadata);};
'''+handler+entry+r'''
int main(){for(int state:{0,1,2,3,4,5,6})for(bool error:{false,true})for(bool present:{false,true})for(bool ae:{false,true}){StreamingProcessorImp p;p.mListenAeResult=ae;IMetadata m;m.af=state;m.present=present;p.onResultReceived(1,0,error,m);bool done=!error&&present&&(state==4||state==5);assert(p.mListenAfResultPreCapture==!done);assert(p.mPreCaptureCond.calls==(done&&!ae));assert(p.mListenPreCapture==!(done&&!ae));}StreamingProcessorImp p;p.mListenPreCaptureStart=false;IMetadata m;m.af=4;p.onResultReceived(1,0,false,m);assert(p.mListenAfResultPreCapture&&p.mPreCaptureCond.calls==0);}
'''
with tempfile.TemporaryDirectory(prefix='legacy-frame-af-') as tmp:
 p=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';p.write_text(code)
 subprocess.run(['g++','-std=c++11','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
print('PASS: actual ordinary frame-entry prefix and precapture AF handler; locked/scanning/missing/error metadata, AE pending and start gate. ASan/UBSan; no real 3A/pipeline test.')
