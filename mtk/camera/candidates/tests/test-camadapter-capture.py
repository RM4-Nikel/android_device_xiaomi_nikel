#!/usr/bin/env python3
# Exercise extracted source guards; not a full Android capture-pipeline test.
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[4];b=r/'camera/candidates/remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/v1/adapter';factory=(b/'Scenario/Shot/ShotFactory.cpp').read_text();capture=(b/'Default/v3/DefaultAdapter.Capture.cpp').read_text()
pred=factory[factory.index('bool isMorphoHdrEnabled()'):factory.index('bool\ncreateShotInstance(')]
start=factory.index('bool\ncreateShotInstance(');end=factory.index('    // if refocus',start);guard=factory[start:end]+'    return true;\n}\n'
start=capture.index('status_t\nCamAdapter::\ntakePicture(int');end=capture.index('    // State:Recording->VideoSnapShot',start);entry=capture[start:end]+'    return OK;\n}\n'
code=r'''
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <initializer_list>
using status_t=int;
constexpr int OK=0, INVALID_OPERATION=-38, MFALSE=0;
constexpr int eShotMode_HdrShot=10,eShotMode_ZsdHdrShot=11,eShotMode_NormalShot=12;
constexpr int PROPERTY_VALUE_MAX=92;
#define MY_LOGE(...) ((void)0)
#define MY_LOGW(...) ((void)0)
#define FUNC_START ((void)0)
static const char* prop=nullptr;
int property_get(const char* key,char* value,const char* fallback){assert(!strcmp(key,"persist.camera.mtkhdr"));const char* p=prop?prop:fallback;strcpy(value,p);return strlen(p);}
template<class T> using sp=std::shared_ptr<T>;
struct IShot{};struct IParamsManager{};
struct CamAdapter {int mCaptureOptions=-1,mbFlashOn=1,mShotMode=eShotMode_NormalShot;bool active=false;bool isTakingPicture(){return active;}void updateShotMode(){};status_t takePicture(int);};
'''+pred+guard+entry+r'''
int main(){sp<IShot> shot=std::make_shared<IShot>();auto saved=shot;sp<IParamsManager> params;
for(const char* value:{(const char*)nullptr,"0","-1","junk","1","2"}){prop=value;const bool morpho=!value||atoi(value)<=0;assert(isMorphoHdrEnabled()==morpho);
 for(int mode:{eShotMode_HdrShot,eShotMode_ZsdHdrShot,eShotMode_NormalShot})for(int option:{0,42,-1}){bool blocked=morpho&&mode!=eShotMode_NormalShot;
  assert(createShotInstance(shot,mode,0,params,option)==!blocked);assert(shot==saved);
  CamAdapter a;a.mShotMode=mode;assert(a.takePicture(option)==(blocked?INVALID_OPERATION:OK));assert(a.mCaptureOptions==option);
 }
}
CamAdapter a;a.active=true;a.mShotMode=eShotMode_HdrShot;prop=nullptr;assert(a.takePicture(123)==OK&&a.mCaptureOptions==123);
}
'''
with tempfile.TemporaryDirectory(prefix='nikel-capture-') as tmp:
 p=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';p.write_text(code)
 subprocess.run(['g++','-std=c++11','-Wall','-Wextra','-Wno-unused-parameter','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
print('PASS: extracted HDR predicate and entry/factory prefixes; property default/zero/negative/text/positive, HDR/ZSD HDR/normal, options 0/42/-1, cached shot unchanged, active capture; ASan/UBSan. Full capture pipeline not simulated.')
