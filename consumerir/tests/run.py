#!/usr/bin/env python3
from pathlib import Path
import subprocess
import tempfile
hal=Path(__file__).resolve().parents[1]
root=hal.parents[3]
with tempfile.TemporaryDirectory(prefix='nikel-ir-test-') as tmp:
    test=Path(tmp)/'test'
    subprocess.run(['gcc','-std=gnu11','-Wall','-Wextra','-Werror','-pthread',
        '-fsanitize=address,undefined','-fno-omit-frame-pointer','-g',
        '-I'+str(root/'hardware/libhardware/include'),'-I'+str(root/'system/core/include'),
        str(hal/'tests/test.c'),'-o',str(test)],check=True)
    subprocess.run([str(test)],check=True)
