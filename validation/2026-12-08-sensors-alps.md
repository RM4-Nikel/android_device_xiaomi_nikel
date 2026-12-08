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

## Adaptation and final build

Imported generic ALPS sensor sources with their copyright notices retained;
ALPS-SHA256SUMS records original upstream bytes. Imported indentation/trailing
whitespace was normalized. The original makefile's source list is retained;
absolute MTK generated-tree includes were replaced with local include paths.
The local linux/hwmsensor.h comes from ALPS device/mediatek/common/kernel-headers;
hwmsen_custom.h explicitly selects accelerometer, magnetometer/orientation,
gyroscope and ALS/PS only. No sensorhub feature or extra fusion types selected.
Original generic descriptor names, ranges and event conversion code are retained;
those values are not claimed to be validated for Nikel. Generic constructors
still include other MTK driver handlers; missing-device behavior needs review
before runtime replacement. No Bosch fusion algorithms are imported or invented.

ARM64 build passed for lineage_nikel-userdebug in out-nikel-alps with
NIKEL_BUILD_SENSORS_FROM_SOURCE=true and NIKEL_BUILD_ALPS_LIBRARIES=true.
Target: sensors.mt6797. Final log: /tmp/nikel-sensors-alps-final-build.log.
Source SHA256: `78cbe105e20ad77537861482963b6fcfc1e3708c02225a9caffe12d57aa260e2`.
Artifact: out-nikel-alps/target/product/nikel/system/lib64/hw/sensors.mt6797.so.
A private source artifact copy is stored beside the rollback blobs.

ELF64/AArch64 class, exported HMI, equality with compiled intermediate,
DT_NEEDED file availability and global undefined-symbol resolution against the
recursive product dependency closure passed. Direct dependencies: liblog.so, libcutils.so, libutils.so, libc++.so, libdl.so, libc.so, libm.so.

The host descriptor test compiles sensors.c with the Android headers and an
init_nusensors stub that cannot open devices. It verifies six expected types,
unique handles, names/vendor and positive ranges/resolutions. It passed after
the final import. This is not a test of sensor events or hardware support.
Inherited warnings include duplicate sensor-type macros between platform and
MTK kernel headers, unused code/parameters, and generic project recipe warnings;
no sensors recipe collision or compilation error was reported.

Rollback preservation: read-only backup from the phone matches the vendor blob
exactly (18b37a17d0125f12b7699304d8254a56053034b44b91f89e3bdc0cb0605fa807).
Vendor has no changes. Phone System, Boot, calibration data and factory partitions
were not modified. Source selection stays independent of the general ALPS flag.
When changing providers in the same output directory, remove the generated HAL
output or use separate output directories to avoid stale make copy timestamps.

Remaining: kernel event compatibility/units/timestamps, activation and cancellation,
poll/batch/flush behavior, light/proximity and wake-up behavior, magnetometer/
orientation calibration and Bosch-equivalent fusion coverage. No installation,
full ZIP build or push was performed. The working stock HAL remains on the phone.

## Phone test: regression, investigation and rollback

The build-only status above is superseded by this test. The initial source HAL
was installed in TWRP with root:root 0644 system_file labels and byte-for-byte
verification. Android booted; sensorservice enumerated the six MTK descriptors
and AOSP virtual sensors. The user confirmed light and proximity work, but motion
sensors did not. A temporary public SensorManager probe confirmed registration
success is not enough: a 25-second capture had no accelerometer events, 4932 gyro
samples with all components zero, 1233 zero magnetic samples and zero orientation.

Separate commits:
- 0a57314: protect the poll buffer from negative/out-of-range driver read counts;
  found during source review, not claimed to explain the zero samples.
- 8e200b0: optional NIKEL_SENSORS_TRACE=true bounded first-frame/control logging;
  reads only runtime control attributes, not calibration profiles.
- 221d261: experimental native bmi160_acc input selection, range-derived SI
  scaling and mounting direction 3 from the stock DTB. Pure math tests pass.
- dd3d19f: restore the declared-but-commented input lookup implementation,
  using bounded paths and device-name matching rather than hard-coded event IDs.

The native adapter opened bmi160_acc, read range=5 and scale=0.0011971, and saw
an initial ABS XYZ/SYN frame. It still did not deliver a continuous accelerometer
stream. This change is a candidate, not a validated accelerometer fix. The second
25-second capture again had no accelerometer results and all-zero gyro/magnetic/
orientation samples. Raw diagnostic logs and sensorservice snapshots are stored
privately under the rollback directory above.

Native controls while requests were active showed acc_op_mode=1,
acc_event_mode=1, enable_timer=0, gyro_op_mode="suspend mode", and msensor/op_mode=1.
Thus MTK activation did not establish all required native streams. No guessed
power-mode/register changes, calibration resets or constant/fabricated motion
values were used to disguise this failure. Original Bosch HAL disassembly shows
its dedicated BstSensorAccel/native input path; sources fetched from the kernel
forks were used only for comparison and were not assumed identical to the
installed stock kernel. Further porting requires the actual native BMI160/FIFO
and YAS537 data/control protocols and validation of scaling, timing and fusion.

The diagnostic APK using a system shared UID failed to install with
INSTALL_FAILED_INVALID_INSTALL_LOCATION; it was not used. Bounded tracing was
instead performed within the experimental HAL. The ordinary org.nikel.sensorprobe
APK was removed after captures. No privilege/SELinux relaxation was introduced.

The original Bosch HAL was restored through TWRP and read back byte-for-byte,
SHA256 18b37a17d0125f12b7699304d8254a56053034b44b91f89e3bdc0cb0605fa807.
Boot, Data, calibration profiles and factory partitions were unchanged.
Experimental artifacts remain private for further development. Their generated
System output copy was removed so a subsequent default build cannot retain a
newer experimental binary through make timestamps; it will copy the stock blob.
The opt-in source flag remains disabled by default. No full ZIP build or push.

Post-rollback checks passed: sys.boot_completed=1, original HAL SHA256 matches,
Bosch descriptors returned in sensorservice, accelerometer event history is
populated, SELinux remains Enforcing. This confirms restoration of the prior
provider, not a successful ALPS motion-sensor port.

## Subsequent BMI160 FIFO work

The earlier rollback remains part of the test history. Native BMI160 FIFO and ODR
handling are now implemented; the final 25-second test recorded 1213 events at
48.713 Hz for a 50 Hz request, with zero backward/future timestamps. The user
explicitly chose to leave the experimental HAL installed for further debugging.
Gyro/magnetometer are still incomplete; Bosch rollback copies are retained.
[Detailed research, final artifact and limits](2026-12-08-bmi160-fifo.md).
