#!/usr/bin/env python3
"""Check the compiled descriptor list without opening sensor devices."""
from pathlib import Path
import subprocess
import tempfile

sensors = Path(__file__).resolve().parents[1]
root = sensors.parents[4]
with tempfile.TemporaryDirectory(prefix="nikel-sensors-list-") as tmp:
    tmp = Path(tmp)
    (tmp / "cutils").mkdir()
    (tmp / "cutils/log.h").write_text("".join(
        "#define ALOG" + level + "(...) ((void)0)\n" for level in "DEIV"))
    (tmp / "utils").mkdir()
    (tmp / "utils/SystemClock.h").write_text("#pragma once\n#include <stdint.h>\nnamespace android { inline int64_t elapsedRealtimeNano() { static int64_t t=1000000000; return t+=30000000; } }\n")
    for defines in ([], ["-DNIKEL_PIE_SENSOR_API"]):
        result = subprocess.run([
            "gcc", *defines, "-std=gnu99", "-I" + str(tmp), "-I" + str(sensors),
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
    (tmp / "shared/linux").mkdir(parents=True)
    (tmp / "shared/linux/hwmsensor.h").write_text("#pragma once\n#define ID_ACCELEROMETER 0\n#define ID_GYROSCOPE 3\n#define ID_MAGNETIC 1\n#define ID_ORIENTATION 2\n")
    subprocess.run([
        "g++", "-std=c++11", "-pthread", "-Wall", "-Wextra", "-Werror", "-Wno-unused-variable",
        "-I" + str(tmp / "shared"),
        "-I" + str(tmp), "-I" + str(sensors), "-I" + str(sensors / "include"),
        "-I" + str(root / "hardware/libhardware/include"),
        "-I" + str(root / "system/core/include"),
        str(sensors / "tests/test-shared.cpp"), "-o", str(tmp / "test-shared"),
    ], check=True)
    subprocess.run([str(tmp / "test-shared")], check=True)
    subprocess.run([
        "g++", "-std=c++11", "-Wall", "-Wextra", "-Werror",
        "-I" + str(sensors), str(sensors / "tests/test-yas.cpp"),
        "-o", str(tmp / "test-yas"),
    ], check=True)
    subprocess.run([str(tmp / "test-yas")], check=True)
    subprocess.run([
        "g++", "-std=c++11", "-Wall", "-Wextra", "-Werror",
        "-I" + str(sensors), str(sensors / "tests/test-orientation.cpp"),
        "-o", str(tmp / "test-orientation"),
    ], check=True)
    subprocess.run([str(tmp / "test-orientation")], check=True)
    subprocess.run([
        "g++", "-std=c++11", "-pthread", "-Wall", "-Wextra", "-Werror", "-Wno-unused-variable",
        "-I" + str(tmp / "shared"), "-I" + str(tmp), "-I" + str(sensors),
        "-I" + str(root / "hardware/libhardware/include"),
        "-I" + str(root / "system/core/include"),
        str(sensors / "tests/test-orientation-lifecycle.cpp"),
        "-o", str(tmp / "test-orientation-lifecycle"),
    ], check=True)
    subprocess.run([str(tmp / "test-orientation-lifecycle")], check=True)
print("PASS: six configured types, unique handles, nonempty names, positive range/resolution; BMI range/mounting math; bounded FIFO parser; YAS537 signed units/bounded native parser")
