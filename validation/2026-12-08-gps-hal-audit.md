# Next HAL: GPS source-provider audit — 2026-12-08

## Selection

Lights, vibrator, sensors and power have already been ported and exercised.
consumerir and memtrack are already selected by NIKEL_BUILD_ALPS_LIBRARIES.
The connected Nikel exposes Mali gpu_memory and ION clients, and dumpsys meminfo
for SystemUI reports GL mtrack=7156 KiB, EGL mtrack=5359 KiB in this snapshot.
The initial suggestion that this device uses PowerVR was incorrect. The actual
Mali implementation is not a new HAL port; these numbers alone do not validate
all allocation accounting. GPS is selected as the next source-provider task.

## Working state and rollback

Both installed stock GPS HALs were pulled, without replacing any phone file:
ARM32 42788 bytes, SHA256
e56455dc6c7c35d337494ca64878b7074595a493921f6c75a9063aaf8be132ec;
ARM64 51400 bytes, SHA256
9407a66bf9b01e7221084da424a13b6798e40bc0108ab51d40d8bf7628d7c52f.
Private copies: /home/ma3axata/nikel-validation/2026-12-08/gps-hal/
lib-gps.mt6797.working.so and lib64-gps.mt6797.working.so.
The previously validated stock mnld/libmnl/firmware and current Boot remain
unchanged. No root ADB, GPS reset or aiding/calibration-data deletion was used.

## Local ALPS implementation

The actual Android.mk selects gps_mtk_aosp.c, not gps_mtk.c. It includes the MTK
GPS extension header and mtk_agps_common.h; EPO support optionally adds libepos
and curl. Shared dependencies include liblog, libcutils, libhardware, libcurl,
libandroid_runtime, libnativehelper, libcrypto, libssl and libz. Its default
recipe does not explicitly build both ABIs.

The selected code sends one-byte MNL_CMD_* requests to filesystem datagram
endpoint /data/gps_mnl/hal2mnld and receives via /data/gps_mnl/mnld2hal. The
working stock HAL instead exports hal2mnl_gps_* and mnl2hal_hdlr and contains
abstract socket names mtk_hal2mnl and mtk_mnl2hal. The similar names do not prove
that command IDs, payload layouts and callback semantics are compatible.
A direct drop-in of this ALPS source HAL is therefore not justified.

## Newer MTK reference

A pinned public implementation uses the same abstract socket names and a
versioned integer command protocol (HAL_MNL_INTERFACE_VERSION=1):
[MTK GPS HAL reference](https://github.com/almondnguyen/android_device_samsung_grandppltedx/tree/d2e39584d1ddec2190266752b49dd3ab36e362cb/mtk/gps/gps_hal).
It was downloaded to /tmp/nikel-gps-hal-import for comparison only; no reference
source was copied into the product tree or selected by the build.

It is not immediately CM13-compatible either: gps_mtk.h includes gps_internal.h
(absent here), gpshal.c uses GnssSystemInfo/set_system_info_cb and the worker
calls gnss_sv_status_cb and GNSS measurement/navigation callbacks from the newer
Android GPS ABI. CM13 hardware/gps.h exposes the legacy API. Replacing that
platform header globally or casting callback structures is not an acceptable
adaptation. Matching socket names alone does not establish compatibility with
the current stock daemon's satellite payload.

## Required adaptation and validation

Keep the working vendor provider as default. Before installing a candidate,
confirm stock mnld command IDs/version and wire field layouts, build an explicit
CM13 callback adapter with bounded satellite/measurement conversion, and keep
newer callbacks outside the CM13 ABI. Source selection should be separate from
the general ALPS flag and support both ABIs. Do not replace mnld, firmware or
libmnl merely to make the HAL build.

Then compile and verify ELF/HMI/dependency closure, test request serialization
and callback conversion against fixtures, and only afterward exercise provider
startup, stop/restart and satellite/fix callbacks on the phone with rollback
available. The previous user-reported GPS fix remains the working baseline;
no new GPS fix, compiled candidate, full ZIP or runtime source-HAL success is
claimed by this audit. No phone write or GitHub push was performed.

## Local ALPS source provenance

- Android.mk: 21e09ab66e67c2cd4734006a68ef96511ca6bf7973b4a646143a3f1bc86c7e53
- gps_mtk_aosp.c: 44e8cccd993ef016e96c2fda3d6c9be6ae7ff0efba255ea907e43c6080718dff
- gps_mtk.h: 95cd78e4bbd6ca0de155a92754b985864b58e3947ea2bcf9ef8040d14188916a

## Subsequent candidate

The build-only adaptation is now complete; see the
[CM13 GPS candidate report](2026-12-08-gps-hal-candidate.md). Stock remains selected
and the source candidate has not been installed or exercised with real mnld.
