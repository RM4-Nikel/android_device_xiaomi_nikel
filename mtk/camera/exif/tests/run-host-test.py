#!/usr/bin/env python3
"""Host fixture test of the six common EXIF units, not ARM or stock execution."""
from pathlib import Path
import sys,subprocess,json
from PIL import Image
root=Path(sys.argv[1]).resolve();out=Path(sys.argv[2]).resolve();out.mkdir(parents=True,exist_ok=True)
device=root/'device/xiaomi/nikel';stub=out/'host-stubs/cutils';stub.mkdir(parents=True,exist_ok=True)
(stub/'properties.h').write_text('#pragma once\n#define PROPERTY_VALUE_MAX 92\nextern "C" int property_get(const char*,char*,const char*);\n')
cmd=['g++','-std=gnu++11','-Wno-narrowing','-fsanitize=address','-fno-omit-frame-pointer','-include','unistd.h','-include','cstdlib','-DMTKCAM_LOG_LEVEL=0']
cmd+=['-I'+str(p) for p in [out/'host-stubs',device/'mtk/camera/exif/src/common',device/'mtk/camera/hal/sdk/mtkcam',root/'system/core/include',root/'system/core/liblog/include']]
cmd+=[str(device/'mtk/camera/exif/tests/host-fixture.cpp'),*map(str,(device/'mtk/camera/exif/src/common').glob('*.cpp')),'-o',str(out/'host-fixture')]
subprocess.run(cmd,check=True,stdout=subprocess.DEVNULL,stderr=(out/'host-build.log').open('w'))
subprocess.run([str(out/'host-fixture'),str(out)],check=True)
rows=[]
for gps in [0,1]:
 data=(out/f'gps{gps}.app1').read_bytes();e=Image.Exif();e.load(data[6:]);x=e.get_ifd(34665)
 assert e[274]==6 and e[271].rstrip('\0')=='Xiaomi' and e[272].rstrip('\0')=='Redmi Note 4'
 assert x[40962]==2560 and x[40963]==1920 and x[34855]==200
 assert abs(float(x[33434])-1/60)<1e-8 and float(x[33437])==2 and float(x[37386])==3.5
 if gps:assert e.get_ifd(34853)[1]=='N' and e.get_ifd(34853)[3]=='E'
 rows.append({'gps':bool(gps),'bytes':len(data),'orientation':6,'dimensions':[2560,1920],'iso':200,'exposure':'1/60','f_number':2,'focal_length':3.5,'guards_preserved':True})
(out/'host-fixtures.json').write_text(json.dumps(rows,indent=2)+'\n');print('PASS: independent EXIF parser, GPS on/off, output guards and host ASan')
