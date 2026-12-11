# Custom-kernel YAS537 compass and BMI160 mounting — 2026-12-11

## Compass correction

Commit 947a9fa. Custom-kernel yamaha537 yas537_o_get_data returns zero Euler
angles. The HAL previously selected generic MTK input because yas537_raw was
absent. This explains a working magnetometer with constant zero orientation.

MagneticSensor now identifies the custom yamaha537 generic input after the
stock-native path has been tried. It derives heading/pitch/roll using the existing
NikelOrientation math, the same working magnetic input and fresh shared BMI160
gravity. It owns the magnetic channel whenever either client is active, never
enables the zero-filled kernel Euler channel, and does not start a second rawdata
reader. Orientation-only subscriptions internally acquire/release acceleration.
Stale gravity, invalid/degenerate vectors and unrequested public magnetic events
are rejected; heading accuracy remains UNRELIABLE. No calibration values changed.

## Measured axes

Separate commit 81554a0. User reported swapped sides. On kernel #4:
- Speaker-up portrait produced approximately (+10.4,0,0) m/s2 in the old HAL.
- Right edge down produced approximately (0,+9.1,0) m/s2.
- Earlier screen-up samples had positive Z.

The explicit NIKEL_SENSORS_CUSTOM_KERNEL_BMI_FRAME=true flag maps register axes
as (rawY,-rawX,rawZ), a proper 90-degree rotation, for both ACC and GYR. Regression
pose tests cover +Y portrait, -X right edge down and +Z screen up. Stock native
FIFO mapping remains the default when the flag is unset. This candidate is for
the current source kernel; do not put it on the stock-kernel build without
restoring the normal mapping/provider. The user subsequently confirmed correct sides and automatic screen rotation.
No absolute heading accuracy claim is made.

## Build and installation

Existing JDK8/Python2 CM13 environment, OUT_DIR=out-nikel-alps,
NIKEL_BUILD_SENSORS_FROM_SOURCE=true, NIKEL_BUILD_ALPS_LIBRARIES=true and
NIKEL_SENSORS_CUSTOM_KERNEL_BMI_FRAME=true. make -j6 sensors.mt6797 succeeded.
This module is intentionally ARM64, matching system_server; no unused ARM32
provider was added. Existing warnings in ALPS sources remain; no build errors.
Existing host tests passed: descriptor list, ranges/mounting, bounded ring
parser, shared stream lifecycle, YAS537 units and orientation math/lifecycle.

Installed /system/lib64/hw/sensors.mt6797.so SHA256:
9cd9322f5c864d52b8e7d1c69f06c63be923bec20f6aa1e0c766a5adc3df1d3a.
Transfer and installed bytes were read back and compared exactly on the host
(Android shell has no sha256sum). Mode 0644, root:root, system_file context.
After reboot System is confirmed ro; SELinux Enforcing. Kernel remains #4.
No Boot write, Data wipe, camera/tuning/metadata/OTP or vendor change in this task.

## Runtime checks

A temporary clean-exit app_process probe used SensorManager, not fake events.
Stock/general sensor-test app was stopped before the orientation-only check.
- Orientation-only, 6 seconds: 142 events, nonzero yaw ~182–184 degrees,
  pitch ~-4.8, roll ~-6.0. No backward or future timestamps.
- 30-second observation: 742 events, no backward/future timestamps. Small angle
  span indicates an almost stationary phone; this capture alone does not prove
  a controlled 90-degree movement. Subsequent user confirmation is recorded below.
- Combined ACC/MAG/ORI/GYR, 6 seconds: 303/142/142/301 events respectively,
  no backward/future timestamps. system_server remained PID 832.
- After unregister: gsensor/enable_timer=0 and msensor/op_mode=0, demonstrating
  both internal dependencies stopped. No fatal signal/FATAL EXCEPTION in the
  captured post-update logcat. Subsequent user confirmation is recorded below.

## Rollback

Private artifacts: workspace kernel-test/2026-12-11/compass.
rollback/sensors.mt6797.so is the previously working HAL, SHA256
3f90cf37ec81c441104678b5c625ae41572ebc47686f70561f035479d0b171cc.
rollback/boot-before.raw.img is a fresh full 16 MiB backup of kernel #4, SHA256
438206cefede0c7d36d36a1fe8dae8af4ac4532b383f14a153a205ee241dee38.
To revert this change, restore the saved HAL to /system/lib64/hw with root:root,
0644 and system_file context, remount read-only/reboot. No Boot restore is
needed for HAL-only rollback. Original stock Boot/Bosch rollback copies also
remain available separately. Switching to stock Boot requires a matching HAL
without the custom register-axis flag.
No GitHub push or full ZIP build performed.

## Confirmed working checkpoint

The user confirmed: compass works, sides are correct and automatic screen
rotation is correct. This closes the earlier user-visible validation items;
absolute calibrated heading accuracy and long-term sleep/drain remain untested.

Fresh read-only inspection on 11 December 2026 confirms kernel #4 and the exact
installed HAL hash documented above. Android boot_completed=1, SELinux Enforcing,
System mounted ro. At capture, kernel uptime was 4110.07 seconds. system_server
remained PID 832, matching the initial post-installation check. This establishes
continuity between these observations, not continuous monitoring of all services.
The captured logcat has no FATAL EXCEPTION, Fatal signal, ANR in or watchdog-kill
matches; captured dmesg has no kernel panic/Oops/old null-LCM failure matches.
Both buffers are bounded snapshots. SensorService records activation of the
sensor-test compass and gyro and current WindowOrientationListener acceleration
and AutomaticBrightnessController lighting subscriptions. No new motion probe
or settings change was needed for this confirmation.

A fresh exact working pair and private logs are preserved in workspace
kernel-test/2026-12-11/compass/confirmed:
- boot-working.raw.img: complete 16 MiB Boot partition, SHA256
  438206cefede0c7d36d36a1fe8dae8af4ac4532b383f14a153a205ee241dee38.
- sensors.mt6797.so: 228032 bytes, SHA256
  9cd9322f5c864d52b8e7d1c69f06c63be923bec20f6aa1e0c766a5adc3df1d3a.
- verification.json: private artifact hashes and inspection results.

Pre-change rollback copies remain in compass/rollback. This checkpoint changes
only documentation: no phone write, reboot, build, camera/OTP modification or
GitHub push was performed. The front B6 camera remains a separate open issue.

Later working checkpoint: [Boot#9 cameras, FM and wired headphones](2026-12-11-custom-kernel-working.md).
The front-camera issue recorded above was subsequently fixed; the custom BMI
frame flag and measured axis mapping remain required.
