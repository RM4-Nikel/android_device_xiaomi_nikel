# Camera and video checkpoint — 2026-12-08

The user confirmed camera preview/settings and ordinary photo capture after selecting classic PhotoModule. New JPEGs were observed in DCIM/Camera. Video recording subsequently produced a valid 1920x1080 H.264 + AAC MP4 (6.826667 s, 198 video frames). The local sample decoded fully with ffmpeg without errors. After the final decoder fix the user confirmed video playback works; the log contains playback completion at 03:19:08 phone time and no new native or Java crashes. SurfaceFlinger PID 342, mediaserver PID 356 and system_server PID 808 survived playback.

## Changes kept separately

- b12d513: media HAL traversal of /mnt/user.
- 5c90e49: media HAL discovery of SensorService; preview initially waited indefinitely.
- 3e91b13 / Camera2 db23b557b: BottomBar zero-sized layout must still measure itself.
- 4a16a7a: optional front HDR gate for CaptureModule. This alone did not fix capture; rear HDR also hit the same stock MorphoHdrShot null pointer.
- 6b4074a / Camera2 8df8ad8e6: select classic PhotoModule and direct Camera API1 for stock HAL1.
- f82ca5c: stock Vcodec/MTK_SMI ownership and SELinux labels; fixes hardware encoder initialization and failed recording finalization.
- b9b550e / Gallery2 301e47308: tolerate unavailable optional BassBoost/Virtualizer effects rather than abort playback.
- dfaefd7: temporary software AVC decoding prevented the Mali crash, but dropped about 97% of 1080p frames in the diagnostic capture. Superseded by the changes below.
- 25cbec4 and f4bbd70 / frameworks/av 6125cb4f4 and 59b8cfbb9: hardware AVC decoding with standard planar byte-buffer output and software rendering. Native-window metadata and graphic buffers must be disabled before setup. The first incomplete transition failed with fillBuffer::storeFenceInMeta; the completed transition plays the recorded sample successfully.

The current TARGET_MTK_AVC_SOFTWARE_RENDERER flag is enabled only for Nikel. It targets the ordinary MTK AVC decoder, not secure playback or encoders, and rejects protected-buffer fallback. Opaque MTK decoder buffers previously crashed stock Mali in glEGLImageTargetTexture2DOES, causing SurfaceFlinger and the Android runtime to restart. The successful path keeps hardware decoding and avoids that native-buffer import.

## Platform patches

Apply the existing platform patches from README plus, in this order:

1. patches/camera2-bottom-bar-measure.patch in packages/apps/Camera2.
2. patches/camera2-front-hdr-gate.patch in packages/apps/Camera2.
3. patches/camera2-legacy-photo-module.patch in packages/apps/Camera2.
4. patches/gallery2-optional-audio-effects.patch in packages/apps/Gallery2.
5. patches/frameworks-av-mtk-avc-software-renderer.patch in frameworks/av (contains the complete transition, not two incremental patches).

Both ABI versions of libstagefright were built and installed; Camera2 and Gallery2 were rebuilt. Files were installed using TWRP and verified by readback, without wiping Data. Current Boot retains the validated stock kernel.

Private logs and sample recording remain local under /home/ma3axata/nikel-validation/2026-12-08/camera. The working-checkpoint subdirectory contains installed-version artifacts and SHA256SUMS. No personal media or raw logs are committed.

HDR stability, front video, flash, all resolutions, other video formats, DRM/secure playback and long-term behavior are not established by this test. These camera changes are not yet in the previously validated Wi-Fi/radio ZIP and have not been pushed. Recheck Wi-Fi and voice before packaging the next full ROM.
