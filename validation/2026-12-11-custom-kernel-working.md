# Custom-kernel working checkpoint — 11 December 2026

Companion [kernel repository](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel/tree/cm-13.0), published kernel branch: `cm-13.0`. Runtime-tested source: `89ead05e3c6469a41cdc92af4bce20e70f598578`.
Later commits in this checkpoint update documentation only. Device branch: `cm-13.0`.
This supersedes the bring-up blockers in earlier dated reports; it does not
retroactively validate every hardware feature or create a new firmware ZIP.

## Tested pair and artifacts

- Android kernel: `3.18.22+ #9`, GCC 4.9, `nikel_defconfig`, ARM64 Image.gz-dtb.
- Image.gz-dtb SHA256: `2f6c127b091081d269f082f93ff3666d8ec4bada4732a93fe53bf430ed2fbd78`.
- Boot (9,244,672 bytes) SHA256: `e739780d9bc85fb78994e94b4fab703a195d9f680c49927b3d40a70415cce2f5`.
- Retained compressed ramdisk SHA256: `a0a20f453010724dc28f0d6a06a327b0b63ef50afd645c7763d8e75331eeb984`.
- Installed sensors HAL SHA256: `9cd9322f5c864d52b8e7d1c69f06c63be923bec20f6aa1e0c766a5adc3df1d3a`.
- Required device-tree build flag: `NIKEL_SENSORS_CUSTOM_KERNEL_BMI_FRAME=true`
  with source sensors selected (`NIKEL_BUILD_SENSORS_FROM_SOURCE=true`).
  This measured mounting is for the source-kernel register sampler. Stock
  kernel FIFO builds retain their default mapping. Do not mix the two pairs.

Artifacts remain local under workspace `kernel-test/2026-12-11/front-b6-tint`
and `compass/confirmed`. Raw phone logs and flashable images are not committed.
Build timestamps can change hashes on rebuild; these identify the tested files.
The device tree still defaults to `prebuilt/kernel-stock-step-resume`; publishing
this checkpoint does not silently replace that prebuilt or select it in a ZIP.

## Results and evidence boundaries

| Area | Result | Evidence / limit |
| --- | --- | --- |
| Display and basic I/O | Screen, touch, audio, vibration, automatic brightness and LED work | User reported on source-kernel bring-up; Tianma boot failure fixed in8a405ae6 |
| Connectivity | Wi-Fi and cellular network work | User-reported source-kernel check; no claim of a new exhaustive radio regression run |
| Sensors | Accelerometer, gyro, magnetometer, compass and auto-rotation work with correct axes | Measured mounting plus device947a9fa/81554a0 and user confirmation; see device compass report |
| Rear camera | Photo/video operation and focus confirmed during source-kernel camera checks | Final orientation fix is confined to B6 front sensor |
| Front camera | Discovered as B6 module7; user confirmed photos/video on#8 | Real rawID5e80, logicalID5e84; no ID spoof or supplier substitution |
| Front black/normal photo on#9 | Red cast removed; normal image confirmed by user | Same userspace: stock-kernel control removed cast;89ead05e restored missing orientation companions |
| B6 calibration | Stock OTP retained, applied once in kernel | WB readback R10d/G100/B116, LSC flag0; stock tuning and metadata unchanged |
| FM radio | Works | Explicit user confirmation after#9 camera fix; no new FM-specific log capture |
| Wired headphones | Work | Explicit user confirmation after#9 camera fix; microphone, button and insertion-cycle coverage not separately recorded |

Final captured logcat has no FATAL EXCEPTION/Fatal signal matches. Bounded
snapshots are not long-term monitoring. Final front-mode readbacks repeatedly
show0101=3,323b=2,3301=6,3321=1c on preview/capture. Final#9 video after this
small orientation fix was not separately retested; the earlier#8 video pass
must not be represented as a new#9 video test. HDR/HHT/MFLL results on the
previous stock-kernel setup also do not establish a new#9 modes regression pass.

Consumer IR still has the initial u32-duration versus kernel PWM-bitmap contract
mismatch; this camera/sensor work does not fix it. Source-kernel step-counter
parity, fingerprint, GPS, Bluetooth, offline charging and long sleep/drain were
not newly validated here; earlier stock-kernel passes are separate evidence.

## Changes preserved in history

Upstream charger/touch/fuel-gauge/backport commits remain intact, followed by
the scheduler snapshot correction, real Tianma driver, BMI160 config/sampling
fixes, and B6 identity/mode/OTP/supply/slot/orientation fixes. Intermediate failed
Boots and their corrections remain documented in separate commits. The final
B6 sub-DVDD supply is VGP3 at1.22V, not the main VCAMD clamp used by an earlier
failed candidate. Stock slot1 S5K3L8 and slot5 B6 match userspace; unsupported
supplier slots remain unimplemented.

See [B6 detection](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel/blob/cm-13.0/Documentation/nikel/front-b6-20261211.md), [red-cast A/B and fix](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel/blob/cm-13.0/Documentation/nikel/front-b6-tint-20261211.md),
[BMI160](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel/blob/cm-13.0/Documentation/nikel/bmi160-custom-kernel-20261211.md), and the
[device checkpoint](https://github.com/RM4-Nikel/android_device_xiaomi_nikel/blob/cm-13.0/validation/2026-12-11-custom-kernel-working.md).

## Validation and rollback

GCC4.9 build, Boot structural validation, TWRP transfer hashes and full partition
readback-prefix comparisons passed. Only Boot was flashed in camera trials;
System/Data/Recovery were not wiped or replaced. The installed sensors HAL was
read back unchanged during the camera work. Host OTP arithmetic/layout tests
and four-branch stock machine-code orientation parity passed.

Working source#8 full Boot backup SHA256:
`68e357ba263fb9ac729dd091e57828b19cdc5f896811ddcb0d1f700139a737c3`.
Original validated stock compact Boot SHA256:
`8d03b34f35b2a78d4643016e12b218518cd5c02c1692c0019ea01398447b105d`.
Source#4 full Boot SHA256:
`438206cefede0c7d36d36a1fe8dae8af4ac4532b383f14a153a205ee241dee38`.
Stock Boot rollback also requires the matching sensors HAL without the custom
BMI frame flag. Keep local images and matching HALs together. This publication
requires no new flash, wipe or build and contains no personal phone logs.

Device source changes947a9fa and81554a0 supply the compass fusion and measured
BMI160 mounting; the [sensor checkpoint](2026-12-11-custom-kernel-compass.md)
contains their runtime evidence and HAL rollback. This report adds the later
camera/FM/wired-headphone confirmation; vendor blobs are unchanged.
