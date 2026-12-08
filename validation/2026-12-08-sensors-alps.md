# ALPS sensors source audit — 2026-12-08

The Nikel product currently installs the stock ARM64 Bosch sensors.mt6797.so.
No sensors source replacement is selected in device.mk; previous sensor fixes
only restored init/ueventd ownership and SELinux labels. Stock dependencies are
liblog, libcutils, libutils, libm, libc++, libdl and libc. The working blob remains
tracked in vendor, in proprietary-blobs.txt and its makefile. An additional
private byte-identical rollback copy is saved under
/home/ma3axata/nikel-validation/2026-12-08/sensors-alps/stock-sensors.mt6797.so.
Stock SHA256: `18b37a17d0125f12b7699304d8254a56053034b44b91f89e3bdc0cb0605fa807`.

ALPS candidate: vendor/mediatek/proprietary/hardware/sensor (generic MTK HAL),
not sensorhub/cwmcu and not the camera image-sensor HAL. It uses liblog,
libcutils, libutils, linux/hwmsensor.h and board hwmsen_custom.h. The module
contains device handlers, poll/batch/flush and a compile-time sensor list.

Read-only phone inspection found MTK devnum controls: accelerometer 7,
gyroscope 8, magnetometer 12, ALS and proximity 5. This establishes interface
presence only, not event protocol/scaling/calibration compatibility with Bosch.
The working Bosch HAL provides software fusion which cannot be assumed to be
replaced by the generic MTK source. Existing sensor calibration files and
factory partitions must not be reset or copied into the repository.

The source module will be ARM64 to match the installed HAL and selected only
with NIKEL_BUILD_SENSORS_FROM_SOURCE=true. The general ALPS flag will not select
it automatically. Stock remains default and available for rollback. No phone
installation or sensor activation is part of this build-only task.
