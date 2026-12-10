#!/usr/bin/env python3
# Tests the extracted source method with mocked Android callbacks; no device access.
from pathlib import Path
import subprocess
import tempfile
p=Path(__file__).resolve().parents[3]/'camera/candidates/remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/v1/adapter/Default/v3/DefaultAdapter.cpp'
s=p.read_text();start=s.index('void\nCamAdapter::\ndoNotifyCb(');end=s.index('/******************************************************************************',start);body=s[start:end]
prefix=r'''
#include <cstdint>
#include <cstring>
#include <cassert>
#include <memory>
using MINT32 = int32_t;
using MINTPTR = intptr_t;
#define MY_LOGW(...) ((void)0)
#define MY_LOGD2(...) ((void)0)
#define MTK_CAMERA_MSG_EXT_DATA_OT 5
#define MTK_CAMERA_MSG_EXT_DATA_AF 2
#define CAMERA_MSG_PREVIEW_METADATA 0x1000
#define MTK_CAMERA_MSG_EXT_DATA ((int)0x80000000)
struct camera_memory { void* data; size_t size; void (*release)(camera_memory*); };
struct IFrameworkCBThread { enum { CALLBACK_TYPE_DATA=1 }; struct callback_data {int callbackType,type; camera_memory* pMemory;void* pMetadata;}; void postCB(callback_data&) {} };
struct Info {camera_memory* (*mRequestMemory)(int,size_t,unsigned,void*);void (*mDataCb)(int,camera_memory*,unsigned,void*,void*);void* mCbCookie;};
struct CamAdapter {std::shared_ptr<Info> mpCamMsgCbInfo;std::shared_ptr<IFrameworkCBThread> mpFrameworkCBThread;void doNotifyCb(MINT32,MINTPTR,MINTPTR,MINTPTR);void doDataCallback(int32_t,void*,uint32_t);};
static int calls,releases,mode;static size_t requested;static unsigned char storage[64];static camera_memory mem;
static void release(camera_memory*) {++releases;}
static camera_memory* allocate(int fd,size_t size,unsigned count,void*) {assert(fd==-1 && count==1);requested=size;if(mode==1)return nullptr;mem={mode==3?nullptr:storage,mode==2?size-1:size,release};return &mem;}
static void callback(int type,camera_memory* m,unsigned index,void* metadata,void* cookie){assert(type==0x1000 && index==0 && !metadata && cookie==(void*)42);assert(m==&mem);++calls;}
'''
suffix=r'''
int main(){CamAdapter a;a.mpCamMsgCbInfo=std::make_shared<Info>(Info{allocate,callback,(void*)42});int32_t packet[]={1,4,123};
a.doDataCallback(5,packet,sizeof packet);assert(calls==1&&releases==1&&requested==12&&!memcmp(storage,packet,12));
calls=releases=0;
for(int msg=0;msg<8;++msg) if(msg!=5) a.doNotifyCb(msg,123,456,789);
assert(!calls&&!releases);
a.doNotifyCb(5,123,456,789);assert(calls==1&&releases==1&&requested==12&&!memcmp(storage,packet,12));
int32_t negative[]={1,4,-1};a.doNotifyCb(5,-1,0,0);assert(calls==2&&!memcmp(storage,negative,12));
if(sizeof(MINTPTR)>4){MINTPTR large=static_cast<MINTPTR>(0x10000007bLL);a.doNotifyCb(5,large,0,0);assert(calls==3&&!memcmp(storage,packet,12));}
for(mode=1;mode<=3;++mode){calls=releases=0;a.doDataCallback(5,packet,12);assert(!calls);assert(releases==(mode==1?0:1));}
mode=0;calls=releases=0;a.doDataCallback(5,nullptr,12);a.doDataCallback(5,packet,0);assert(!calls&&!releases);
a.mpCamMsgCbInfo->mDataCb=nullptr;a.doDataCallback(5,packet,12);assert(!releases);
a.mpCamMsgCbInfo.reset();a.doDataCallback(5,packet,12);assert(!calls&&!releases);
}
'''
with tempfile.TemporaryDirectory(prefix='nikel-ot-test-') as tmp:
    source=Path(tmp)/'test.cpp'; binary=Path(tmp)/'test'
    source.write_text(prefix+body+suffix)
    subprocess.run(['g++','-std=c++11','-Wall','-Wextra','-Wno-sign-compare','-fsanitize=address,undefined','-o',str(binary),str(source)],check=True)
    subprocess.run([str(binary)],check=True)
print('PASS: extracted doNotifyCb + doDataCallback; ignored messages, 12-byte packet, ext1 truncation, allocation failures and invalid input; ASan+UBSan')
