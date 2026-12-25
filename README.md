# Xiaomi Redmi Note 4 (Nikel) — LineageOS 16 bring-up

Android 9 / MediaTek MT6797. Active branch: `lineage-16.0-test`.
The known working Android 6 release remains on `cm-13.0`.

## Sensors and SELinux

Use matching kernel and device revisions for the five dedicated sensor
nodes. Boot tests ran in Permissive. The last audit found 30 remaining
denial groups. Enforcing is still pending.

[Boot audit](docs/los16-boot-audit-20261217.md) · [Sensor, audio and MTK checks and rollback](docs/los16-sensors-audio-mtk-20261217.md)

## Hardware revisions

Use the matching [Nikel test kernel](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel/tree/lineage-16.0-test).
The latest Boot test confirmed Tianma Phantom display wake and FT5346
multitouch. Goodix initialized, but enrollment and unlock were skipped.
Phantom 2, BOE, GT915L, MXT308U and FPC1145 still need device checks.
Earlier enrollment results below apply to an earlier build.

[Installation and hardware checks](docs/los16-multirev.md)

## Graphics and camera on 16 December 2026

Nikel runs SHIFT6m HWC2 and Mali r20p0 userspace on the r18p0 kernel driver.
Both Snap cameras saved photos and videos with audio. Hardware AVC, HEVC and
VP9 playback passed at 1080p. LiveDisplay retained its tint after wake.
The short playback tests showed no rejected buffer counts or GED hint errors.

Follow the [SHIFT build instructions](tools/mali-r20p0/README.md) for both ABIs.
The generated files stay local. Without them the default build uses the older
graphics stack. See the [platform patches](patches/los16/README.md) and
[phone test report](docs/los16-hwc2-media-20261216.md). The phone used the
passthrough loader. A fresh ZIP with direct composer selection still needs testing.

[Settings launch test](docs/los16-statusbar-20261217.md) confirmed that the status bar returns to hardware composition after the animation.

[GED and DVFS measurements](docs/los16-ged-dvfs-20261217.md) show the corrected GPU frequency limits.
The [Power HAL test](docs/los16-power-interaction-20261217.md) measured fewer late frames while scrolling Settings. Window transitions showed no consistent improvement.

## GPS, FM radio and wired audio

On 16 December 2026 the Nikel test phone completed verified SUPL 2.0 sessions.
A GPS provider request obtained a fix in 146 seconds and the next GPS Test launch
in 6 seconds. The MT6631 radio played audio and wired video playback worked at
48 kHz. These checks used individual component updates. A full ZIP retest is pending.

[GPS and A-GPS tests](docs/los16-agps-20261216.md) ·
[FM and wired audio tests](docs/los16-fm-wired-20261216.md)

## Screen lock on Nikel

On the Goodix test device, a newly enrolled PIN was accepted in Settings
and after reboot. The saved finger unlocked the phone after the first PIN
unlock. An unregistered finger was rejected. Canceling a second enrollment
left the original print intact. These checks used updated services on a
userdebug phone with permissive SELinux.

[Gatekeeper and Trustonic test](docs/los16-gatekeeper-20261214.md) ·
[Goodix test and limitations](docs/los16-goodix-20261214.md)

## Bring-up status

This port boots to the desktop on Nikel. Native HWC graphics and Bluetooth ON
have device checks; full hardware validation remains in progress. SELinux is
currently permissive for bring-up. See the [hardware matrix](docs/los16-bringup-matrix-20261213.md).
The original userdebug ZIP predates the later on-device fixes; a new complete ZIP
has not yet been rebuilt.
Use the matching Nikel vendor/kernel base; do not inherit SHIFT partition sizes,
DTBO, recovery-as-boot or system-as-root settings. Keep Nikel Boot geometry,
Tianma panel, Goodix, BMI160 axes, B6 tuning/metadata/OTP, offline LED and IR fixes.

MediaTek sources are in [mtk/](mtk/). Binder/hwbinder/vndbinder backport has
passed ARM32/ARM64 UAPI layout checks and a standalone kernel build. Pie product
packaging selects source HALs over matching stock copies. Initial graphics,
audio, light, vibrator, power, IR, GNSS and credential HIDL adapters are selected;
this does not confirm runtime compatibility with the preserved legacy modules.
GPS and power compile against Pie headers. SELinux policy, neverallow checks and
file-context attribute checks pass. Domain-specific permissive policy was not added; standard Lineage userdebug
policy still contains its upstream debug domains.

Build from the Android root with Java 8 and Python 2.7 available:

```sh
LINEAGE_BUILD=nikel device/xiaomi/nikel/tools/build-los16-test.sh -j4
```

Apply the platform patch queue in [patches/los16/](patches/los16/) first.
Sensors API 1.3 batch/flush, camera/radio bridges and remaining legacy ABI/runtime
checks are still bring-up gates. CM13 patch files elsewhere in `patches/` are
references, not an applicable Pie patch queue.

Proprietary file list: [proprietary-blobs.txt](proprietary-blobs.txt).
Keep ARM32/ARM64 files and stock calibration pairs. Release keys remain outside
source control. No hardware compatibility is claimed from source sync alone.

[Русский](README.ru.md)

Test `userdebug`/`eng` Boot images temporarily request global SELinux permissive
through `androidboot.selinux=permissive` for hardware AVC collection. Policy
compilation and neverallow checks remain enabled. `user` builds do not receive
this command-line override. Runtime mode must still be checked after boot.

[Initial full build and open gates](docs/los16-build-20261213.md).

Wi-Fi bring-up and runtime validation: [2026-12-13 report](docs/los16-wifi-bringup-20261213.md).

[Hotspot and microSD tests](docs/los16-msdc-softap-20261217.md) confirmed tethering
with a connected client in both 2.4 GHz and 5 GHz modes. Android mounted a
16 GB FAT card after reboot and passed the filesystem and sample read checks.
Use the matching kernel with [Wi-Fi patch 0016](patches/los16/0016-nikel-wmt-softap.patch).

The 13 December audit covered seven patches and device-local HAL selection and Bluetooth transport. See [audit](docs/los16-platform-patch-cleanup-20261213.md).

The platform cleanup candidate has been installed without a data wipe: [phone test](docs/los16-platform-cleanup-phone-test-20261213.md). Wi-Fi reconnect and Bluetooth peripheral connection are verified; the user confirmed smooth graphics without artifacts. Bluetooth media and call audio remain untested in this installation.
