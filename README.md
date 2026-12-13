# Xiaomi Redmi Note 4 (Nikel)

Device configuration for LineageOS 13.0 / Android 6.0.1.

| Component | Specification |
| --- | --- |
| Platform | MediaTek MT6797 (Helio X20) |
| Architecture | ARM64 with ARM32 support |
| Display | 1080 x 1920 |
| Product | `lineage_nikel` |
| Kernel | Linux 3.18, `nikel_defconfig` |

## Source trees

| Repository | Checkout path |
| --- | --- |
| [Device](https://github.com/RM4-Nikel/android_device_xiaomi_nikel/tree/cm-13.0) | `device/xiaomi/nikel` |
| [Vendor](https://github.com/RM4-Nikel/android_vendor_xiaomi_nikel/tree/cm-13.0) | `vendor/xiaomi/nikel` |
| [Kernel](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel/tree/cm-13.0) | `kernel/xiaomi/nikel` |

All three use `cm-13.0`. A local-manifest template is in
[configs/manifest.xml](configs/manifest.xml). Previous development branches remain available as `cm-13.0-test` and `cm13-test`.

## Build

Use an Android 6 build environment with Java 8 and the AArch64 GCC 4.9 prebuilt.
Place the repositories at the paths above, apply the required platform patches
from [patches/](patches/), including `build-kernel-absolute-output.patch`
for `build/`, then run from the Android source root:

```sh
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j4 bacon
```

The kernel is built from source as `Image.gz-dtb`; no prebuilt kernel is selected.
MediaTek HAL sources are under [mtk/](mtk/). The source-kernel sensors module
uses `NIKEL_SENSORS_CUSTOM_KERNEL_BMI_FRAME=true`. B6 camera tuning and metadata
remain proprietary, and sensor OTP is applied by the kernel.

## Vendor files

```sh
device/xiaomi/nikel/extract-files.sh /path/to/unpacked-stock-dump
device/xiaomi/nikel/setup-makefiles.sh
```

The file list is [proprietary-blobs.txt](proprietary-blobs.txt).

[Русский](README.ru.md)

Regular user releases use own Nikel release keys and SELinux Enforcing.
Source basic HALs are selected by default in [mtk/hal-config.mk](mtk/hal-config.mk).
Firmware downloads: [Releases](https://github.com/RM4-Nikel/android_device_xiaomi_nikel/releases).
