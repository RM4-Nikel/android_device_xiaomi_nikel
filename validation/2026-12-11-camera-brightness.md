# Camera brightness / adaptive exposure — 11 December 2026

## Problem and diagnosis

User reported both rear and front previews, saved photos and videos too dark.
The front scene test moved between light/dark areas. AE statistics changed and
the algorithm requested more exposure but reached index84 with33337us shutter,
AFE2176 and ISP1024. Reopen logs showed preview initially had a variable range,
then the application forced minimum/maximum300/300 in AE's tenths-fps units.

Camera2 capabilities report integer fps (5..30), while CameraUtil's photo-range
chooser compared them against30000 (Camera1 millifps). No range matched, so the
Camera2 fixed30fps template remained active. The source fix selects a covering
range in the actual reported unit. It preserves Camera1 millifps behavior.

## Changes

- Camera2 source f20953947: correct photo-preview FPS unit comparison.
- Camera2 source23eac38a2: product opt-in for an advertised variable range in
  normal video, retaining the encoder's nominal upper FPS and leaving profiles
  above30fps unchanged. User explicitly preferred brighter low-light video over
  fixed30fps; lower frame rates in darkness are an intentional tradeoff.
- Nikel overlay sets camera_variable_video_fps=true; other products defaultfalse.
- Reproducible patches: patches/camera2-preview-fps-units.patch and
  patches/camera2-variable-video-fps.patch, for packages/apps/Camera2 after the
  existing Nikel camera patches. No kernel/HAL/OTP/tuning/NVRAM edits.

## Build and installation

Java8 javac/dx path, ANDROID_COMPILE_WITH_JACK=false, OUT_DIR=out-nikel-alps,
lunch lineage_nikel-userdebug; make-j4 Camera2. Build completed successfully.
The built APK's resource dump confirms camera_variable_video_fps=true.
Host test extracts the actual Java chooser and checks Camera1 millifps, Camera2
fps, fixed-only, alternative upper ranges and empty inputs; all passed.
Both patches pass reverse-apply checks against the built source.

New APK SHA256:
31e353d3e6ca0832103fe34eb236a20a1cd5691084a6e4b56749bfbf10d465a6.
Previous working APK SHA256:
5575da27fe03f6fe6ba2bca1416f3be85a73a4875b15cc75cdac5f4e2f719a2e.

Previous /system/app/Camera2/Camera2.apk was pulled for rollback. Candidate was
replaced atomically at that path with root:root,0644,system_file context; host
readback matched exactly. Android rebooted for package scanning, app data kept.
System is confirmed read-only after reboot. Boot#9 and all camera libraries
remain unchanged. Private APKs/logs stay in workspace kernel-test/2026-12-11/
camera-brightness, not Git. No full ZIP build or data wipe was performed.

## Confirmed result

Rear AE logs now permit up to89998us shutter with AFE16384 and scene-dependent
ISP gain; the full142-index table is available with minimum50 (5fps). Front
sensor2 logs also show100010us, exceeding the previous33337us ceiling. These
observations prove the requested exposure range changed, not a fixed EV boost.
No FATAL EXCEPTION/Fatal signal matched the captured final logcat.

User tested both cameras on the same dark scenes and confirmed everything is
normal after checking preview, photos, short video and playback with sound.
This is a short functional check, not a new HDR or endurance test.

To repeat the host chooser test from the CM13 root:

```sh
python3 device/xiaomi/nikel/camera/tests/check-preview-fps-units.py packages/apps/Camera2/src/com/android/camera/util/CameraUtil.java
```

Rollback: restore the saved prior APK with the same owner/mode/context and
reboot. No Boot or camera tuning rollback is required for this app-only fix.
