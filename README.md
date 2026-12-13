# Xiaomi Redmi Note 4 (Nikel) — LineageOS 16 bring-up

Android 9 / MediaTek MT6797. Active branch: `lineage-16.0-test`.
The known working Android 6 release remains on `cm-13.0`.

This is a port in progress, not a build-ready or device-tested Pie release.
Use the matching Nikel vendor/kernel base; do not inherit SHIFT partition sizes,
DTBO, recovery-as-boot or system-as-root settings. Keep Nikel Boot geometry,
Tianma panel, Goodix, BMI160 axes, B6 tuning/metadata/OTP, offline LED and IR fixes.

MediaTek sources are in [mtk/](mtk/). Initial product inheritance and extraction
helpers now use `vendor/lineage`. Next gates are Binder/hwbinder kernel support,
sensors API 1.3 batch/flush, HIDL service packaging, graphics and legacy blob
compatibility. Audio, camera, RIL and SELinux platform patches require explicit
Pie ports; CM13 patch files in [patches/](patches/) are references, not an
applicable Pie patch queue.

Proprietary file list: [proprietary-blobs.txt](proprietary-blobs.txt).
Keep ARM32/ARM64 files and stock calibration pairs. Release keys remain outside
source control. No hardware compatibility is claimed from source sync alone.

[Русский](README.ru.md)
