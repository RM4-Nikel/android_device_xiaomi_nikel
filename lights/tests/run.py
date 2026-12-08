#!/usr/bin/env python3
"""Exercise ALPS lights against fake sysfs; never access phone or real LEDs."""
from pathlib import Path
import subprocess
import tempfile

lights = Path(__file__).resolve().parents[1]
root = lights.parents[3]
with tempfile.TemporaryDirectory(prefix="nikel-lights-test-") as tmp:
    tmp = Path(tmp)
    (tmp / "cutils").mkdir()
    (tmp / "cutils/log.h").write_text(
        "#define ALOGD(...) ((void)0)\n"
        "#define ALOGV(...) ((void)0)\n"
        "#define ALOGE(...) ((void)0)\n")
    subprocess.run([
        "gcc", "-I" + str(tmp), "-I" + str(lights),
        "-I" + str(root / "hardware/libhardware/include"),
        "-I" + str(root / "system/core/include"),
        str(lights / "tests/test.c"), "-pthread", "-o", str(tmp / "test"),
    ], check=True)
    subprocess.run([str(tmp / "test")], check=True)
print("PASS: brightness, same-mode LED updates, flash timing, off, HAL open/close")
