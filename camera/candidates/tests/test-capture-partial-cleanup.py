#!/usr/bin/env python3
"""Run actual capture teardown for incomplete builder stages and repeated cleanup."""
from pathlib import Path
import subprocess,tempfile,os
r=Path(__file__).resolve().parents[1]
s=(r/'remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/LegacyPipeline/LegacyPipelineCapture.cpp').read_text();a=s.index('MVOID\nLegacyPipelineCapture::\nonLastStrongRef(');b=s.index('\n}',a)+2
code=r'''
#include <memory>
#include <vector>
#include <cassert>
#define FUNC_START ((void)0)
#define FUNC_END ((void)0)
using MVOID=void;
struct Obj{static int flushes,drains;void flush(){++flushes;}void waitUntilDrained(){++drains;}};int Obj::flushes=0;int Obj::drains=0;
struct Providers:std::vector<std::shared_ptr<Obj>>{std::shared_ptr<Obj>&editValueAt(int i){return at(i);}};
struct LegacyPipelineCapture{std::shared_ptr<Obj>mpPipelineContext,mpResultProcessor,mpTimestampProcessor,mpRequestBuilder;Providers vStreamBufferProvider;std::vector<int>vImageStreamInfo;void onLastStrongRef(const void*);};
'''+s[a:b]+r'''
int main(){for(int flags=0;flags<8;++flags){LegacyPipelineCapture p;if(flags&1)p.mpPipelineContext=std::make_shared<Obj>();if(flags&2)p.mpResultProcessor=std::make_shared<Obj>();p.vStreamBufferProvider.push_back(nullptr);if(flags&4)p.vStreamBufferProvider.push_back(std::make_shared<Obj>());p.mpTimestampProcessor=std::make_shared<Obj>();p.mpRequestBuilder=std::make_shared<Obj>();p.vImageStreamInfo.push_back(1);int f=Obj::flushes,d=Obj::drains;p.onLastStrongRef(nullptr);assert(Obj::flushes-f==((flags&1)!=0)+((flags&2)!=0)+((flags&4)!=0));assert(Obj::drains-d==((flags&1)!=0));assert(!p.mpPipelineContext&&!p.mpResultProcessor&&!p.mpTimestampProcessor&&!p.mpRequestBuilder&&p.vStreamBufferProvider.empty()&&p.vImageStreamInfo.empty());f=Obj::flushes;p.onLastStrongRef(nullptr);assert(f==Obj::flushes);}}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/'test.cpp';p.write_text(code);subprocess.run(['g++','-std=c++11','-fsanitize=address,undefined',str(p),'-o',d+'/test'],check=True);subprocess.run([d+'/test'],check=True,env=dict(os.environ,ASAN_OPTIONS='detect_leaks=0'))
print('PASS: actual capture cleanup, partial builders, null providers and repeated teardown; ASan/UBSan')
