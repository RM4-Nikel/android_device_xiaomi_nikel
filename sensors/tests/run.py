#!/usr/bin/env python3
"""Check the compiled descriptor list without opening sensor devices."""
from pathlib import Path
import subprocess
import tempfile

sensors = Path(__file__).resolve().parents[1]
root = sensors.parents[3]
with tempfile.TemporaryDirectory(prefix="nikel-sensors-list-") as tmp:
    tmp = Path(tmp)
    (tmp / "cutils").mkdir()
    (tmp / "cutils/log.h").write_text("".join(
        "#define ALOG" + level + "(...) ((void)0)\n" for level in "DEIV"))
    result = subprocess.run([
        "gcc", "-std=gnu99", "-I" + str(tmp), "-I" + str(sensors),
        "-I" + str(sensors / "include"),
        "-I" + str(root / "hardware/libhardware/include"),
        "-I" + str(root / "system/core/include"),
        "-include", str(sensors / "hwmsen_custom.h"),
        str(sensors / "tests/test-list.c"), "-o", str(tmp / "test"),
    ], capture_output=True, text=True)
    if result.returncode:
        raise RuntimeError(result.stderr)
    subprocess.run([str(tmp / "test")], check=True)
    subprocess.run([
        "g++", "-I" + str(sensors), str(sensors / "tests/test-bmi.cpp"),
        "-o", str(tmp / "test-bmi"),
    ], check=True)
    subprocess.run([str(tmp / "test-bmi")], check=True)
    subprocess.run([
        "g++", "-std=c++11", "-Wall", "-Wextra", "-Werror",
        "-I" + str(sensors), str(sensors / "tests/test-fifo.cpp"),
        "-o", str(tmp / "test-fifo"),
    ], check=True)
    subprocess.run([str(tmp / "test-fifo")], check=True)
print("PASS: six configured types, unique handles, nonempty names, positive range/resolution; BMI range/mounting math; bounded FIFO parser")
