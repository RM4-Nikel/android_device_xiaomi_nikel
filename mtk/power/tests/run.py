#!/usr/bin/env python3
from pathlib import Path
import subprocess,tempfile
power=Path(__file__).resolve().parents[1]
root=power.parents[4]
with tempfile.TemporaryDirectory(prefix='nikel-power-test-') as tmp:
 tmp=Path(tmp);(tmp/'cutils').mkdir()
 (tmp/'cutils/log.h').write_text('#define ALOGW(...) test_log(__VA_ARGS__)\n#define ALOGE(...) test_log(__VA_ARGS__)\n#define ALOGI(...) test_log(__VA_ARGS__)\n')
 subprocess.run(['gcc','-std=gnu99','-Wall','-Wextra','-Werror','-pthread',
  '-I'+str(tmp),'-I'+str(root/'hardware/libhardware/include'),
  '-I'+str(root/'system/core/include'),str(power/'tests/test.c'),'-o',str(tmp/'test')],check=True)
 subprocess.run([str(tmp/'test')],check=True)
