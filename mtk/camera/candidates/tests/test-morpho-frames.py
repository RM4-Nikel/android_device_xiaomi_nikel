#!/usr/bin/env python3
from pathlib import Path
import subprocess,tempfile
r=Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory(prefix='morpho-frame-') as tmp:
    exe=Path(tmp)/'test'
    subprocess.run(['g++','-std=c++11','-fsanitize=address,undefined','-I'+str(r/'morpho/shots'),str(Path(__file__).with_suffix('.cpp')),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS: actual row copy with padded Y/UV strides, truncated planes, null pointers and overflow-sized rows; ASan/UBSan. Not pipeline validation.')
