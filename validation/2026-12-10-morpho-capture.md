# Morpho capture, callbacks and frames — 2026-12-10

## Result and boundary

ARM and ARM64 `libcam.camadapter.nikel_candidate.so` successfully link the recovered MorphoHdrShot/MorphoHhtShot methods, source camadapter infrastructure, and reconstructed HDR_Function/PhotoSolid_Function wrappers against the unchanged stock algorithm DSOs. This supersedes the incomplete static-archive stage in [the earlier report](2026-12-10-morpho-shots.md). Both classes now define every direct method exported by stock, including capture, callbacks, settings, postprocessing and CDPResize variants. No undefined own-class methods, missing dependencies or unresolved strong imports remain; stock camadapter is absent from the dependency closure.

These are isolated candidates. Parent factory/product routing is still guarded, no production package was switched, and no phone access, installation, ZIP build or push occurred. Successful linkage does not establish working HDR/HHT capture on Nikel.

## Recovered behavior

- HDR decodes signed decimal options, remaps EV endpoints (-6→-5, -1→-2, 1→2, 6→5), orders zero/low/high and defaults to [0,-3,3]. Exposure scaling follows stock float/pow arithmetic with ±1.5 EV clamp, ISP gain 1024, then unchanged delay requests.
- HHT uses setting type 3 for constructor profile zero and 2 otherwise. Its adjusted exposure/gain use the stock unsigned arithmetic. The constructor profile controlling AE is separate from the algorithm profile selected by `ro.product.device` (nikel=2, omega=1).
- Capture submits exposure packets and selected RAW requests through the ALPS pipeline substrate. Output frames exclude delay requests. HHT endCapture selector restoration is conditional on setting type 2; failure/final cleanup restores the default selector.
- Metadata and image callbacks collect per-request results, return RAW buffers, and start one async encoding job only after all required results arrive. Buffer errors and metadata errors terminate collection. Completion signals on algorithm/encoder failures as well as success. Capture cleanup drains/flushes the pipeline and waits workers before releasing state.
- **Correction to the earlier report:** stock Morpho main output is NV21 (0x11), not YUY2. Thumbnail is YUY2 (0x14). Source main frames are validated as two-plane NV21 and packed row by row into tight YUV420; padded bytes are never copied into the algorithm allocation. The algorithm writes the first frame, which is unpacked using destination strides.
- ISImager performs thumbnail conversion/resizing. ImageBufferUtils supplies locked intermediates for upscaling beyond the 32x limit; intermediate cleanup is paired. First-source app/HAL metadata feeds ExifJpegUtils, then shutter/raw/JPEG callbacks deliver the result.
- Pool, 3A, malformed-plane and RAW-setup failures are checked. BufferPoolImp returns normal `sp` ownership, so the candidate uses releaseToPool rather than an unpaired manual decStrong.

## Validation

Final dual-ABI build: `build-capture-resources.log`, make success in 39 seconds. Build artifacts and full ELF results are retained in the local research workspace. The ELF checker verifies bitness, SONAME, real algorithm dependencies, every stock direct class method, absence of own-method imports, vtable byte sizes and recursive dependency resolution. Compile-time assertions retain the previous class sizes/tail offsets and callback virtual-base relationship. Vtable sizes alone are not full semantic ABI proof.

ASan/UBSan host checks passed for actual algorithm wrapper sources with mocked Morpho implementations; extracted factory bodies; extracted HDR/HHT selection bodies (including INT_MIN/INT_MAX); and actual row-copy code with padded/truncated/null/overflow-sized inputs. These tests do not execute Android capture callbacks, real hardware conversion or real algorithms. Initial sandboxed sanitizer runs failed because LeakSanitizer cannot run under ptrace; the same tests passed outside that traced sandbox.

Preservation checks match all 118 camera inventory files, 20 protected baseline files and 1140 source provenance records. B6 tuning, customization/metadata libraries, stock algorithm binaries and kernel OTP were not modified. No generated/proprietary `.so` is committed.

## Remaining limitations

The shared object is a source recovery candidate, not an instruction-identical reconstruction. Pipeline substrate comes from adapted ALPS ZsdVendorShot; actual callback ordering, repeated shots, real AE exposures, JPEG metadata/rotation and thumbnail conversion must be checked on a phone after an explicit installation request. Optional Xiaomi CPU performance boost and watermark paths are not reconstructed. Conservative validation rejects malformed inputs, counts outside supported wrapper ranges or excessive delay counts; unsigned conversion saturates at UINT_MAX rather than relying on undefined C++ float conversion. No fake success path or missing-method delegation is used.

The top-level OEM factory guard is intentionally retained pending integration review and runtime validation. These artifacts must not be presented as a ready-to-install replacement.

## Reproduction

```sh
# Configured CM13 shell with Java 8 and the existing Python 2 wrapper on PATH
bash device/xiaomi/nikel/camera/candidates/build-morpho-shots.sh
python3 device/xiaomi/nikel/camera/candidates/check-morpho-shots.py /home/ma3axata/cm13 /tmp/nikel-morpho-linked
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho.py
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-factories.py
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-policy.py
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-frames.py
```

Artifacts: `out-nikel-exif-candidate/target/product/nikel/system/{lib,lib64}/libcam.camadapter.nikel_candidate.so`.
