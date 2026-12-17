# LineageOS 16 platform patches

Apply only the seventeen top-level patches with `git am` in the indicated checkout. Already patched local test repositories need no reapplication. The archived CM13 queue outside this directory is not the LOS16 queue.

| Patch | Checkout | Why retained |
| --- | --- | --- |
| 0001 core xlog | system/core | Closed MTK consumers import the liblog entrypoint. A separate unused shim does not satisfy those bindings. |
| 0002 FMRadio cleanup | packages/apps/FMRadio | Real compiler fixes to the app's own JNI sources; no warning suppression. Consolidates three fixes. |
| 0003 tinycompress UAPI | external/tinycompress | Per-ABI sanitized headers prevent ARM64 headers shadowing ARM32 headers. This is a library build correction. |
| 0004 EGL query ABI | frameworks/native | libgem imports the legacy C++ name from EGL; forwards to the real implementation. |
| 0005 versioned Bionic ABI | bionic | Mali/codec imports require particular libc/libm symbol versions. Consolidates four commits into the final diff, retaining modern exports and tests. |
| 0006 Bluetooth DLE | system/bt | Controller capability negotiation resides in the host stack. The opt-in firmware quirk avoids an unsupported command without invented replies. |
| 0007 CCMNI ABI | system/core | Legacy modem consumers need real libnetutils ioctl exports; preserves kernel errors. Radio remains unvalidated. |
| 0008 Nikel AVC | frameworks/av | Use an 8-byte gralloc descriptor for 32-bit MTK AVC camera input on Nikel. BufferMeta retains ownership of the received handle. |
| 0009 Nikel AVC ION | frameworks/av | Apply after 0008. Keep a stable handle per camera allocation until the encoder is released. |
| 0010 Unsupported PNO | frameworks/opt/net/wifi | Stop wakeup retries on invalid PNO requests. |
| 0011 Nikel deep idle | frameworks/base | Sample the accelerometer when Nikel lacks a wake-up motion trigger. |
| 0012 Snap low-light video | packages/apps/Snap | Allow 5–30 fps on both Nikel cameras in standard 30 fps video mode. |
| 0013 Snap preview | frameworks/native | Route mirrored and 16:9 Snap YV12 previews on Nikel through GLES. Protected layers and Gallery overlays remain eligible for hardware composition. |
| 0014 Nikel AVC on SHIFT | frameworks/av | Select fd index 1 for the tested three-fd, 48-int gralloc handle. Keep legacy handles unchanged. |
| 0015 MTK decoder spares | frameworks/av | Start AVC, HEVC and VP9 with two spare buffers on Nikel. Preserve both minima and the remaining retries. |
| 0016 WMT SoftAP | hardware/interfaces | Use the registered ap0 interface for Nikel tethering. Keep station mode on wlan0. |
| 0017 Settings status bar | frameworks/native | Use client composition for the non-secure status bar during Settings scaling over Launcher on the Nikel primary display. |

See [idle drain measurements and test plan](../../docs/los16-idle-20261216.md).

Removed from the active platform delta: build copy override extension (2 patches), SurfaceFlinger/HWC diagnostics (3), shared Bluetooth H4 edits (2). Source HAL selection is now device-local; Bluetooth transport is built under `mtk/bluetooth/impl`. Only the Nikel SoftAP patch remains in hardware/interfaces. The build/make checkout has no Nikel changes. SF10 ms, app default 1 ms, three framebuffer buffers and HWUI settings are retained.

All 19 original patch files remain in Git history at device revision `38cdf1f` and in the private workspace backup `lineage16-planning/platform-patch-cleanup/original-patches`. This reduces platform changes as well as consolidating follow-up fixes; consolidation alone is not presented as removing compatibility requirements.

See [audit and validation](../../docs/los16-platform-patch-cleanup-20261213.md). No phone files or Data are changed by this cleanup.
