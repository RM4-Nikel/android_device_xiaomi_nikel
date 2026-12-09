# Complete ALPS HAL ZIP and phone validation — 2026-12-09

## Artifact and source snapshot

ZIP: `lineage-13.0-20261209-UNOFFICIAL-nikel.zip`.
Build: `28eea3e4f6`, LineageOS 13.0 / Android 6.0.1.
Size: 486725155 bytes. SHA256:
`cbb0782c1a7bc6d166a2bd8d361541576e00be75773990882561a3873064ff61`.
Boot: 9854976 bytes, SHA256:
`cb33b145607dd4aa11fd66d158460c9731f8999e8f86399264d675aefff48b65`.
Vendor snapshot: `ab001ba5da74d087f529367a3ea6f6a5d87df44f`.

The workspace release directory is `releases/2026-12-09-all-hal/`, containing
the ZIP, SHA256 file and redacted archive/phone reports. Detailed evidence,
rollback images and raw logs stay privately under
`/home/ma3axata/nikel-validation/2026-12-09/full-hal-zip/`.

## Included source components and build

Source lights and vibrator are included for both ABIs, sensors/fusion for ARM64,
and power, GPS, consumer IR and primary audio for both ABIs. The audio stack
retains stock settings/Aurisys/speech processing and factory b6a parameters, with
only the parser's private custom XML paths adapted. Boot includes the validated
stock kernel with step-counter resume correction, existing IR/power policy and
private audio-directory setup. Other working multimedia/radio components remain.
This is not a claim that every vendor processing library is source-built.

Build from the prepared CM13 root with the existing Java 8/Python 2 environment:

```sh
export OUT_DIR=out-nikel-alps
export NIKEL_BUILD_ALPS_LIBRARIES=true
export NIKEL_BUILD_LIGHTS_FROM_SOURCE=true
export NIKEL_BUILD_SENSORS_FROM_SOURCE=true
export NIKEL_BUILD_POWER_FROM_SOURCE=true
export NIKEL_BUILD_GPS_FROM_SOURCE=true
export NIKEL_BUILD_CONSUMERIR_FROM_SOURCE=true
export NIKEL_BUILD_AUDIO_FROM_SOURCE=true
export NIKEL_AUDIO_PRIVATE_TUNING=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
export BUILD_NUMBER=28eea3e4f6
make -j6 bacon
```

For this reused OUT, previous properties/Boot were saved, and only the generated
obj/ETC/system_build_prop_intermediates/build.prop was removed to refresh metadata.
System/default properties and dependent images then regenerated consistently.
The final successful make took 4m29s. The number above identifies this snapshot;
choose a new build number for later source revisions.

## Separate integration fixes

- `586c1cd`: package the window-validated GPS adapter as gps.mt6797, while retaining
  the separately named candidate and an explicit stock selection.
- `8bc05ac` and `28eea3e`: fix a full-build parser-provider collision. Although the
  source parser was absent from PRODUCT_PACKAGES, its later install rule replaced
  the private install-copy rule. The first ZIP was rejected before flashing.
  Marking it uninstallable fixed runtime copies but exposed duplicate unused
  symbol destinations, so the final patch omits the inactive source module
  entirely whenever the private provider is selected.

Apply `patches/hardware-mediatek-audio-parser-provider.patch` to the existing
hardware/mediatek import before an ALPS/private build. The device recipe checks
for the provider guard and fails early if it is missing. No original vendor blob
was overwritten. Stock audio selection remains available through the documented
source/private false flags.

## Archive verification before installation

ZIP CRC and whole-file CMS signature against the existing source development
certificate passed. Target-files and OTA agree on Nikel, version, incremental,
fingerprint and timestamp. Boot verification passed for exact kernel/DTB/init
content and the power activation flag.

System was reconstructed from the OTA's actual new.dat/transfer-list commands;
both post-install System range SHA1 checks passed. All 21 critical HAL/JNI/audio
files match built outputs and target-files: 16 are byte-identical to the working
phone, one audio library differs only in build-id/debuglink sections, and four
GPS/IR files are relinked from the same source under ordinary rather than
candidate SONAMEs. Their ABI/HMI, symbol sets and rodata match the validated
candidates. Parser copies match the bounded stock-path transformation exactly;
stock settings remain identical.

An additional 59 camera/video/graphics/framework/telephony/RIL/config files were
extracted from the complete pre-flash working System and compared byte for byte
with target-files. All matched, including the existing camera/codec and radio
fixes. This is code-preservation evidence, not a fresh camera/video test.

Updater partition-write operations target only System and Boot. It contains a
normal userdata mount for the compatibility signature check, with no Data format
or delete operation. Recovery/factory/modem partitions are not directly written.
The build remains userdebug and uses the existing development key.

## Rollback and installation

Before writing anything, full unmounted System (3221225472 bytes), Boot and TWRP
recovery (16777216 bytes each) were saved privately with sizes/SHA256. The long
System read exceeded its initial host timeout and was resumed at a MiB boundary;
raw prefix, join and final-block reads were checked against the unchanged,
unmounted partition. The complete backup SHA256 is
`27bc07a6a3f205efead65d90638370fdbc00793d1eec6219ff49e570aa462254`.
This backup is private and not part of the release.

The ZIP was staged in Download/Nikel-28eea3e4f6 and its device SHA256 matched the
host's verified file. A setsid recovery job with a single-run lock performed the
TWRP 3.2.1-1 install independently of USB. No wipe/format was requested.
The first background-launch attempt did not start; no updater operation or
partition write occurred before the detached launch. The actual install took
57 seconds and logged verified System, updater RC=0 and operation status=0.

Readback verified all 21 critical files against the ZIP and the full Boot prefix
against its packaged image. Recovery remained byte-identical to the saved TWRP.
Android then completed boot with the new incremental; the user unlocked the
existing installation. Original Data/settings were retained.

## Post-flash physical and API checks

- Backlight requested/read 40 then 200; the user confirmed the visible change.
  Original brightness/mode and timeout were restored and read back.
- VibratorService requested 300ms and 600ms pulses; both were felt.
- The first combined test's tone was initially reported absent after a user
  correction. A separate repeat on the speaker at unmuted MUSIC volume 15/15
  was confirmed clean. Both AudioTrack runs completed 96000 samples with matching
  playback counters. No audio code or volume setting was changed between them;
  the initial observation is retained rather than inferred away.
- Accelerometer and gyro each produced 1962 events at about 48.9 Hz with changing
  axes. Magnetic field and orientation each produced 1001 at about 25.0 Hz; azimuth
  spanned about 0.50–359.90 degrees, with changing pitch/roll. No backward/future
  timestamps were observed. This is functional motion/fusion, not calibration.
- Proximity changed 0/1. The first lighting capture remained 0 lux; under the
  separately requested external light, the follow-up captured 0–8 lux changes.
- Source GPS accepted a 30-second request, reported started=true, 31 status events,
  up to 27 satellite entries and max SNR 50.2, then removed both listeners cleanly.
  No coordinate fix was obtained in that short test. This does not replace the
  earlier window-fix validation or establish current TTFF/outdoor accuracy.
- The user confirmed Wi-Fi/internet, incoming ringtone, voice in both directions
  and no hang after the call. SIM 1 is READY and registered as LTE; slot 2 is ABSENT.

The phone-side call log records one completed ScpSpeechOn/ScpSpeechOff pair and
zero fatal signals, FATAL EXCEPTION markers, empty-buffer assertions, Aurisys-open
errors or inotify-watch retries. mediaserver PID 357 and system_server PID 819
remained stable during the post-flash tests. Final boot_completed=1, both speech
state properties 0, global SELinux Enforcing, ro.nikel.power_hal=1 and automatic
recovery updating=false.

The temporary ordinary probe APK was uninstalled, only this run's logger was
stopped after PID/cmdline matching, and its phone log/JAR files were removed after
private capture. The install ZIP remains in Download for reuse. No GitHub push
was performed.

Bluetooth/SCO, LED/IR TV operation, wired headset/FM, new deep-sleep/drain and
camera/video modes were not all retested after this complete flash. Previous
component tests and the binary-preservation checks remain evidence for those
paths; long-term stability and a clean-Data installation remain unverified.
[Machine-readable checks](2026-12-09-all-hal-zip-results.json).
