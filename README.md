# Xiaomi Redmi Note 4 — Nikel

Camera brightness follow-up: both cameras now use the advertised variable
photo FPS range; Nikel also opts into variable normal-video FPS for brighter
low-light capture, per user preference. Both-camera preview/photo/video and
playback with sound were user-confirmed. Apply the two Camera2 patches listed
in the [brightness report](validation/2026-12-11-camera-brightness.md); kernel,
B6 OTP and tuning are unchanged.

## Current custom-kernel checkpoint — 11 December 2026

Kernel#9 is working on the phone with the matching ALPS sensors HAL: correct
BMI160 axes, compass and auto-rotation; both cameras detected, photo/video
operation confirmed during bring-up, and the B6 front red cast fixed. Final#9
covered-lens and normal front photos pass. The user also confirms **FM radio
and wired headphones work**. Final#9 video and advanced modes were not
separately rerun after the orientation-register fix. See the
[working-state report](validation/2026-12-11-custom-kernel-working.md) for exact
evidence, hashes, test limits and rollback, and the
[kernel cm-13.0 branch](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel/tree/cm-13.0)
for the full source history.

Pair this source kernel with `NIKEL_SENSORS_CUSTOM_KERNEL_BMI_FRAME=true`
and source sensors enabled. The default still selects
`prebuilt/kernel-stock-step-resume`; explicitly select the new Image through
`TARGET_PREBUILT_KERNEL` for a future firmware build. No new ZIP was built
for this checkpoint, and stock B6 tuning/metadata are retained.

Earlier stock-kernel camera checkpoint: native HDR/HHT/MFLL main-camera captures now pass. Ordinary Camera HDR-on selects three-frame Morpho HDR; HDR-off returns to AUTO/NormalShot after two Camera2 portability fixes. Both ordinary-app JPEGs decode; working APK is installed and saved for rollback. See the [current HDR UI report](validation/2026-12-11-camera-ui-hdr-fix.md), [native HDR report](validation/2026-12-11-camera-hdr-sensor.md) and [HHT/MFLL results](validation/2026-12-10-camera-pdaf-contract.md). Earlier failed checks below are historical checkpoints.


English | [Русский](README.ru.md)

Device tree for LineageOS 13.0 based on Android 6.0.1, targeting MediaTek MT6797.
The build product is `lineage_nikel`, with ARM64 and ARM32 support.
Development proceeds incrementally, with separate commits for each subsystem.

At the earlier full-set checkpoint, the ALPS camera set installed for phone testing comprised: 47 names / 94 ARM32+ARM64 files; 12 stock libraries remain at source/protected boundaries. After fixing pipeline/QBufInfo/callback contracts, both cameras passed preview, switching, saved photos and video playback with sound in normal Camera/Gallery. Five repeated opens also passed with a stable mediaserver and no new tombstones; OEM HDR/HHT/MFLL and long exposures remain unverified. See the [current full-set report](validation/2026-12-10-camera-full-phone.md). Earlier reports below describe individual checkpoints.

All 59 stock camera names are indexed. Historical source/ABI reports are linked from the current report; their former installation blockers are superseded by the full-set trial and its stated limits.

A separate ALPS `libcam.halsensor` candidate is built for both ABIs, preserving
stock B6 metadata/tuning and kernel OTP. It is installed for phone tests; both cameras passed the user check in normal Camera, including rear focus
and front recording/playback. It is included in the new `e49de68b7e` ZIP, installed through TWRP without wiping Data; both cameras passed photo/video
tests with sound, normal focus and no artifacts.
See the [new ZIP report](validation/2026-12-09-camera-alps-zip.md). See [candidate boundary and build instructions](camera/README.md) and
[static validation](validation/2026-12-09-camera-halsensor-candidate.md).

An isolated ALPS EXIF candidate now builds for both ABIs and passes static ABI
and host serializer checks. The canonical variant is **installed for testing**
and passed ordinary Camera photo/EXIF checks; it is not selected in default
products or included in the latest ZIP. See the
[EXIF report](validation/2026-12-09-camera-exif-candidate.md).

The previous phone-validated full ZIP is `lineage-13.0-20261209-UNOFFICIAL-nikel.zip`, build
`28eea3e4f6`. It includes source lights/vibrator/sensors/power/GPS/IR/audio,
private stock-parser paths and the working step-resume kernel. Installed through
TWRP without wiping Data; backlight, vibration, repeat speaker audio, sensor
streams, Wi-Fi and an incoming two-way call were confirmed. The short GPS test
received satellite updates but no new fix.
[Build, archive, rollback and phone report](validation/2026-12-09-all-hal-zip.md).

The full ZIP was installed through TWRP 3.2.1-1 without wiping Data on
2026-12-08. Boot, Wi-Fi at 5 GHz, internet, LTE registration and an ordinary
voice call with audio in both directions were confirmed on the phone. DSP and
modem speech acknowledgements completed, with no modem reset or post-call hang
in the captured test. See [installed ZIP validation](validation/2026-12-08-installed-zip.md).

Camera preview, settings, ordinary photos, H.264/AAC video recording and playback
were subsequently tested; see [camera/video checkpoint](validation/2026-12-08-camera-video.md)
for the required Camera2, Gallery2 and stagefright patches and their order.
HDR and other camera/video modes remain unverified.

That earlier stock-kernel checkpoint did not validate every subsystem. Current
source-kernel FM/wired-headphone results are recorded above; encryption, slot2,
emergency calls, extended headset controls and long-term stability still need
separate validation.

Fingerprint userspace includes FPC and Goodix support. The bundled prebuilt kernel
is configured for Goodix. FPC requires a corresponding kernel configuration.
In `userdebug` and `eng` builds, the `mtk_daemon` and `fingerprintd` domains run
in permissive mode to collect SELinux denials during initial bring-up.

## Layout

| File or directory | Purpose |
|---|---|
| `BoardConfig.mk` | MT6797, ABIs, boot image geometry and partitions |
| `lineage.mk`, `full_nikel.mk`, `device.mk` | Product definition, packages and file installation |
| `rootdir/` | Init services, fstab and device permissions |
| `configs/`, `audio/`, `gps/`, `wifi/` | Subsystem configurations |
| `overlay/` | Nikel-specific Android resource settings |
| `sepolicy/` | Device SELinux policy additions |
| `ril-cm13/` | MediaTek RIL adapter for the CM13 telephony API |
| `prebuilt/kernel-stock` | Default stock kernel validated on the phone |
| `prebuilt/kernel` | Source-built kernel retained for explicit testing |
| `proprietary-blobs.txt` | Blob list grouped by subsystem |
| `patches/` | Platform changes required by this tree |
| `tools/` | Vendor file and boot image verification |

## Sources and environment

Place this tree at `device/xiaomi/nikel` and the vendor tree at
`vendor/xiaomi/nikel`. Use the `cm-13.0` platform branch. Run the commands below
from the LineageOS source root.

The build uses JDK 8 and Android 6-era tools. Legacy Java build scripts require
Python 2.7 under the command name `python`. Scripts in `tools/` run with Python 3
and use `readelf`.

Validation on modern Linux required a `curl` wrapper for legacy Jack that replaces
`--no-proxy` with `--noproxy`. In the current local environment, the wrapper and
the `python` link to Python 2 are in
`/home/ma3axata/nikel-validation/python2-bin`. Add this directory to the beginning
of `PATH` before running Java builds on this machine.

The default `prebuilt/kernel-stock` was extracted from the original Nikel
MIUI `V10.2.1.0.MBFMIXM` Boot and validated with the Lineage ramdisk. The earlier
source-built `prebuilt/kernel` comes from commit
`70e2df0c7b9efa37b920a291ad6e32ac92d4ca98`, `nikel_defconfig`, and ALPS GCC 4.9.
Stock blobs and audio tuning use the same Android 6.0 MIUI version.

Kernel sources are available in the project repository.
[RM4-Nikel/android_kernel_xiaomi_nikel](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel)

## Platform patches

A clean CM13 tree requires the following patches. They are already applied in
the current workspace. Check each patch with `git apply --check` before applying
it to another revision.

| Patch | Repository | Purpose |
|---|---|---|
| `frameworks-base-locksettings-missing-credential.patch` | `frameworks/base` | Reject non-empty verification when no stored credential exists; avoid a service crash |
| `settings-active-credential-confirmation.patch` | `packages/apps/Settings` | Confirm an existing lock using active credential quality instead of stale metadata |
| `system-core-mtk-init.patch` | `system/core` | MTK RIL environment and disabling automatic startup of the standard rild |
| `system-core-mtk-ril.patch` | `system/core` | CCMNI network ioctls for MediaTek RIL |
| `system-core-mtk-xlog.patch` | `system/core` | Legacy xlog entry points for stock MTK HALs |
| `system-core-mtk-throttle.patch` | `system/core` | `ifc_set_throttle` client used by the thermal daemon |
| `netd-mtk-throttle.patch` | `system/netd` | MTK interface throttling commands |
| `system-core-mtk-battery-voltage.patch` | `system/core` | Preserve MT6797 voltage values already expressed in millivolts |
| `frameworks-av-mtk-audio-compat.patch` | `frameworks/av` | AudioSystem compatibility symbols; optional VoiceUnlock stays unsupported |
| `frameworks-av-camera-flip.patch` | `frameworks/av` | `CameraParameters` symbols used by the stock camera |
| `tinycompress-prebuilt-kernel.patch` | `external/tinycompress` | Bionic UAPI headers when using the Nikel prebuilt kernel |
| `tinyalsa-prebuilt-kernel.patch` | `external/tinyalsa` | Exported UAPI headers with the Nikel prebuilt kernel |
| `vendor-cm-bundled-maven.patch` | `vendor/cm` | Use Maven already included in the source checkout |
| `vendor-cm-maven-https.patch` | `vendor/cm` | Use HTTPS for Maven Central; apply after the bundled Maven patch |

For example, check and apply the camera patch from the CM13 root.

```bash
git -C frameworks/av apply --check ../../device/xiaomi/nikel/patches/frameworks-av-camera-flip.patch
git -C frameworks/av apply ../../device/xiaomi/nikel/patches/frameworks-av-camera-flip.patch
```

## Working with vendor files

Paths in `proprietary-blobs.txt` are relative to `system/` in the stock dump.
The `source:destination` syntax specifies a different installation path.
Shared dependencies are grouped by their primary role. The purposes of individual
UUID-named Trustonic files still need verification.

To extract files, specify the dump directory containing `system/`.

```bash
device/xiaomi/nikel/extract-files.sh /path/to/stock-dump
python3 device/xiaomi/nikel/tools/audit-vendor.py /path/to/stock-dump
```

Extraction replaces listed files with their stock versions. The audit compares
hashes against stock and checks vendor ELF dependency paths for the matching ABI.
Platform symbol compatibility and hardware behavior require separate validation.

To add a blob manually, update the list, place the file at the corresponding path
under `vendor/xiaomi/nikel/proprietary/`, and regenerate the makefiles.

```bash
device/xiaomi/nikel/setup-makefiles.sh
git -C device/xiaomi/nikel diff
git -C vendor/xiaomi/nikel diff
git -C vendor/xiaomi/nikel status --short
```

`setup-makefiles.sh` preserves blob contents. Intentionally modified libraries
will produce hash differences when compared with stock. Commit changes to the
list and vendor files in their respective Git repositories.

## Control build

```bash
export LC_ALL=C
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j4 bootimage
python3 device/xiaomi/nikel/tools/verify-boot.py out/target/product/nikel/boot.img
```

Image verification checks the Android header, checksum, kernel, appended DTB and
required initramfs files. The build output is
`out/target/product/nikel/boot.img`.

Build FMRadio separately after preparing the Java build environment.

```bash
make -j4 FMRadio
```

Build the full ROM with the same Java 8, Python 2 and curl compatibility
environment described above:

```bash
make -j6 bacon
```

The resulting package is `out/target/product/nikel/lineage-13.0-*-UNOFFICIAL-nikel.zip`.
The verified package SHA-256 is
`3aeb7f2ede6783f3de16956d5cca5356d2c2d65f124e64d75c27874b20f54cc8`.
ZIP CRC, the exact working Boot, 177 files from the reconstructed System and
both OTA System range hashes were checked. The installation writes System and
Boot without wiping Data or directly writing recovery or factory modem/NVRAM
partitions. Keep automatic recovery updating disabled to preserve TWRP.
This is a userdebug build signed with development test keys. Validation covers
an update over the working installation, rather than a clean Data partition.

The tested local build used `OUT_DIR=out-nikel-alps` and
`NIKEL_BUILD_ALPS_LIBRARIES=true`. Optional ALPS modules require the separately
prepared sources under `hardware/mediatek`; these sources are not distributed
in the device/vendor repositories. The default uses stock libraries.
`audio-compat.mk` keeps matching stock `libaudio_param_parser` and
`libaudiosetting` even when the other ALPS modules are enabled. Keep the stock
HAL, Aurisys library/parameter bundle, SPM loader/firmware, IPI permissions and
speech property labels together.

To compare another kernel, set `TARGET_PREBUILT_KERNEL` when building.
The kernel must use gzip format with an appended DTB. The `verify-boot.py` script
compares the image with `prebuilt/kernel-stock` by default; pass `--kernel`
to verify an explicit alternative.

```bash
make -j4 bootimage TARGET_PREBUILT_KERNEL=/path/to/Image.gz-dtb
```

The stock scatter file specifies a 16 MiB boot partition. The `/data` partition,
existing encryption, bootloader behavior and hardware variants still require
on-device testing.

The RIL adapter and its original CCMNI patch come from CoreXGT's CM13 device tree,
with the original author headers preserved. FMRadio comes from the CM13 sources.
[CoreXGT Nikel cm-13.0](https://github.com/CoreXGT/android_device_xiaomi-nikel-lineage-14.1/tree/cm-13.0)

## Native hardware video checkpoint

H.264 hardware decoding and direct HWC video presentation are now validated
on the recorded 1080p sample (53 frames, 0 dropped in an active snapshot).
See [hardware AVC/HWC validation](validation/2026-12-08-hardware-avc-hwc.md)
for the required native patch, flags and limitations. LiveDisplay now uses the
MT6797 hardware CCORR backend and defaults to automatic mode; it preserves HWC
while changing color temperature. See [LiveDisplay validation](validation/2026-12-08-livedisplay.md).
Other software color transforms still disable HWC and remain incompatible with
tiled NV12 video on the stock Mali driver. The software renderer remains an optional
fallback. HEVC Main 8-bit and VP9 Profile 0 were subsequently validated with HWC at
720p30 and 1080p30: [HEVC report](validation/2026-12-08-hevc.md),
[VP9 report](validation/2026-12-08-vp9.md). Main10/HDR, VP9 Profile 2, 4K
and DRM paths remain untested.

## LTE network selection

The TeleService device overlay enables the LTE/3G/2G preferred-network menu.
LTE uses the standard LTE/GSM/WCDMA mode with fallback for calls.
[On-device menu validation](validation/2026-12-08-lte-menu.md).

## Sensors

MTK/Bosch sensor device and sysfs ownership is restored for the in-process HAL.
Accelerometer, gyro, magnetic field and fusion events were checked on the phone.
[Sensor validation and remaining tests](validation/2026-12-08-sensors.md).

## Bluetooth

MTK STP transport ownership and read-only NVRAM access are restored. The CM13
A2DP audio HAL is included for multimedia playback. Headphone pairing, two-way
call audio and media sound were confirmed on the phone.
[Bluetooth validation and remaining tests](validation/2026-12-08-bluetooth.md).

## GPS startup

GPS driver power ownership and runtime paths are restored. The phone now starts
the receiver and reports satellites (up to 6 in the indoor test). The user
subsequently confirmed a position fix after approximately five minutes near a
window. Accuracy, controlled cold-start timing and sustained tracking remain untested.
[GPS investigation and validation](validation/2026-12-08-gps.md).

## Fingerprint (Goodix)

Enrollment is under Settings -> Lock screen -> Fingerprint. Gatekeeper/TEE access
and recovery from stale credential metadata are fixed; apply the two credential
patches listed above. The user confirmed PIN creation, wrong-PIN rejection,
fingerprint enrollment and unlock after display-off; an unregistered finger was
rejected. The tested variant is Goodix (gdx); FPC remains untested.
[Fingerprint validation and limits](validation/2026-12-08-fingerprint.md).

## Single-SIM calls and SMS

Slot 1 validation confirmed incoming calls with two-way audio, SMS in both
directions and LTE -> UMTS (3G) -> LTE call fallback. LTE returned about 1.5 seconds
after the idle callback. No second SIM was available.
[Cellular validation and limits](validation/2026-12-08-cellular.md).

## Offline charging

Stock MTK KPOC display and fuel-gauge startup are restored with dedicated
enforcing domains and ramdisk entrypoints. The user confirmed the battery
display while powered off, followed by normal Android startup and charging.
[Validation and limits](validation/2026-12-08-offline-charging.md).

Русский: офлайн-зарядка исправлена и проверена пользователем; обычная загрузка
и зарядка работают. Данные сохранены; новый полный ZIP пока не собран.

## Full ZIP with working ALPS HALs

The 2026-12-08 bundle includes the phone-validated source lights, vibrator and
sensors HALs, including compass/orientation, with the patched VibratorService.
Build with `NIKEL_BUILD_ALPS_LIBRARIES=true`,
`NIKEL_BUILD_LIGHTS_FROM_SOURCE=true` and `NIKEL_BUILD_SENSORS_FROM_SOURCE=true`
before lunch, using the existing Java 8/Python 2 compatibility environment.
The verified ZIP SHA256 is
`e2e5fea4b3f210a0a10d6b4313ba453ce38080635294e5dddd9f9805c91b301a`.
The OTA System was reconstructed and critical files match the phone-tested
binaries exactly. This ZIP was then installed through TWRP without wiping Data;
boot, lights, vibrator and all six sensors were checked, with user confirmation.
[Post-flash phone validation](validation/2026-12-08-alps-zip-phone.md).
[Build, metadata regeneration and archive verification](validation/2026-12-08-alps-full-zip.md).

## ALPS lights HAL (optional)

Lights can now be built from the ALPS source included in this device tree for
ARM32 and ARM64. Set `NIKEL_BUILD_LIGHTS_FROM_SOURCE=true` before lunch; the
existing `NIKEL_BUILD_ALPS_LIBRARIES=true` flag also selects it. Both stock
vendor copies are retained and excluded from installation when source is used.
Build both module targets: `make -j6 lights.mt6797 lights.mt6797_32`.
The source HAL is installed on the test phone: manual screen brightness, button
illumination and green, red and orange/amber notification blinking were confirmed.
Red requires unused channels to be disabled first; amber uses the stock yellow
selector with matching init/ueventd ownership. Blue remains untested.
[Source audit, build results and validation](validation/2026-12-08-lights.md).

Charging LEDs remain visible while the screen is on. Notification blinking takes
priority only with the screen off; waking restores the current battery LED state.

## Vibration through the ALPS HAL

Nikel now sets `TARGET_USES_VIBRATOR_HAL=true` and includes `vibrator.mt6797`
for ARM32/ARM64. Apply `patches/frameworks-base-vibrator-hal.patch` in
frameworks/base: it routes VibratorService JNI through libhardware instead of
the legacy direct sysfs implementation. Other boards retain their legacy path.
The generic vibrator.default fallback remains available to the module loader.

Build: `make -j6 libandroid_servers libandroid_servers_32 vibrator.mt6797 vibrator.mt6797_32`.
The HAL uses `/sys/class/timed_output/vibrator/enable`; no new sysfs permissions
or SELinux changes are required. A system_server restart/reboot is required after
installing the JNI library. Previous JNI libraries and HAL presence were backed
up privately for rollback. [Audit and validation](validation/2026-12-08-vibrator.md).

Phone validation confirmed a 300 ms pulse and a second 2000 ms request with
explicit early cancellation: both were felt and vibration stopped. Driver
readback changed from 1982 ms remaining to 0 after cancel. Android boot and
HAL initialization were confirmed; SELinux remains Enforcing. The temporary
test app was removed. Long-duration/pattern and notification/call tests remain
outside this validation. Rollback copies are retained; no new full ZIP was built.

## Experimental ALPS sensors HAL

Default sensors remain the validated stock ARM64 Bosch HAL. A generic MTK HAL
from ALPS is available in `sensors/`, with local headers and board configuration.
Opt in explicitly before lunch with `export NIKEL_BUILD_SENSORS_FROM_SOURCE=true`,
then `make -j6 sensors.mt6797`. The general ALPS flag does not select it.
Only the source-enabled build overrides the stock lib64/hw copy; the vendor blob
and extraction entry remain intact for rollback. Use a separate output directory
for provider comparisons, or remove the generated sensors.mt6797.so output when
switching providers so make cannot retain a newer binary from the other build.

The experimental list contains accelerometer, gyro, magnetic field/orientation,
light and proximity. This is not a replacement for verified Bosch fusion:
protocol/scaling, calibration, events and wake-up behavior need phone testing.
The native BMI160 FIFO accelerometer is now implemented and tested: 1213 events
in 25 seconds, 48.713 Hz for a 50 Hz request, with no backward/future timestamps.
Light/proximity were confirmed previously. The shared native BMI160 gyro stream
now responds on all three axes alongside the accelerometer at about 49 Hz for a
50 Hz request, with monotonic timestamps. The YAS537 native magnetic stream is also implemented: 623 events / 24.957 Hz
for a 25 Hz request, with BMI160 continuing near 50 Hz. All three magnetic axes
change with movement. Legacy orientation now derives tilt-compensated magnetic
azimuth/pitch/roll from the native field and fresh BMI160 gravity, including
orientation-only subscriptions with internally owned dependencies. The phone
verified orientation/magnetic delivery near 25 Hz and accel/gyro near 50 Hz;
the user confirmed the compass needle and tilt angles move. Calibrated
heading accuracy, controlled physical axis validation, hard/soft-iron correction
and Bosch fusion parity remain unverified; status stays UNRELIABLE.
[Orientation implementation, lifecycle tests and rollback](validation/2026-12-08-orientation.md).
[YAS537 stock ABI, measurements and rollback](validation/2026-12-08-yas537.md).
[Gyro implementation, hardware tests and rollback](validation/2026-12-08-bmi160-gyro.md). The user chose to keep the experimental HAL
on the test phone; the working Bosch blob is preserved for rollback.
Calibration and factory data were not modified.
[BMI160 protocol research and validation](validation/2026-12-08-bmi160-fifo.md).
[Audit, rollback and build verification](validation/2026-12-08-sensors-alps.md).

### Custom source-kernel compass candidate (11 December 2026)

The source-built kernel exposes YAS537 through the MTK magnetic input and its
Euler callback returns zeros. The HAL now derives orientation from that same
working magnetic stream and fresh shared BMI160 gravity, including orientation-only
clients. It does not start a second rawdata reader. Stock yas537_raw selection
remains first. Heading accuracy is not calibrated; orientation status stays UNRELIABLE.
On 11 December the user confirmed that the compass, sides and automatic screen
rotation work on source kernel #4. Fresh logs show no captured fatal/ANR or
kernel panic/Oops; the exact working Boot + HAL pair is preserved privately.

For the current source-kernel register-ring candidate, explicitly enable
`NIKEL_SENSORS_CUSTOM_KERNEL_BMI_FRAME=true` before lunch/building sensors.mt6797.
This applies the measured 90-degree mounting correction to both acceleration and
angular velocity. Leave it unset for the validated stock-kernel FIFO build.
The experimental HAL must be rolled back along with a switch back to stock Boot.
[Build flags, runtime checks and rollback](validation/2026-12-11-custom-kernel-compass.md).

## ALPS power HAL

The opt-in ALPS MT6797 power HAL is installed and tested with matching Boot/init/
SELinux policy. Both ABIs build from power/. Enable
`NIKEL_BUILD_POWER_FROM_SOURCE=true` before lunch and build the modules and Boot.
The general ALPS flag does not enable power. Activation is in Boot/default.prop.
Three native profiles and Android Battery Saver passed API/readback tests;
balanced is restored. Unplugged deep suspend was confirmed (~289 seconds, two
cycles), with normal user-confirmed wake. The subsequent stock-kernel step
resume correction passed another ~139-second unplugged test: success=2,
failed_resume=0; accel/gyro/magnetometer/orientation streams survived wake.
Long-term battery drain is untested.
Working Boot/default HAL backups are preserved; the December 9 full ZIP includes power.
[Audit/build](validation/2026-12-08-power.md) and
[installation, runtime tests and rollback](validation/2026-12-08-power-runtime.md).

[Step-counter resume fix, checks and rollback](validation/2026-12-08-step-resume.md).

## GPS HAL source candidate

The newer MTK GPS reference is adapted to CM13 callbacks and the legacy stock
mnld version-1 protocol. Enable `NIKEL_BUILD_GPS_CANDIDATE=true` and build
`gps.nikel_candidate gps.nikel_candidate_32` in `OUT_DIR=out-nikel-gps-candidate`.
Both ABIs build; protocol, callback/lifecycle and host socket tests pass, with
ELF/dependency checks. The distinct candidate name keeps stock gps.mt6797 selected.
Working stock backups are preserved. It is now installed on the test phone:
three request/start cycles, satellite callbacks and stop passed with stock mnld.
The subsequent window test confirmed 58 fresh fixes in 60 seconds, reported
accuracy 2.4–5.5 m and data age 1–28 ms. ALPS product builds now select gps.mt6797 from these sources;
`NIKEL_BUILD_GPS_FROM_SOURCE=false` keeps stock. Controlled TTFF and outdoor
navigation remain untested.
[Initial audit](validation/2026-12-08-gps-hal-audit.md) and
[adaptation, build, verification and rollback](validation/2026-12-08-gps-hal-candidate.md).

[Phone installation, indoor results and rollback](validation/2026-12-08-gps-hal-runtime.md).

[Confirmed source-HAL GPS fixes at the window](validation/2026-12-09-gps-hal-window.md).

## Consumer IR HAL from ALPS

The device-owned consumerir/ adapter matches the Nikel stock raw-duration driver;
this differs from the generic ALPS bitmap format. Dedicated /dev/irtx labeling
and scoped system_server policy fix the initial permission denial. Skyworth
32E3 Opera TV responded to both VOL+ and VOL- at 38 kHz; working HAL/Boot and
pre-change rollback copies are preserved. The temporary test app was removed.
ALPS builds select the corrected provider after applying
`patches/hardware-mediatek-consumerir-provider.patch` to the existing import;
standalone flag: `NIKEL_BUILD_CONSUMERIR_FROM_SOURCE=true`. Both ABI targets build.
[Evidence, builds, phone validation and rollback](validation/2026-12-09-consumerir.md).

## Audio HAL source candidate

An isolated ALPS MT6797 primary audio HAL now builds for ARM32 and ARM64.
It retains stock processing libraries and has separate Aurisys asset, CM13
parameter-return and IPI include fixes. Build with the existing JDK8/Python2
environment using `bash device/xiaomi/nikel/audio/build-candidate.sh` from the
ROM root. Outputs are `audio.primary.nikel_candidate.so` under the separate
`out-nikel-audio-candidate` tree; normal firmware still selects the stock HAL.
ELF entry points, dependency files and the candidate's strong imports pass
static checks. Installed HALs and working support files are backed up.
The source HAL was validated on the test phone: speaker, microphone, A2DP,
two-way ordinary/SCO calls and the return from SCO to A2DP were confirmed.
Two PCM startup fixes passed regression checks; six DSP on/off cycles completed
with a stable mediaserver. An initial missing ringtone did not reproduce in repeated incoming calls.
The subsequent integration relocates only the stock parser's custom-directory
literals to private audio data; the watcher retries are now absent, including
a post-update incoming call. ALPS product builds now select the ordinary source
primary provider and generated private parser copies automatically.
Set `NIKEL_BUILD_AUDIO_FROM_SOURCE=false NIKEL_AUDIO_PRIVATE_TUNING=false` to retain
the original stock providers. Existing stock support-library logic remains the
default; no broad shared-storage permission is required.
[Product integration, private paths and phone regression](validation/2026-12-09-audio-integration.md).
[Phone checks, remaining limits and rollback](validation/2026-12-09-audio-hal-runtime.md).
[Audit, build, artifacts and limitations](validation/2026-12-09-audio-hal.md).

`patches/hardware-mediatek-audio-parser-provider.patch` → `hardware/mediatek`: prevents the optional source parser from overwriting the private provider during a full ALPS build.

Camadapter now preserves the stock OT byte-sized data callback. Both ABIs build and host buffer checks pass with ASan/UBSan. OEM takePicture/3A/Morpho coverage remains incomplete; keep the production blob. [OEM callback report](validation/2026-12-10-camadapter-oem.md).

Camadapter now implements the stock IHal3ACb receiver and forwards the 12-byte OT packet. Both ABIs build and extracted-source ASan/UBSan checks pass. Callback registration and full OEM compatibility remain unverified. [3A follow-up](validation/2026-12-10-camadapter-3a.md).

Camadapter now pairs stock constructor 3A subscription with destructor detach/release. Both ABIs build; lifecycle and OT host tests pass ASan/UBSan. This supersedes the prior unverified-registration boundary; full OEM/runtime compatibility remains unproven. [Lifetime report](validation/2026-12-10-camadapter-3a-lifetime.md).

Camadapter now builds both ABIs with real ALPS MfllShot/MfllShotEng and stock libmfllcore. OEM takePicture(int), the five-argument factory, IShotCallback slots and stock ShotParam (76/104 bytes) are restored. MFLL table fingerprints match stock in both ABIs. Morpho HDR/HHT wrappers remain unavailable; unsupported HDR fails explicitly. No phone installation/runtime approval. [OEM/MFLL report](validation/2026-12-10-camadapter-oem-mfll.md).

ZsdVendorShot now restores stock exposure-delay ordering, output request selection and HDR preview submissions, with both stock method signatures. Both ABIs build; all stock class exports are present and table fingerprints match. Extracted-source ASan/UBSan checks pass; no phone installation/runtime approval. Morpho remains incomplete. [ZSD vendor report](validation/2026-12-10-zsdvendor.md).

Standalone reconstructed Morpho HDR/HHT algorithm wrappers now build for ARM/ARM64 against unchanged stock DSOs. Dependency checks and actual-source mocked ASan/UBSan tests pass; HHT parameters match both stock images byte-for-byte. Shot classes/factories and pipeline integration remain missing; camadapter is not switched. No phone installation. [Morpho report](validation/2026-12-10-morpho.md).

Morpho shot recovery now compiles constructors/factories and provisional pipeline substrate into ARM/ARM64 static archives. Object layout checks and mocked factory ASan/UBSan tests pass. This is not a linked/runnable .so: capture/callback, exposure, conversion and JPEG/error paths remain incomplete. No phone installation. [Recovery report](validation/2026-12-10-morpho-shots.md).

Morpho capture/callback/frame recovery now links into source camadapter `.so` candidates for ARM/ARM64, with all stock direct Morpho methods defined and no unresolved imports. NV21 packing, real algorithm calls, thumbnail conversion and JPEG/error cleanup are implemented. Runtime/parent routing remain unapproved; no installation. [Capture report](validation/2026-12-10-morpho-capture.md).

The opt-in source camadapter now connects Morpho HDR/HHT in the main factory, including stock ZSD selection and the HHT 3A ABI extension. Both ABIs link; factory/capture/JPEG segment tests pass with fake providers. No device test or production-package switch. [Factory report](validation/2026-12-10-morpho-factory.md).

Morpho callback/retry follow-up: late and duplicate results are serialized against encoding, selector returns happen outside internal locks, failed captures release future state, and P1/partial-P2 metadata are retained. Both ABIs build; actual-body host stress/retry/JPEG checks pass. No phone test. [Report](validation/2026-12-10-morpho-callbacks.md).

Full camera candidate pass: 47 modules / 94 ARM+ARM64 shared objects built; all 59 inventory names audited. Stock rollback and gated canonical copies prepared offline. Eleven protected/binary-only names remain stock; private/virtual/NVRAM and paired-ImageIO holds remain explicit. No phone installation. [Complete inventory and trial order](validation/2026-12-10-camera-all.md).

Phone trial 1 passed for source libcamdrv_imem + libcam1_utils: rear/front photo/video workflow and repeated camera opens work on the 32-bit camera service; ARM64 dlopen passes. Actual-phone rollback preserved; no ZIP/product promotion. [Report](validation/2026-12-10-camera-pair1.md).

Gallery gray album tiles after video capture were traced to a blocked hardware
video-thumbnail shutdown. Apply `frameworks-av-thumbnail-eos.patch` and
`frameworks-av-mtk-thumbnail-mode.patch` to `frameworks/av` after the existing
video patches. Nikel enables `TARGET_MTK_THUMBNAIL_MODE`; this does not enable
the optional AVC software renderer. See [validation](validation/2026-12-10-gallery-thumbnails.md).

Camera trial pair 3 (`libcam.exif.v3` and `libcam.utils.sensorlistener`) is left
installed after user-confirmed photo/video/Gallery/rotation checks and three
preview reopens without a mediaserver restart. Both ABIs passed dlopen; camera
runtime coverage is ARM32. [Trial details](validation/2026-12-10-camera-pair3.md).

Camera trial pair 4 (`libcam_hwutils` and `libeffecthal.base`) remains installed
after both-camera photo/video checks and three successful preview reopens. No
media restart or new tombstone appeared. ARM64 has dlopen coverage; individual
effects are not separately validated. [Trial details](validation/2026-12-10-camera-pair4.md).

Camera trial pair 5 (`libcam.utils` and `libeffecthal.jpg`) is installed with
actual-phone backups. Ordinary photo/video and three camera reopens passed.
JPEG payload capacity now reserves its camera3 footer with overflow-safe bounds
checks; ASan/UBSan boundary tests pass. Direct JPEG SDK/effect encoding was not
observed in the phone test. [Scope and results](validation/2026-12-10-camera-pair5.md).

Camera pair 6 (`libcam_utils`, `libcam_platform`) exposed a numeric image-format
ABI mismatch: stock STA_BYTE 0x118 was treated as 16-bit Bayer, causing LSC
allocation failure and a 3A teardown crash. The scoped stock format view also
rebuilds source feature_utils/JPEG effect for JPEG 0x115. All 34 primitive format
contracts match stock on both ABIs. After correction, user camera tests and
three reopens passed without new crashes. [Evidence and limits](validation/2026-12-10-camera-pair6.md).

Camera pair 7 (`libcam.device1`, `libcam3_utils`) is installed for both ABIs using
the scoped stock-format view. Both-camera photo/video checks and three reopens
passed without media restart or new tombstones. Cancelled-producer stream-buffer
warnings also occur with stock and were retained. Full HAL3 sessions and ARM64
capture remain unvalidated. [Evidence and limits](validation/2026-12-10-camera-pair7.md).

Group 8 adds source `libcam3_app`, `libcam3_pipeline` and `libcam.device3` for both
ABIs. A late completed-frame dispatch was corrected without adding callback
slots/data members; ASan/UBSan core tests pass. User camera tests and five reopens
passed without new crashes/Bad PipelineNodeMap. Actual device API remains HAL1;
full HAL3 sessions and ARM64 capture are not established.
[Validation and rollback scope](validation/2026-12-10-camera-group8.md).

MFLL device follow-up: real four-frame capture now produces a decoded 2560x1920 JPEG through the standard CM13 API1 callback. HDR and HHT remain failing: non-ZSD HDR lacks a live RAW provider; HHT ZSD P1 startup fails PDO stride validation in Twin. Both ABIs build/load, but hardware capture was exercised on ARM32 only. [Report / отчёт](validation/2026-12-10-camera-modes-fixes.md).

PDAF/ZSD follow-up: corrected stock buffer-type enum and profile layout restore ZSD RAW startup. Repeated three-frame Morpho HHT (backend 0) and ZSD HDR (backend 1) now save decoded JPEGs; forced MFLL and ordinary Camera JPEG controls pass. Non-ZSD HDR still lacks its RAW capture source. ARM64 remains build/loader checked only. [Report / отчёт](validation/2026-12-10-camera-pdaf-contract.md).

Non-ZSD native Morpho HDR now has a real sensor P1/P2 capture source. Two main-camera ARM32 captures confirm three-frame Morpho processing and decoded JPEG callbacks. ZSD HDR, HHT, forced MFLL and ordinary Camera JPEG controls pass after the change. Both ABI build and individually load; ARM64 native capture and the ordinary UI HDR-toggle mapping are not validated by this check. [Report / отчёт](validation/2026-12-11-camera-hdr-sensor.md).

Ordinary Camera HDR toggle check: UI HDR-on and saved hdr preference still produce native NormalShot (0), not Morpho HDR. Both HDR-on/off JPEGs save and decode, but the app-to-HAL setting path remains unresolved. No binary changes in this check. [Report / отчёт](validation/2026-12-11-camera-ui-hdr.md).
