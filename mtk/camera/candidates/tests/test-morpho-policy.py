#!/usr/bin/env python3
# Compile actual source policy bodies against minimal field declarations.
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[1]/'morpho/shots'
def method(cls):
    s=(r/(cls+'.cpp')).read_text();a=s.index('MVOID '+cls+'::decideSettingType');b=s.index('{',a);i=b+1;depth=1
    while depth:
        if s[i]=='{':depth+=1
        elif s[i]=='}':depth-=1
        i+=1
    return s[a:i]
code=r"""
#include <cassert>
#include <climits>
using MVOID=void;using MINT32=int;
struct MorphoHdrShot {enum {SETTING_HDR=2};int mCaptureOptions,mLowEV,mHighEV,mFrameCount,mExposureEV[3];void decideSettingType(int&);};
struct MorphoHhtShot {enum {SETTING_HDR=2};int mProfile,mSettingType;void decideSettingType(int&);};
"""+method('MorphoHdrShot')+method('MorphoHhtShot')+r"""
int remap(int v){switch(v){case -6:return -5;case -1:return -2;case 1:return 2;case 6:return 5;default:return v;}}
void check(int option){MorphoHdrShot s={};s.mCaptureOptions=option;int t=-1;s.decideSettingType(t);assert(t==2);int low=remap(-(option%10)),high=remap(option/10);int ev[3]={};int n=1;if(low)ev[n++]=low;if(high)ev[n++]=high;if(n==1){ev[1]=-3;ev[2]=3;n=3;low=-3;high=3;}assert(s.mFrameCount==n&&s.mLowEV==low&&s.mHighEV==high);for(int i=0;i<n;++i)assert(s.mExposureEV[i]==ev[i]);}
int main(){for(int i=-9999;i<=9999;++i)check(i);check(INT_MIN);check(INT_MAX);for(int v:{0,1,-1,INT_MIN,INT_MAX}){MorphoHhtShot s={};s.mProfile=v;int t=-1;s.decideSettingType(t);assert(t==(v==0?3:2)&&s.mSettingType==t);}}
"""
code='#include <initializer_list>\n'+code
with tempfile.TemporaryDirectory(prefix='morpho-policy-') as tmp:
    p=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';p.write_text(code)
    subprocess.run(['g++','-std=c++11','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS: actual HDR/HHT setting policy bodies, signed options, EV remapping/fallback, extreme int values; ASan/UBSan. Not real AE validation.')
