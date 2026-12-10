#!/usr/bin/env python3
"""Check the stock PDAF protocol in actual scoped enum/profile declarations."""
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[1];s=(r/'next/compat/pd_buf_common.h').read_text()
a=s.index('// Nikel stock libcameracustom');b=s.index('} SPDProfile_t;',a)+len('} SPDProfile_t;')
prefix='typedef int MINT32; typedef unsigned MUINT32;\n'
checks='''
static_assert(EPDBuf_VC==1 && EPDBuf_VC_Open==2 && EPDBuf_Raw==3 &&
 EPDBuf_Raw_Open==4 && EPDBuf_PDO==5 && EPDBuf_PDO_Open==6,"stock enum");
static_assert(sizeof(SPDProfile_t)==40,"stock copies 40 bytes on both ABI");
#define OFF(name,value) static_assert(__builtin_offsetof(SPDProfile_t,name)==value,"stock " #name)
OFF(BufType,0);OFF(i4CurrSensorId,4);OFF(u4IsZSD,8);OFF(uSensorType,12);
OFF(uImgXsz,16);OFF(uImgYsz,20);OFF(uFullXsz,24);OFF(uFullYsz,28);
OFF(i4SensorMode,32);OFF(u4IsFrontalBinning,36);
int main(){for(unsigned i=0;i<7;++i) if(nikelPdIsOpen(EPDBuf_Type_t(i))!=(i==2||i==4||i==6))return 1;}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/'pd.cpp';p.write_text(prefix+s[a:b]+checks)
 root=Path(__file__).resolve().parents[6]
 for prefix in ['arm/arm-linux-androideabi-4.9/bin/arm-linux-androideabi-', 'aarch64/aarch64-linux-android-4.9/bin/aarch64-linux-android-']:
  compiler=str(root/'prebuilts/gcc/linux-x86'/prefix)+'g++'
  subprocess.run([compiler,'-std=c++11','-fsyntax-only',str(p)],check=True)
 subprocess.run(['g++','-std=c++11',str(p),'-o',d+'/pd'],check=True);subprocess.run([d+'/pd'],check=True)
source=(r/'next/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/aaa/source/IPv1.1/pd_mgr/pd_mgr.cpp').read_text()
assert 'EPDBuf_Type_Open_MSK' not in source
print('PASS: stock PDAF enum, both ABI profile layouts, open-type classification')
