# Nikel · SHIFT6m r20p0 / HWC2 · Android 9

Tested 2026-12-16 on lineage-16.0-test with kernel c8a0b5aa. Keep the Nikel
r18p0 UK 10.6 kernel driver and add GED commands 100, 101, 102 and 105.
The Mali userspace version is r20p0-01rel0. The source for the display
header and GED interface is [SHIFTPHONES 028784a](https://github.com/SHIFTPHONES/android_kernel_shift_mt6797/tree/028784a92a3159d90d7cd18b0415c320303b1cfb/drivers/misc/mediatek).
Use the vendor partition from [SHIFT6M SOS 1.9 G](https://downloads.shiftphones.com/builds/SHIFT6M.SOS.1.9.G.20231220-RELEASE-OTA.zip).
The extraction script verifies the raw vendor image digest.

## Reproduce

Use a scratch copy of this directory with ANDROID_BUILD_TOP and
ANDROID_PRODUCT_OUT pointing to an existing Pie Nikel build. Use Python 3,
debugfs, patchelf and the tree's GCC 4.9 toolchains.

```bash
set -eu
device="$ANDROID_BUILD_TOP/device/xiaomi/nikel"
for l in lib lib64; do
    mkdir -p rollback/$l
    cp "$ANDROID_BUILD_TOP/vendor/xiaomi/nikel/proprietary/$l/libgem.so" rollback/$l/
done
bash extract.sh /path/to/SHIFT6m-vendor.img
bash prepare.sh
bash build.sh
bash bridge.sh
python3 audit.py stage $(cat extra) libgem.so libge_nikel.so libdisp_nkl.so
sha256sum -c "$device/mtk/mali-r20p0/SHA256SUMS"
cp -r stage "$device/mtk/mali-r20p0/"
```

The local stage is ignored by Git. Without it the build defaults to the old
stack. NIKEL_SHIFT_HWC2=false selects the old profile explicitly. The test
libhardware redirects module lookup only in the temporary shell test.
Keep it out of /system. Run ANDROID_SERIAL=... bash test.sh on a test device.
The standalone EGL probes do not validate display scanout.

## Display integration

Only the SHIFT composer imports nkctl. Map panel info, present fences, input,
output and frame requests to Nikel. Keep the Nikel limit of eight inputs and
one constant layer. Disable HRT, partial update and kernel-side fence waits
in the advertised capability set. Additional display features and external
displays are unverified. The original 80-byte session structure placed the
connected flag at 52. The 84-byte OTA layout reads refresh there and checks
connection at 56. Incorrect layouts caused invalid geometry then a disconnected
panel in earlier attempts.

Pie Composer 2.1 detects version 2 at runtime. The installed system still has
ro.hardware.hwcomposer=nikel. Its loader passes v2 straight through. The build
profile sets TARGET_USES_HWC2=true and selects mt6797 directly. Three framebuffer
buffers and the 10 ms SurfaceFlinger phase are unchanged. The 1.5 preview hook
does not apply to v2. See the [Snap and hardware playback tests](../../docs/los16-hwc2-media-20261216.md).

## Device results

- Boot and 22 existing files backed up before writes. TWRP installation with no wipe.
  Verified full Boot readback, unchanged tail and all 24 graphics file digests.
  Re-extraction and the Pie target build reproduced all 24 digests. No full ZIP test.
- Android completed boot at 1080×1920. SurfaceFlinger reports 61.13 Hz and Device
  layers. User confirmed correct display and smooth transitions.
- ARM and ARM64 system AHardwareBuffer import and 32 pixel readbacks each passed.
  Three fds and 48 integers per handle. No observed GED allocation failures after boot.
- Jelly passed twice. Scroll jank was 62.97% and 76.09% in the synthetic Canvas
  workload. WebView passed twice with one additional incomplete result callback.
  No GL_OUT_OF_MEMORY or process replacement in the completed runs.
- Explicit standalone libgem unload triggers a Bionic double mutex destruction
  abort with either the old or adapted library. This remains unresolved. The final
  boot showed no corresponding service crash. No Vulkan or sustained load test.
