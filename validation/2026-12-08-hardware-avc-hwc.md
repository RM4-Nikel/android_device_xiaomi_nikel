# Native hardware AVC and HWC checkpoint — 2026-12-08

The user confirmed moving video and audio after LiveDisplay was disabled. Active on-device dumps then confirmed:

- OMX.MTK.VIDEO.DECODER.AVC, decoded buffer size 1920x1088 (visible crop 1920x1080).
- 53 decoded frames, 0 dropped frames (0.00%) in the sampled playback interval.
- SurfaceView format 0x7f000001 assigned to HWC, not GLES; HWC enabled.
- Playback completion event received; SurfaceFlinger PID 338, mediaserver PID 357 and system_server PID 811 remained unchanged.

## Root cause and fix

MTK 0x7f000001 is HAL_PIXEL_FORMAT_NV12_BLK, a tiled format. Diagnostic libgui captured a non-null EGLImage followed immediately by glEGLImageTargetTexture2DOES+332 crashing stock Mali at address 0x8; the driver's import log reported img[0 0]. Relabeling the buffer as linear YUV is incorrect.

The legacy no-native-fence path in SurfaceFlingerConsumer eagerly bound every acquired buffer to GLES before HWC selected composition. For MTK block NV12, the new path waits for the producer fence with a bounded timeout, then leaves the frame for HWC. Layer::onDraw refuses an unsupported GLES fallback for this format instead of crashing the Android runtime. This guard may show black video when hardware composition is unavailable; it is not a general tiled-to-linear converter.

LiveDisplay default night mode applied a software color matrix and globally disabled HWC. Turning it off and waiting for the transition changed HWC to enabled and allowed the overlay path to work. config_defaultLiveDisplayMode is now 0 in the device overlay; on the existing phone display_temperature_mode was set to 0. Color calibration, night mode, accessibility transforms or developer Disable HW overlays can still prevent HWC composition. Do not enable them while validating this path.

## Commits and build

- frameworks/native: 28878ccc2 + 360b79c32; device patches 39c76c9 + 2b2aba2.
- e444227: default LiveDisplay off for new builds.
- Subsequent BoardConfig change makes TARGET_MTK_AVC_SOFTWARE_RENDERER default false and retains TARGET_MTK_NV12_HWC_ONLY=true.
- Apply patches/frameworks-native-mtk-nv12-hwc.patch to frameworks/native in addition to the existing camera/video patches. The optional stagefright software-renderer patch is retained as fallback, not selected by default.
- Do not enable TARGET_MTK_NATIVE_BUFFER_DIAGNOSTICS in a release. The diagnostic patch is opt-in and disabled on the working phone.

Both ABI versions of libsurfaceflinger and libstagefright were installed through TWRP and readback verified. Existing working libgui/libui and ALPS libgralloc_extra were retained. No Data wipe or factory partition changes. Native replacement trials with stock libgralloc_extra and EGL handle preservation did not fix the crash and were rolled back.

Private evidence: /home/ma3axata/nikel-validation/2026-12-08/camera/nv12-hwc. The working-native-checkpoint directory contains tested library artifacts and hashes. Raw logs and personal video are not committed.

Scope: ordinary non-DRM H.264 1080p playback of the recorded sample, hardware H.264 recording previously validated. HEVC, VP9, secure playback, screen recording, picture-in-picture, other displays/resolutions and long-term performance remain untested. Camera HDR remains unverified. This change is local and not yet packaged into a new full ZIP or pushed.

Subsequent tests: [HEVC Main 8-bit](2026-12-08-hevc.md) and [VP9 Profile 0](2026-12-08-vp9.md) passed at 720p30 and 1080p30 with hardware decoding and HWC output. The earlier untested list above describes this checkpoint before those tests.

## Follow-up: hardware LiveDisplay

The original software LiveDisplay limitation was resolved for color temperature
by the device CCORR backend. See [LiveDisplay validation](2026-12-08-livedisplay.md).
Other software color transforms and Disable HW overlays remain unsupported for
MTK tiled NV12 composition.
