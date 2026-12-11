#!/usr/bin/env python3
"""Run actual source callback registration bodies with bounded fake callback sets."""
from pathlib import Path
import re,subprocess,tempfile,os
base=Path(__file__).resolve().parents[1]
header=(base/'next/compat/Hal3/IHal3A.h').read_text()
enum=header[header.index('    enum ECb_T'):header.index('    };',header.index('    enum ECb_T'))+6]
source=(base/'next/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/aaa/source/IPv1.1/Hal3AAdapter3.cpp').read_text()
functions=[]
for name in ['attachCb','detachCb']:
 start=source.index('MINT32\nHal3AAdapter3::\n'+name+'(')
 a=source.index('{',start);i=a+1;depth=1
 while depth:
  depth+=(source[i]=='{')-(source[i]=='}');i+=1
 functions.append(source[start:i])
program=r'''#include <cassert>
#include <set>
#define MY_ERR(...) ((void)0)
#define MY_LOG_IF(...) ((void)0)
using MINT32=int;
struct IHal3ACb { ENUM };
struct CbSet {std::set<IHal3ACb*> values;int addCallback(IHal3ACb*p){values.insert(p);return 0;}int removeCallback(IHal3ACb*p){values.erase(p);return 0;}};
struct Hal3AAdapter3 {CbSet m_CbSet[IHal3ACb::eID_MSGTYPE_NUM];int attachCb(IHal3ACb::ECb_T,IHal3ACb*);int detachCb(IHal3ACb::ECb_T,IHal3ACb*);};
FUNCTIONS
int main(){Hal3AAdapter3 a; IHal3ACb cb;
 for(int n=0;n<9;n++){auto id=static_cast<IHal3ACb::ECb_T>(n);assert(a.attachCb(id,&cb)==0);assert(a.m_CbSet[n].values.count(&cb));assert(a.detachCb(id,&cb)==0);assert(a.m_CbSet[n].values.empty());}
 for(int n:{-1,9,80}){auto id=static_cast<IHal3ACb::ECb_T>(n);assert(a.attachCb(id,&cb)==-22);assert(a.detachCb(id,&cb)==-22);}
 assert(a.attachCb(IHal3ACb::eID_NOTIFY_NIKEL_OT,nullptr)==-22);
 assert(a.detachCb(IHal3ACb::eID_NOTIFY_NIKEL_HHT,nullptr)==-22);
}
'''.replace('ENUM',enum).replace('FUNCTIONS','\n'.join(functions))
with tempfile.TemporaryDirectory(prefix='nikel-callback-test-') as d:
 p=Path(d)/'test.cpp';p.write_text(program);exe=Path(d)/'test'
 subprocess.run(['g++','-std=c++11','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True,env=dict(os.environ,ASAN_OPTIONS='detect_leaks=0'))
print('PASS: registration/removal IDs 0..8, rejection of -1/9/80 and null receiver; actual bodies, ASan/UBSan')
