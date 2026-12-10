#!/usr/bin/env python3
# Compile the actual wrapper sources with mock DSOs; never contacts a device.
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[1]/'morpho'
with tempfile.TemporaryDirectory(prefix='morpho-test-') as tmp:
 t=Path(tmp);(t/'cutils').mkdir();(t/'cutils/properties.h').write_text('#pragma once\n#define PROPERTY_VALUE_MAX 92\nextern "C" int property_get(const char*,char*,const char*);\n')
 subprocess.run(['g++','-std=c++11','-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer','-I'+str(t),'-I'+str(r),str(r/'hdr.cpp'),str(r/'hht.cpp'),str(Path(__file__).with_name('test-morpho.cpp')),'-o',str(t/'test')],check=True);subprocess.run([str(t/'test')],check=True)
print('PASS: actual HDR/HHT wrapper sources with mocked algorithms, planes/counts/constants, result copies, failure/cleanup paths and descriptor lifetime; ASan/UBSan. Not real algorithm or camera validation.')
