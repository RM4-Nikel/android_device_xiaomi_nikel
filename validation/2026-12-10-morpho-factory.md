# Morpho parent factory integration — 2026-12-10

## Result

The main source `createShotInstance` and `CamAdapter::takePicture/updateShotMode` now route to Morpho HDR/HHT in the isolated `NIKEL_BUILD_CAMERA_MORPHO_SHOTS=true` candidate. Both ARM and ARM64 shared objects build successfully. This supersedes the factory guard boundary in [the capture recovery report](2026-12-10-morpho-capture.md). Production package lists remain unchanged; no phone access, installation, ZIP build or push occurred.

This is source-path, compiled ABI and host-provider validation. It is **not a successful hardware HDR/HHT capture test**. Real P1/P2 callback timing, actual Morpho processing, ISImager conversion and resulting JPEG/image quality remain unverified on Nikel.

## Factory and selection

- The HDR guards in both adapter entry and factory are disabled only for the Morpho-enabled candidate. Without the flag, the earlier explicit rejection remains.
- HDR/ZSD HDR use `persist.camera.mtkhdr`: default/zero/negative select Morpho; positive selects the existing MTK provider. Morpho receives the actual captureOptions argument.
- ZSD recognizes stock `mi-hdr=true` with HDR priority. Otherwise `night-shot=on` or `night-anti-motion=on`, outside stereo refocus/VSDOF, invokes the stock 3A HHT decision. Engineering and video snapshot mode overrides remain intact.
- Stock OEM HHT mode is 24; ALPS has no matching enum, so it is explicitly named without aliasing another ALPS mode. HHT gets packet low byte = frame count, next byte = luma/tuning level, and anti-motion boolean = AE/profile argument. The separate postprocessing algorithm device profile remains selected by `ro.product.device`.
- `persist.camera.hht.disable>0` disables HHT. If 3A creation fails, the observed stock helper fallback returns count 3. Successful 3A instances are destroyed.
- HDR/HHT factory instances are refreshed on each creation request so changed options, tuning/count/profile and Morpho/MTK property choice cannot reuse a stale provider. Normal-shot reuse is retained.

## ABI correction and capture review

The ALPS IHal3A interface lacked the appended stock HHT method. A scoped compatibility header adds `isMorphoHHTEnabled(int)` at virtual slot 26 and serves both `<IHal3A.h>` and `<Hal3/IHal3A.h>` include paths. The original SDK remains unchanged. The initial compile exposed the second include spelling; the follow-up fixes it.

Both stock `NS3Av3::Hal3AAdapter3` tables identify that method at slot 26. Compiled calls use 104 bytes on ARM and 208 on ARM64. Raw internal Hal3ARawImp has a different interface/table; the checker specifically verifies the adapter receiver returned for Camera-3, not those internal tables.

The reviewed source chain is: takePicture stores options and selects mode → updateShotInstance forwards options to the parent factory → IShot wraps Morpho → adapter resets shot, sets callback/ShotParam/JpegParam and sends capture → RAW requests and selectors → metadata/image result collection → NV21 packing/Morpho wrapper → first-frame writeback and ISImager thumbnail → ExifJpegUtils → shutter/raw/compressed-image callbacks → pipeline/pool cleanup. These calls are connected in source and linked candidates; the host tests cover segments with fake providers, not this entire chain running against Android hardware.

Review also added source-count reset during completion/abort: late callbacks cannot restart a completed/aborted encoding job. Existing class sizes/tail offsets and 160/320-byte vtables remain compile/ELF checked. No B6 tuning, customization/metadata binaries or kernel OTP code was changed.

## Build and checks

Final build succeeded in 42 seconds. Object timestamps confirm both adapter objects include the final `mi-hdr` change. The compiled ShotFactory objects reference both Morpho factories; linked shared objects define all stock direct Morpho class methods and HHT state/helper symbols. Recursive ELF checks find no missing dependencies, unresolved strong imports, own-method imports or stock camadapter dependency.

Host ASan/UBSan tests passed:

- Actual parent factory/update-mode/HHT-helper bodies with mock parameters and 3A: default/property alternatives, options, HHT packet forwarding, cached provider refresh, create failure, stereo/engineering/video precedence, HHT disable/null-3A fallback, mi-hdr priority.
- Actual capture-command bodies with fake pipeline: growing exposure-request prefixes, delayed-request exclusion from output count, RAW selection/submission, async result and cleanup. Injected provider/3A/settings/streams/pool/pipeline/selector/submission/missing-callback/encode failures return false and complete cleanup.
- Actual async encoder and JPEG callback bodies: one job only, readiness gating, processing/pool/null-pool/Exif/encode/lock/address/bounds failures, unconditional completion and pool return; successful shutter → raw → JPEG order.
- Actual padded-row-copy code and algorithm-wrapper sources with mock algorithms; the disabled-routing guard tests still pass.

Tests isolate functions and substitute providers; they do not validate real AE, actual Android ownership/timing, Exif encoding, hardware resizing or camera images. Optional Xiaomi CPU boost/watermark reconstruction remains out of scope of this candidate.

Preservation checks: 118 camera inventory files, 20 protected baseline files and 1141 provenance entries match SHA-256. Working stock blobs remain available for rollback. Generated binaries are local artifacts and are not committed.

## Reproduce

From configured CM13 root with the existing Java 8/Python 2 environment:

```sh
bash device/xiaomi/nikel/camera/candidates/build-morpho-shots.sh
python3 device/xiaomi/nikel/camera/candidates/check-morpho-shots.py /home/ma3axata/cm13 /tmp/morpho-linked
python3 device/xiaomi/nikel/camera/candidates/check-morpho-routing.py /home/ma3axata/cm13 /tmp/morpho-routing
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-routing.py
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-capture-flow.py
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-encode-flow.py
```

Artifacts: `out-nikel-exif-candidate/target/product/nikel/system/{lib,lib64}/libcam.camadapter.nikel_candidate.so`. See the companion JSON for hashes and exact dependency results. The next validation boundary is an explicitly authorized one-library installation and real HDR/HHT photos; it was not performed here.
