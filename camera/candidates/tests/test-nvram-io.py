#!/usr/bin/env python3
"""Exercise actual NVRAM file helpers in a temporary directory, never a device."""
from pathlib import Path
import tempfile, subprocess, os
base=Path(__file__).resolve().parents[1]
s=(base/'next/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/aaa/source/IPv1.1/nvram/nvram_drv.cpp').read_text()
functions=[]
for name in ['getNvFileName','writeNv','readNv']:
 start=s.index('static '+('void' if name=='getNvFileName' else 'int')+' '+name+'(')
 a=s.index('{',start);depth=1;i=a+1
 while depth:
  depth+=(s[i]=='{')-(s[i]=='}');i+=1
 functions.append(s[start:i])
prefix='#include <cstdio>\n#include <cstring>\n#include <cassert>\n#include <sys/stat.h>\n#include <unistd.h>\n#define logI(...) ((void)0)\n#define logE(...) ((void)0)\n#define MAX_FILE_PATH_LEN 100\n#define DUAL_CAMERA_MAIN_SENSOR 1\n#define DUAL_CAMERA_SUB_SENSOR 2\nstruct Mutex { struct Autolock { Autolock(Mutex&){} }; }; Mutex gNvLock;\nstatic int gIsNvInit=1;\nstatic char gFilePath[1][50]={"nv_test"};\nstatic unsigned long g_u4NvramDataSize[1]={4};\n'
suffix='#include <cstdlib>\nint main(){char dir[]="/tmp/nikel-nvram-XXXXXX";assert(mkdtemp(dir));assert(chdir(dir)==0);\nchar name[100];getNvFileName(1,0,name);assert(!strcmp(name,"nv_test_main"));getNvFileName(2,0,name);assert(!strcmp(name,"nv_test_sub"));getNvFileName(4,0,name);assert(!strcmp(name,"nv_test_main_sec"));\nchar out[4]={1,2,3,4},in[4]={};assert(readNv(1,0,in)==-1);assert(writeNv(1,0,out)==0);assert(readNv(1,0,in)==0);assert(!memcmp(in,out,4));\nFILE*f=fopen("nv_test_sub","wb");fputc(9,f);fclose(f);assert(readNv(2,0,in)==-1);assert(mkdir("nv_test_main_sec",0700)==0);assert(writeNv(4,0,out)==-1);\nunlink("nv_test_main");unlink("nv_test_sub");rmdir("nv_test_main_sec");assert(chdir("/")==0);rmdir(dir);}\n'
with tempfile.TemporaryDirectory(prefix='nikel-nvram-test-') as d:
 source=Path(d)/'test.cpp';binary=Path(d)/'test'
 source.write_text(prefix+'\n'.join(functions)+'\n'+suffix)
 subprocess.run(['g++','-std=c++11','-fsanitize=address,undefined',str(source),'-o',str(binary)],check=True)
 env=dict(os.environ,ASAN_OPTIONS='detect_leaks=0')
 subprocess.run([str(binary)],check=True,env=env)
print('PASS: sensor paths, missing/short file errors, exact read/write, directory rejection; ASan/UBSan (LSan disabled)')
