# LOS16 platform patch audit — 2026-12-13

Work is confined to `lineage-16.0-test`. Stable CM13, ALPS, calibration, phone partitions and user data were not modified. The phone continues to hold the previously working installation; this change produces build candidates, not a runtime validation claim.

## Disposition of all 19 original patches

| Original IDs | Decision | Location / reason |
| --- | --- | --- |
| 0001–0002 | Remove from platform | `device.mk` directly includes MTK selection and vendor copy rules, then filters source-HAL destinations locally. No custom product variable registration in build/make. |
| 0003 | Retain | xlog ABI belongs to liblog for existing closed consumers. Moving the function alone to an unreferenced library would not resolve imports. |
| 0004–0006 | Retain as one final patch | Strict FMRadio JNI compiler fixes belong to the app sources, not a hardware HAL. |
| 0007 | Retain | tinycompress uses sanitized Bionic per-ABI UAPI, avoiding ARM64 headers in ARM32 compilation. |
| 0008 | Retain | EGL exports a legacy query alias required by libgem, forwarding to the actual implementation. |
| 0009–0012 | Retain as one final patch | Versioned ARM32 libc/libm aliases required by Mali and codec blobs. A shim needs explicit loader or blob dependency/version changes and cannot simply replace these bindings. |
| 0013–0015 | Remove | Disabled/negative SurfaceFlinger and HWC diagnostics are not required by the working SF10/three-buffer configuration. |
| 0016–0017 | Move to device | `mtk/bluetooth/impl` contains the tested STP/H4 implementation and its dependencies. Common hardware/interfaces is restored. |
| 0018 | Retain | Optional DLE negotiation is inside the host Bluetooth stack. A transport HAL should not rewrite HCI events to fabricate capabilities or completions. |
| 0019 | Retain, radio still unvalidated | Real libnetutils CCMNI ioctl ABI for closed modem consumers. Not a working-radio claim and not a fake throttle implementation. |

The active queue has seven final patches. Seven original platform changes are eliminated; combining the remaining follow-up fixes reduces patch-file count by a further five without claiming those ABI requirements disappeared. Original patch files remain in Git history and a workspace backup, outside the active device patch directory.

## Compatibility and build checks

- All seven active patches pass reverse `git apply --check` against current source.
- build/make is byte-equivalent to the parent of its first Nikel patch.
- hardware/interfaces is byte-equivalent to pre-Nikel base `247f33d`.
- All copied Bluetooth C++ and header files are byte-identical to saved working hardware/interfaces revision `7eafd414`.
- The final product copy list drops exactly seven stock files: ARM32/ARM64 consumerir, GPS and lights, plus ARM64 sensors. Their source modules remain selected. No unrelated copy is added or removed.
- The device implementation is ARM32 and installed as `android.hardware.bluetooth@1.0-impl.nikel.so`. Standard Pie passthrough discovery accepts the package/version `-impl` prefix and `.so` suffix (system/libhidl/transport/ServiceManagement.cpp). No loader patch is required.
- When installing or packaging this candidate, do not retain the obsolete generic Bluetooth implementation beside the Nikel one. Stale generic build-output HAL files were backed up under `platform-patch-cleanup/rollback-generated` and removed. The phone still contains its previously working implementation; no live replacement has been performed here.

Graphics settings remain SF10 ms, app default 1 ms, three framebuffer buffers, OpenGL HWUI and partial updates disabled. Kernel, firmware, B6 tuning, camera metadata and OTP are unchanged by this cleanup.

Build validation passed for the local Bluetooth HAL, its service, SurfaceFlinger and HWC2-on-1 adapter (ARM32 and ARM64). The HAL exports `HIDL_FETCH_IBluetoothHci`; source HAL copy conflicts are absent from the final build log.

## Rollback

[Repository HEAD snapshot](los16-platform-patch-cleanup-rollback.json) records every affected repository's original branch and commit before edits. Local tag `rollback-platform-cleanup-20261213` pins each original repository HEAD. Original commits remain reachable in local history, and the original queue at device revision `38cdf1f` preserves provenance. Private working Boot/file backups remain under the project's `lineage16-planning/phone-firstboot/20261213/rollback`. No new Boot or ZIP is flashed by this task.

Local build logs and before/after product lists are under `lineage16-planning/platform-patch-cleanup` in the project workspace. Runtime testing of the rebuilt candidate is still required before treating this refactor as phone-validated.
