#!/usr/bin/env python3
# Extract factory bodies and test with mock ownership/property APIs.
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[1]/'morpho/shots'
def factory(cls):
 s=(r/(cls+'.cpp')).read_text();a=s.index('extern "C" sp<IShot> createInstance_');b=s.index('{',a);i=b+1;depth=1
 while depth:
  if s[i]=='{':depth+=1
  elif s[i]=='}':depth-=1
  i+=1
 return s[a:i]
code=r'''
#include <memory>
#include <string>
#include <map>
#include <vector>
#include <cassert>
#include <cstdio>
#include <cstdint>
#include <climits>
#define PROPERTY_VALUE_MAX 92
static std::map<std::string,std::string> properties;
static bool createOk=true;static int alive,destroyCalls;static std::vector<int> args;
int property_get(const char* k,char* v,const char* def){std::string s=properties.count(k)?properties[k]:def;snprintf(v,92,"%s",s.c_str());return s.size();}
int property_set(const char* k,const char* v){properties[k]=v;return 0;}
template<class T>struct sp{std::shared_ptr<T> p;sp(){}sp(T* x):p(x){}template<class U>sp(const sp<U>&x):p(x.p){}T* get()const{return p.get();}T* operator->()const{return p.get();}};
struct ImpShot {ImpShot(){++alive;}virtual ~ImpShot(){--alive;}bool onCreate(){return createOk;}void onDestroy(){++destroyCalls;}};
struct MorphoHdrShot:ImpShot{MorphoHdrShot(const char*name,uint32_t mode,int32_t id,int opt){assert(std::string(name)=="hdr");args={int(mode),id,opt};}};
struct MorphoHhtShot:ImpShot{MorphoHhtShot(const char*name,uint32_t mode,int32_t id,int n,int level,int profile){assert(std::string(name)=="hht");args={int(mode),id,n,level,profile};}};
struct IShot {sp<ImpShot> impl;IShot(sp<ImpShot> p):impl(p){}};
'''+factory('MorphoHdrShot')+'\n'+factory('MorphoHhtShot')+r'''
int main(){int values[]={0,23,-23,INT_MAX,INT_MIN};const char* strings[]={"-0 +0","-3 +2","--3 +-2","-7 +214748364","--8 +-214748364"};
for(int i=0;i<5;++i){properties.clear();{auto p=createInstance_MorphoHdrShot("hdr",4,1,values[i]);assert(p.get()&&alive==1);assert(args==std::vector<int>({4,1,values[i]}));assert(properties["persist.camera.enable.log"]=="1");assert(properties["persist.camera.debug.checkerf"]==strings[i]);}assert(!alive);}
properties["persist.camera.enable.log"]="2";{auto p=createInstance_MorphoHdrShot("hdr",4,1,23);assert(p.get()&&properties["persist.camera.enable.log"]=="2");}
properties.clear();{auto p=createInstance_MorphoHhtShot("hht",9,0,3,12,2);assert(p.get()&&alive==1&&args==std::vector<int>({9,0,3,12,2}));assert(properties.empty());}assert(!alive);
createOk=false;destroyCalls=0;assert(!createInstance_MorphoHdrShot("hdr",4,1,0).get());assert(!alive&&destroyCalls==1);assert(!createInstance_MorphoHhtShot("hht",9,0,3,12,2).get());assert(!alive&&destroyCalls==2);
}
'''
with tempfile.TemporaryDirectory(prefix='morpho-factory-') as tmp:
 p=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';p.write_text(code)
 subprocess.run(['g++','-std=c++11','-O1','-g','-fsanitize=address,undefined',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
print('PASS: extracted factory bodies; HDR decimal/debug properties, parameter forwarding, wrapper ownership and failure cleanup; ASan/UBSan. Mock classes, not capture/pipeline validation.')
