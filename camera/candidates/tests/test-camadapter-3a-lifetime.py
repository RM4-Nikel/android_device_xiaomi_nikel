#!/usr/bin/env python3
# Extract source lifetime blocks and exercise them against a mock 3A service.
from pathlib import Path
import subprocess,tempfile
p=Path(__file__).resolve().parents[3]/'camera/candidates/remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/v1/adapter/Default/v3/DefaultAdapter.cpp'
s=p.read_text();start=s.index('    mpHal3AOT = IHal3A::createInstance(');end=s.index('\n\n}',start);ctor=s[start:end]
start=s.index('~CamAdapter()\n{')+len('~CamAdapter()\n{');end=s.index('    MY_LOGD1(',start);dtor=s[start:end]
code=r'''
#include <cassert>
#include <cstring>
#include <vector>
#include <cstddef>
struct IHal3ACb { enum ECb_T {unused=0}; virtual void notify()=0; virtual ~IHal3ACb(){} };
static std::vector<int> events;static int mode;static IHal3ACb* target;static int notifications;
struct IHal3A {
 enum E_VER {E_Camera_3=1};
 static IHal3A* createInstance(E_VER,int,const char*);
 int attachCb(IHal3ACb::ECb_T e,IHal3ACb* cb){assert((int)e==5);events.push_back(2);target=cb;cb->notify();return mode==2?-1:0;}
 int detachCb(IHal3ACb::ECb_T e,IHal3ACb* cb){assert((int)e==5&&cb==target);events.push_back(3);cb->notify();target=nullptr;return 0;}
 void destroyInstance(const char* user){assert(!strcmp(user,"DefaultAdapter")&&!target);events.push_back(4);}
};
static IHal3A hal;
IHal3A* IHal3A::createInstance(E_VER ver,int id,const char* user){assert(ver==E_Camera_3&&id==7&&!strcmp(user,"DefaultAdapter"));events.push_back(1);return mode==1?nullptr:&hal;}
struct CamAdapter: IHal3ACb {
 IHal3A* mpHal3AOT=nullptr;bool alive=true;
 void notify() override {assert(alive);++notifications;}
 CamAdapter(int i4OpenId){
'''+ctor+r'''
 }
 ~CamAdapter(){
'''+dtor+r'''
 alive=false;
 }
};
int main(){for(mode=0;mode<3;++mode){events.clear();notifications=0;{CamAdapter a(7);assert(notifications==(mode==1?0:1));}assert(notifications==(mode==1?0:2));assert(events==(mode==1?std::vector<int>{1}:std::vector<int>{1,2,3,4}));assert(!target);}}
'''
with tempfile.TemporaryDirectory(prefix='nikel-3a-lifetime-') as tmp:
 src=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';src.write_text(code)
 subprocess.run(['g++','-std=c++11','-Wall','-Wextra','-fsanitize=address,undefined',str(src),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
print('PASS: extracted ctor/dtor 3A subscription; success, null factory, attach failure; detach before destroy, valid target during attach/detach; ASan/UBSan')
