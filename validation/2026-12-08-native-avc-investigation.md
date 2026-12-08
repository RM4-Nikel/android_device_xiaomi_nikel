# Native AVC output investigation — 2026-12-08

The validated checkpoint uses hardware OMX.MTK.VIDEO.DECODER.AVC decoding with standard byte-buffer output and software rendering. Hardware encoding also works. The unresolved component is direct native-buffer display through stock Mali, not hardware decoding itself.

## GitHub references examined

- https://github.com/andrea2107/nougat_device_xiaomi_hermes/commit/71c2be7ed215d2e1d862cc6c016e0edd4c022b41 — libui MTK interfaces/diagnostics; no verified direct fix for this fault.
- https://github.com/GlazeOS/frameworks_native/commit/40048a1532934ea34f0a4c4716ab7d3959992700 — related libui MTK compatibility changes, not adopted wholesale across Android versions.
- https://github.com/lollipopi9000/android_frameworks_native/commit/2e08d7cef87b487df37c6f9fccaba43cf1233324 — preserve GraphicBuffer handle value for Mali/PowerVR. The implementation already exists behind a CM13 flag.
- https://github.com/bq-mt65x2-dev/android_device_bq_mt6592-common/commit/cce2d2716e42145f95b179ab9b3a7fcc787d22d2 — MTK device enabling that flag.

## Controlled device trials

1. Native AVC output plus stock libgralloc_extra in ARM32/ARM64: reproduced SurfaceFlinger SIGSEGV at libGLES_mali.so glEGLImageTargetTexture2DOES+332, fault address 0x8. All four modified files were restored and verified. Swapping libgralloc_extra alone does not resolve the failure.
2. Native AVC output plus BOARD_EGL_NEEDS_HANDLE_VALUE, with the original working libgralloc_extra: reproduced the same fault and Android runtime restart. The trial flag commit 533e973 was reverted by 7e16bfc. libui and libstagefright in both ABIs were restored from pretrial backups and readback verified.

No Data wipe, factory partition changes or GPU binary patches were used. The previous working playback implementation remains the default. Build output is rebuilt with the default flags after the experiments. Older Android make reused objects across flag changes; ACodec.o and GraphicBuffer.o were explicitly invalidated as necessary to ensure the trial/default implementations were actually compiled.

Private evidence and rollback artifacts are local under /home/ma3axata/nikel-validation/2026-12-08/camera/native-stock-gralloc and egl-handle-native. Raw logs and user video are not committed.

## Next diagnostic boundary

Inspect the exact native-buffer format, usage, handle lifetime and EGLImage import/bind at the hardware decoder → BufferQueue → SurfaceFlinger boundary. The ALPS/CM13 differences examined in SyncFeatures and basic GraphicBuffer layout do not establish a fix. Do not claim that the GitHub patches solve MT6797 native output, or remove the validated software-renderer path before another controlled test succeeds.
