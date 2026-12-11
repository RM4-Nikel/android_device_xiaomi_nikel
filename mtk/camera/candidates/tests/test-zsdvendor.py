#!/usr/bin/env python3
# Tests extracted source blocks with mocked 3A/metadata; no device access.
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[4];p=r/'camera/candidates/remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/v1/adapter/Scenario/Shot/ZsdVendorShot/ZsdVendorShot.cpp';s=p.read_text()
a=s.index('MERROR\nZsdVendorShot::\nupdateCaptureParams(');z=s.index('/******************************************************************************',a);exposure=s[a:z]
a=s.index('    Vector<MINT32> vSelectedRequestNo;');z=s.index('    sp<ZsdRequestSelector>',a);selection='Vector<MINT32> selectRequests(Vector<MINT32> vRequestNo, MINT32 shotCount){\n'+s[a:z]+'return vSelectedRequestNo;}\n'
a=s.index('            case SETTING_HDR:');a=s.index('{',a);depth=1;z=a+1
while depth:
 if s[z]=='{':depth+=1
 elif s[z]=='}':depth-=1
 z+=1
hdr='bool ZsdVendorShot::hdr(int shotCount){bool res=true;Vector<NS3Av3::CaptureParam_T> vHdrCaptureParams;Vector<SettingSet> vSettings;\n'+s[a+1:z-1]+'return res;}\n'
code=r'''
#include <cassert>
#include <cstdint>
#include <cstring>
#include <vector>
#include <map>
#include <initializer_list>
using MERROR=int;using MINT32=int32_t;using MUINT32=uint32_t;using MINTPTR=intptr_t;using MUINT8=uint8_t;
constexpr int OK=0;constexpr int E3ACtrl_GetExposureInfo=1,E3ACtrl_GetExposureParam=2,E3ACtrl_GetCaptureDelayFrame=3;
constexpr int MTK_3A_AE_CAP_PARAM=0x30002,MTK_FOCUS_PAUSE=0x3000c,MTK_CONTROL_SCENE_MODE=0x10010,MTK_CONTROL_SCENE_MODE_HDR=18;
#define LOG_TAG "ZsdVendorShot"
#define MY_LOGD_IF(...) ((void)0)
template<class T>using Vector=std::vector<T>;
template<class T>struct Type2Type{};
struct ExpSettingParam_T{};
namespace NS3Av3 {struct CaptureParam_T{uint32_t other0,u4Eposuretime,u4AfeGain,u4IspGain,other1,u4FlareOffset,other2,other3,other4;};}
using NS3Av3::CaptureParam_T;
static CaptureParam_T original={11,22,33,77,55,66,88,99,111};static unsigned delay;static std::vector<int> calls;
struct IHal3A {enum {E_Camera_3=1};static IHal3A* createInstance(int,int,const char*);void send3ACtrl(int ctrl,MINTPTR ptr,int){calls.push_back(ctrl);if(ctrl==2) *reinterpret_cast<CaptureParam_T*>(ptr)=original;if(ctrl==3)*reinterpret_cast<unsigned*>(ptr)=delay;}void destroyInstance(const char*){calls.push_back(4);}};
static IHal3A hal;IHal3A* IHal3A::createInstance(int ver,int id,const char* user){assert(ver==1&&id==3&&!strcmp(user,LOG_TAG));calls.push_back(0);return &hal;}
struct IMetadata {
 struct Memory:std::vector<uint8_t>{void* editArray(){return data();}};
 struct IEntry {int key;std::vector<uint8_t> value;IEntry(int tag):key(tag){}int tag()const{return key;}void push_back(const Memory& m,Type2Type<Memory>){value=m;}void push_back(uint8_t v,Type2Type<uint8_t>){value={v};}};
 std::map<int,std::vector<uint8_t>> entries;void update(int t,const IEntry&e){entries[t]=e.value;}
};
struct SettingSet {IMetadata appSetting,halSetting;};
struct ZsdVendorShot {
 int getOpenId(){return 3;}MERROR updateCaptureParams(MINT32,Vector<CaptureParam_T>&);bool hdr(int);
 struct {IMetadata mAppSetting,mHalSetting;}mShotParam;
 struct {int count=0;void setSourceCnt(int n){count=n;}}mEncJob;
 std::vector<Vector<SettingSet>> submissions;int failAt=-1;
 bool applyRawBufferSettings(Vector<SettingSet> settings,int count){assert(count==1);submissions.push_back(settings);return (int)submissions.size()!=failAt;}
};
'''+exposure+selection+hdr+r'''
int main(){
for(int n:{0,1,3})for(unsigned d:{0u,2u}){delay=d;calls.clear();ZsdVendorShot shot;Vector<CaptureParam_T> v;assert(shot.updateCaptureParams(n,v)==0);assert(v.size()==n+d);assert(calls==std::vector<int>({0,1,2,3,4}));for(size_t i=0;i<v.size();++i){auto expected=original;if(i<(unsigned)n)expected.u4IspGain=1024;assert(!memcmp(&v[i],&expected,sizeof expected));}}
for(int n:{-1,0,1,3,7}){auto v=selectRequests({10,20,30},n);if(n<0||n>=3)assert(v==Vector<int>({10,20,30}));else {Vector<int> expected={10,20,30};expected.resize(n);assert(v==expected);}}
}
'''
code=code.rsplit('\n}',1)[0]+r'''
for(unsigned d:{0u,2u})for(int fail:{-1,1,3}){delay=d;ZsdVendorShot shot;shot.failAt=fail;shot.mShotParam.mAppSetting.entries[99]={7};shot.mShotParam.mHalSetting.entries[98]={8};bool result=shot.hdr(1);assert(shot.mEncJob.count==1);assert(shot.submissions.size()==1+d);assert(result==((int)(1+d)!=fail));for(size_t batch=0;batch<shot.submissions.size();++batch){const auto& settings=shot.submissions[batch];assert(settings.size()==batch+1);for(size_t i=0;i<settings.size();++i){auto app=settings[i].appSetting.entries;auto hal=settings[i].halSetting.entries;assert(app[99]==Vector<uint8_t>({7})&&hal[98]==Vector<uint8_t>({8}));assert(app[MTK_CONTROL_SCENE_MODE]==Vector<uint8_t>({18}));assert(hal[MTK_FOCUS_PAUSE]==Vector<uint8_t>({(uint8_t)(i!=0)}));auto expected=original;if(i==0)expected.u4IspGain=1024;assert(hal[MTK_3A_AE_CAP_PARAM].size()==36);assert(!memcmp(hal[MTK_3A_AE_CAP_PARAM].data(),&expected,36));}}}
}
'''
with tempfile.TemporaryDirectory(prefix='zsdvendor-test-') as tmp:
 src=Path(tmp)/'test.cpp';exe=Path(tmp)/'test';src.write_text(code)
 subprocess.run(['g++','-std=c++11','-Wall','-Wextra','-Wno-sign-compare','-fsanitize=address,undefined',str(src),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
print('PASS: extracted exposure method, request selector block and HDR request block; delay order, counts, request prefixes, metadata packet/focus/scene, growing submissions and last-result behavior; ASan/UBSan. Not a full hardware pipeline test.')
