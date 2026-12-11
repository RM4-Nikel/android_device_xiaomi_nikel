#!/usr/bin/env python3
"""Actual factory/update policy bodies with fake Android/3A providers; no device."""
from pathlib import Path
import subprocess,tempfile,re
r=Path(__file__).resolve().parents[1]
b=r/'remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/v1/adapter'
f=(b/'Scenario/Shot/ShotFactory.cpp').read_text();c=(b/'Default/v3/DefaultAdapter.Capture.cpp').read_text()
def body(s,start):
    a=s.index(start);j=s.index('{',a);i=j+1;depth=1
    while depth:
        if s[i]=='{':depth+=1
        elif s[i]=='}':depth-=1
        i+=1
    return s[a:i]
modes=re.findall(r'\beShotMode_\w+',f);modes=list(dict.fromkeys(modes))
code=r"""
#include <memory>
#include <string>
#include <map>
#include <vector>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include "MorphoRouting.h"
#define PROPERTY_VALUE_MAX 92
#define LOG_TAG "test"
#define MY_LOGE(...) ((void)0)
#define MY_LOGI(...) ((void)0)
#define MY_LOGW(...) ((void)0)
#define MY_LOGD(...) ((void)0)
#define MTKCAM_HAVE_MTKSTEREO 0
using MBOOL=bool;using status_t=int;
constexpr int OK=0,INVALID_OPERATION=-38,MFALSE=0,MTRUE=1;
#define FUNC_START ((void)0)
static std::map<std::string,std::string> props;
int property_get(const char*k,char*v,const char*d){auto it=props.find(k);std::string s=it==props.end()?d:it->second;strcpy(v,s.c_str());return s.size();}
struct String8 {std::string s;String8(const char*v=""):s(v){}String8&operator=(const char*v){s=v;return *this;}const char*string()const{return s.c_str();}static String8 format(const char*,const char*){return String8("unknown");}};
template<class T>using sp=std::shared_ptr<T>;
namespace NSCam { enum { MODES }; }
using namespace NSCam;
struct MtkCameraParameters {static constexpr const char* KEY_STEREO_REFOCUS_MODE="refocus",*KEY_STEREO_VSDOF_MODE="vsdof",*ON="on",*APP_MODE_NAME_MTK_ZSD="zsd",*APP_MODE_NAME_MTK_ENG="eng";};
struct IParamsManager {std::map<std::string,std::string> values;int mode=eShotMode_NormalShot;const char*getStr(const char*k){return values[k].c_str();}int getShotMode(){return mode;}String8 getShotModeStr(){return String8("mode");}};
struct IShot {unsigned mode;std::string kind;int option=0,count=0,level=0,profile=0,id=0;unsigned getShotMode(){return mode;}};
static bool failCreate=false;static int created=0;
sp<IShot> make(const char*k,unsigned mode,int id){++created;if(failCreate)return {};auto p=std::make_shared<IShot>();p->kind=k;p->mode=mode;p->id=id;return p;}
CREATORS
sp<IShot> createInstance_MorphoHdrShot(const char*,unsigned m,int id,int opt){auto p=make("hdr",m,id);if(p)p->option=opt;return p;}
sp<IShot> createInstance_MorphoHhtShot(const char*,unsigned m,int id,int n,int level,int profile){auto p=make("hht",m,id);if(p){p->count=n;p->level=level;p->profile=profile;}return p;}
sp<IShot> createHdrShotInstance(unsigned m,int id,sp<IParamsManager>){return make("mtk",m,id);}
sp<IShot> createFBShotInstance(unsigned m,int id,sp<IParamsManager>){return make("fb",m,id);}
sp<IShot> createEngShotInstance(unsigned m,int id,sp<IParamsManager>){return make("eng",m,id);}
#define RTLD_DEFAULT nullptr
void* dlsym(void*,const char*){return nullptr;}
int g_hht_num=0,g_hht_luma=0,g_hht_anti_shake=0;
namespace NS3Av3 {struct IHal3A {enum {E_Camera_3=1};static bool present;static int packet,destroyed,anti,open;static IHal3A*createInstance(int,unsigned id,const char*){open=id;static IHal3A h;return present?&h:nullptr;}int isMorphoHHTEnabled(int v){anti=v;return packet;}void destroyInstance(const char*){++destroyed;}};bool IHal3A::present=true;int IHal3A::packet=0,IHal3A::destroyed=0,IHal3A::anti=-1,IHal3A::open=-1;}
struct IState{enum {eState_Recording};};struct State {bool recording=false;bool isState(int){return recording;}};
struct CamAdapter {const char*msAppMode="zsd";unsigned mShotMode=0;int mCaptureOptions=-1,mbFlashOn=1;bool active=false;sp<IParamsManager>params=std::make_shared<IParamsManager>();sp<State>mpStateManager=std::make_shared<State>();sp<IParamsManager>getParamsManager(){return params;}int getOpenId(){return 1;}bool isTakingPicture(){return active;}void updateShotMode();status_t takePicture(int);};
"""
creators=[]
for name in dict.fromkeys(re.findall(r'createInstance_\w+',f)):
    if 'Morpho' not in name:creators.append('sp<IShot> '+name+'(const char*,unsigned m,int id){return make("'+name+'",m,id);}')
# Use distinct test enum values; preserve OEM HHT=24 without collision.
code=code.replace('MODES',','.join(n+'='+str(i+100) for i,n in enumerate(modes))).replace('CREATORS','\n'.join(creators))
code+='\n'+body(f,'bool isMorphoHdrEnabled()')+'\n'+body(f,'bool\ncreateShotInstance(')+'\n'
code+=body(c,'int isMorphoHHTEnabled(')+'\n'+body(c,'void\nCamAdapter::\nupdateShotMode()')+'\n'
a=c.index('status_t\nCamAdapter::\ntakePicture(int');z=c.index('    // State:Recording',a);code+=c[a:z]+' return OK; }\n'
code+=r"""
int main(){auto params=std::make_shared<IParamsManager>();sp<IShot> shot;
for(const char*value:{"0","-1","junk","1","2"}){props["persist.camera.mtkhdr"]=value;for(unsigned mode:{unsigned(eShotMode_HdrShot),unsigned(eShotMode_ZsdHdrShot)})for(int opt:{0,23,-23}){
 shot.reset();assert(createShotInstance(shot,mode,1,params,opt));assert(shot->kind==(atoi(value)<=0?"hdr":"mtk"));if(atoi(value)<=0)assert(shot->option==opt);auto previous=shot;assert(createShotInstance(shot,mode,1,params,opt+1));assert(shot!=previous);}}
props.clear();g_hht_num=3;g_hht_luma=27;g_hht_anti_shake=1;assert(createShotInstance(shot,24,0,params,0));assert(shot->kind=="hht"&&shot->count==3&&shot->level==27&&shot->profile==1&&shot->id==0);
assert(createShotInstance(shot,eShotMode_NormalShot,0,params,0));auto previous=shot;assert(createShotInstance(shot,eShotMode_NormalShot,0,params,0)&&shot==previous);
failCreate=true;assert(!createShotInstance(shot,eShotMode_HdrShot,0,params,23)&&!shot);failCreate=false;
CamAdapter a;a.params->values["night-shot"]="on";NS3Av3::IHal3A::packet=(27<<8)|3;a.updateShotMode();assert(a.mShotMode==24&&g_hht_num==3&&g_hht_luma==27&&g_hht_anti_shake==0);
a.params->values["night-anti-motion"]="on";a.updateShotMode();assert(a.mShotMode==24&&g_hht_anti_shake==1&&NS3Av3::IHal3A::anti==1);
props["persist.camera.hht.disable"]="1";a.updateShotMode();assert(a.mShotMode==eShotMode_ZsdShot);props.clear();
a.params->values["refocus"]="on";a.updateShotMode();assert(a.mShotMode==eShotMode_ZsdShot);a.params->values["refocus"]="off";
a.params->mode=eShotMode_HdrShot;a.updateShotMode();assert(a.mShotMode==eShotMode_ZsdHdrShot);
a.params->mode=eShotMode_NormalShot;a.params->values["mi-hdr"]="true";a.updateShotMode();assert(a.mShotMode==eShotMode_ZsdHdrShot);a.params->values["mi-hdr"]="false";a.mpStateManager->recording=true;a.updateShotMode();assert(a.mShotMode==eShotMode_VideoSnapShot);a.mpStateManager->recording=false;
a.msAppMode="eng";a.updateShotMode();assert(a.mShotMode==eShotMode_EngShot);a.msAppMode="zsd";
NS3Av3::IHal3A::present=false;assert(isMorphoHHTEnabled(1,0)==3);NS3Av3::IHal3A::present=true;int n=NS3Av3::IHal3A::destroyed;assert(isMorphoHHTEnabled(0,1)==((27<<8)|3));assert(NS3Av3::IHal3A::destroyed==n+1&&NS3Av3::IHal3A::open==0);
a.params->mode=eShotMode_HdrShot;assert(a.takePicture(23)==OK&&a.mCaptureOptions==23&&a.mShotMode==eShotMode_ZsdHdrShot);a.active=true;assert(a.takePicture(-23)==OK&&a.mCaptureOptions==-23);
}
"""
with tempfile.TemporaryDirectory(prefix='morpho-routing-') as tmp:
    p=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';p.write_text(code)
    subprocess.run(['g++','-std=c++11','-DNIKEL_CAMERA_MORPHO_ROUTING=1','-fsanitize=address,undefined','-I'+str(r/'remaining/compat/camadapter'),str(p),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS: actual parent factory, updateShotMode, HHT 3A helper and takePicture entry; mock providers; ASan/UBSan. Real camera capture not executed.')
