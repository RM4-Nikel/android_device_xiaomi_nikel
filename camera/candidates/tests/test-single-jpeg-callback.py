#!/usr/bin/env python3
"""Exercise actual shot callback policy; advanced single JPEGs use CM13 API1."""
from pathlib import Path
import subprocess,tempfile,re
base=Path(__file__).resolve().parents[1]
p=base/'remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/v1/adapter/Default/v3/ZipImageCallbackThread.cpp'
s=p.read_text();a=s.index('void\nZipImageCallbackThread::\nsetShotMode(');b=s.index('\n}',a)+2;body=s[a:b]
names=sorted(set(re.findall(r'eShotMode_\w+',body)))
program='''#include <cassert>
#include <string>
#include <cstdint>
using String8=std::string;
#define MY_LOGD(...) ((void)0)
#define MTRUE true
namespace IState {enum ENState { Idle };}
namespace MtkCameraParameters {const String8 APP_MODE_NAME_MTK_ENG="eng";}
'''+''.join('const unsigned '+n+'='+str(i+40)+';\n' for i,n in enumerate(names))+'''
struct ZipImageCallbackThread {unsigned mu4ShotMode=0;IState::ENState mNextState;bool mIsExtCallback=true;
void setShotMode(uint32_t,IState::ENState,String8);};
'''+body+'''
int main(){ZipImageCallbackThread t;
'''+''.join('t.setShotMode('+n+',IState::Idle,"normal");assert(!t.mIsExtCallback);\n' for n in names)+'''
t.setShotMode(0x18,IState::Idle,"normal");assert(!t.mIsExtCallback);
t.setShotMode(0x999,IState::Idle,"normal");assert(t.mIsExtCallback);
'''+''.join('t.setShotMode('+n+',IState::Idle,"eng");assert(t.mIsExtCallback);\n' for n in names)+'''}'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/'test.cpp';p.write_text(program);subprocess.run(['g++','-std=c++11',str(p),'-o',d+'/test'],check=True);subprocess.run([d+'/test'],check=True)
print('PASS: single-result JPEG policy and engineer/other extended callbacks')
