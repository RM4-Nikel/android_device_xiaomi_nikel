# Ordinary Camera HDR scene-control fixes

2026-12-11. Previous [UI-only check](2026-12-11-camera-ui-hdr.md) showed HDR-on
selecting NormalShot despite the saved hdr preference.

## Two independent causes

The legacy PhotoModule uses the Camera2 portability agent here. Its
AndroidCamera2Settings wrote CONTROL_SCENE_MODE=HDR without setting
CONTROL_MODE_USE_SCENE_MODE. Android's LegacyRequestMapper explicitly maps
CONTROL_MODE_AUTO back to scene auto, so the HAL never received HDR.
Frameworks/ex commit cc4bb20 sets control mode consistently with scene choice:
USE_SCENE_MODE for a represented scene, AUTO for disabled/unrepresentable scenes.
Device commit e65a49f carries the reproducible patch and actual-method Java test.

The first corrected APK successfully delivered auto -> hdr, shot 0x6 and a real
three-frame Morpho HDR JPEG through the ordinary app. Its HDR-off control then
revealed another issue: AndroidCamera2Capabilities only populated AUTO from the
available scene list. LegacyMetadataMapper removes DISABLED from that list when
other scenes are present, while advertising AUTO separately in available control
modes. PhotoModule therefore rejected AUTO as unsupported and kept HDR active.
Frameworks/ex commit 89675c1 exposes the portability AUTO choice when the device
advertises CONTROL_MODE_AUTO. It does not invent AUTO when that control is absent.
Device commit 9642014 carries this second patch and actual-builder regression test.

Both tests compile the real Java method bodies using existing Java 8. They cover
HDR on/off and other scene transitions, absent metadata and a HDR-only scene list
with separately advertised AUTO. The previous versions fail the respective tests.

## Reproducible source/build changes

Apply both patches from the frameworks/ex repository root:

```sh
git -C frameworks/ex apply ../../device/xiaomi/nikel/patches/frameworks-ex-camera2-scene-control.patch
git -C frameworks/ex apply ../../device/xiaomi/nikel/patches/frameworks-ex-camera2-auto-scene.patch
```

Camera2 statically includes android-ex-camera2-portability. It was rebuilt with
the Nikel product overlay in out-nikel-alps. Jack communication failed on the
initial build, so the existing Java 8 javac/dx path was used successfully:

```sh
JAVA_HOME=/usr/lib/jvm/java-8-openjdk-amd64 ANDROID_COMPILE_WITH_JACK=false   OUT_DIR=out-nikel-alps bash -c 'source build/envsetup.sh; lunch lineage_nikel-userdebug; make -j4 Camera2'
```

No build dependencies were installed. The original installed Camera2.apk was
pulled and hash-verified for rollback. This test-keys platform forbids installing
platform-signed APKs in user storage, so adb install -r/-f was rejected without
updating the package. The APK was then replaced atomically at its existing system
path with owner/mode/SELinux context preserved and its hash checked. Android was
rebooted after each candidate for package scanning. App data was retained; no HAL,
Boot, recovery, B6 tuning, stock metadata library or kernel OTP was replaced.

## Device validation

The first APK's two photos (1021204 and 1019055 bytes, both 1920x2560) fully decode
and match transfer SHA-1. Both were native HDR, including the incorrectly stuck
HDR-off attempt, so they are not a completed on/off pass. Final two-fix APK checks
are recorded below after completion. Photographs and private parameters stay
outside Git.

## Final ordinary-app HDR-on/off pass

Final APK SHA-256: `5575da27fe03f6fe6ba2bca1416f3be85a73a4875b15cc75cdac5f4e2f719a2e`.

| UI state | Native confirmation | Saved JPEG |
| --- | --- | --- |
| HDR on | 00:29:24 auto -> hdr; 00:29:29 mode 0x6; non-ZSD P1/P2; three-frame Morpho backend result 1 | 1029750 bytes, 1920x2560 |
| HDR off | 00:29:51 hdr -> auto; 00:29:56 mode 0 / NormalShot | 1071002 bytes, 1920x2560 |

Both shots used the ordinary app's visible HDR and shutter buttons on main camera
0, without the diagnostic camera APK. Both files fully decode and their transfer
SHA-1 matches the phone. Mediaserver remains PID 353 across this final cycle; no
native crash was observed in the final check. The UI was left with HDR off, its
original state. This confirms native routing and saved-file integrity, not a user
assessment of HDR image quality, all front-camera modes or video regression.

All 12 protected stock ABI files match the preserved baseline. No HAL libraries
were changed by these two app fixes. The logger was stopped and saved; raw logs,
UI dumps and photographs remain local outside Git. System is read-only, SELinux
Enforcing, original working APK retained for rollback. README status is updated;
no ROM ZIP or GitHub push was performed.
