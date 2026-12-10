> Historical static-archive stage. Superseded by [linked capture/callback recovery](2026-12-10-morpho-capture.md); its NV21 format correction and current build instructions take precedence.

# Morpho shot-class and pipeline recovery stage — 2026-12-10

This is a **partial, compile-only recovery**, not a completed Morpho capture pipeline. Source declarations, constructors, destructors, factory bodies, trivial lifecycle/command dispatch and a provisional ALPS pipeline substrate compile into ARM and ARM64 static archives. No linked/runnable shot DSO has been produced. Twelve stock class methods per class remain unrecovered, including capture entry and asynchronous callbacks. The earlier standalone algorithm-wrapper DSO remains separate and is not connected to these archives or camadapter.

## Stock object and factory contracts

182 stock methods from both ABIs were extracted for MorphoHdrShot, MorphoHhtShot and ZsdVendorShot. Private disassembly/method inventory is in `camera-research/2026-12-10-morpho-shots`. ALPS ZsdVendorShot provides the common infrastructure, but a renamed copy is not a validated Morpho implementation.

| Contract | ARM | ARM64 |
| --- | --- | --- |
| MorphoHdrShot allocation/sizeof | 396 | 792 |
| MorphoHhtShot allocation/sizeof | 384 | 784 |
| Callback listener subobject offset | 148 | 216 |
| Both class vtable sizes | 160 | 320 |
| dump flag offset | 356 | 744 |
| frame-count offset | 360 | 748 |
| HDR option / HHT tuning-level offset | 364 | 752 |
| HDR low-EV / HHT profile offset | 368 | 756 |
| HDR high-EV / HHT setting-type offset | 372 | 760 |
| HDR three-word exposure-EV array offset | 376 | 764 |

Compile-time checks enforce object sizes and the listed tail-field offsets for both ABIs. Constructors preserve the raw HDR option and all HHT count/level/profile arguments without discarding them. Some fields are deliberately left for the unrecovered capture/setting policy to initialize, as stock does; these classes cannot currently execute a capture.

The initial callback interface copied from ZsdVendorShot yielded 156/312-byte tables, one pointer shorter than stock Morpho. Adding Morpho's virtual RefBase relationship restores 160/320-byte table sizes and the stock callback this-adjustments. Shared callback helpers are scoped to the recovery code. This supports the inheritance/layout interpretation, not full object/runtime equivalence.

HDR factory stock evidence: ARM allocation 396 (0x18c), ARM64 792 (0x318), constructor `(name, shotMode, openId, captureOptions)`. It also preserves the observed diagnostic property side effects: when the first character of `persist.camera.enable.log` is `0`, set it to `1`; format the option as `-remainder +quotient` using signed decimal division by 10 into `persist.camera.debug.checkerf`. These properties were only tested through mocks, never changed on a phone.

HHT factory stock evidence: ARM allocation 384 (0x180), ARM64 784 (0x310), constructor `(name, shotMode, openId, count, level, profile)`. Both factories create an implementation, check onCreate, wrap it in IShot and clean up a failed creation. The trivial onCreate/reset success returns and empty onDestroy/cancel bodies are observed stock behavior, not replacements for missing capture logic. Capture/callback methods themselves are not stubbed.

## Provisional pipeline substrate

Real ALPS source bodies were prepared for createStreams, getLegacyPipelineMode, createPipeline, constructCapturePipeline, getSelectorData, submitCaptureSetting, beginCapture and endCapture. They cover stream/provider/pool construction, metadata listeners, RAW acquisition, source submission and drain infrastructure. This is source reuse pending detailed Morpho-specific verification, **not proof of stock pipeline equivalence**. Some stock call sequences are structurally similar; source bodies are not claimed to be instruction-identical.

Known unresolved differences include:

- Morpho HDR decodes the raw option into an exposure policy and clamps/scales EV settings. Its exposure array and capture count cannot simply be replaced by the one-frame vendor-shot policy.
- Morpho HHT stores a setting-type field, and its stock endCapture conditionally restores the selector for one setting type. The provisional ZsdVendorShot drain/restoration body is unconditional and must be adapted before linking a runnable candidate.
- The common pipeline outputs YUY2; the algorithm wrappers require tightly packed semiplanar YUV420. CDPResize/CDPResize_simple and buffer allocation/locking/strides are not recovered yet.
- onCmd_capture, onMetaReceived, onDataReceived, postProcessing, checkStreamAndEncodeLocked, exposure/setting methods and JPEG/postview handling remain absent. Async error/cancellation cleanup must be reviewed together, to prevent waits for frames that will never arrive.

The archive checker records all missing stock class methods, including unreferenced nonvirtual methods that a simple undefined-symbol check would miss. Five direct/adjusted missing symbols per object currently refer to the capture entry and metadata/image callbacks. Linking against stock camadapter would silently satisfy some of them with original methods and could mix layouts/ownership; no such shared-library build is provided.

## Build and tests

The initial compile exposed a missing ExifJpegUtils include path; switching to the actual ZsdVendorShot infrastructure include closure fixed it. Final ARM and ARM64 static-archive build passed in 39 seconds, including all size/offset assertions. The archive member ELF classes, factory/constructor definitions, vtable byte sizes, callback adjustments and remaining own-method references were inspected. This is not a full ABI approval or a successful shared-object link.

Factory tests extract the actual source bodies and use mock classes, ownership and property APIs under ASan/UBSan. They cover signed HDR option formatting (including INT_MIN/INT_MAX), property preservation, forwarding of all HHT arguments, wrapper lifetime and failure cleanup. They do not execute the real Android RefBase/classes or camera pipeline. Leak detection remains disabled due to the environment's tracer limitation.

Reproduce from configured CM13 root:

```
bash device/xiaomi/nikel/camera/candidates/build-morpho-shots.sh
python3 device/xiaomi/nikel/camera/candidates/check-morpho-shots.py /home/ma3axata/cm13 /tmp/nikel-morpho-shots-contract
ASAN_OPTIONS=detect_leaks=0 python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-factories.py
```

The target is `nikel.morpho.shots.contract` / `_32`, producing `.a` archives in the isolated output directory. No product package, shared-library link or camera factory routing is enabled. B6 tuning, protected metadata and kernel OTP remain unchanged; no phone access, installation, ZIP build or push occurred.

Preservation checks: all 118 stock camera inventory files, 20 protected baseline files and 1140 source provenance records match SHA-256. The source tree is committed; no proprietary binaries or compiled archives are committed.

## Decoded policy notes for the next source stage

Additional stock instructions establish HDR option decoding: low = -(option % 10), high = option / 10 with signed truncation. Jump tables remap -6→-5, -1→-2, 1→2, 6→5; other values remain unchanged. The exposure sequence is zero followed by nonzero low/high, with fallback [0,-3,3] when both are zero. Gain uses pow(2, EV/3 clamped to ±1.5), converted/multiplied as float; ISP gain is 1024 and delayed originals follow. The normal-domain arithmetic is decoded but is not implemented in the class stage; uint32 conversion/overflow behavior still needs both-ABI review.

HHT setting type is 3 for profile zero, otherwise 2. For nonzero profile, its stock exposure path uses exposure×2/3 and AFE gain×3/2 (normal nonoverflow domain), then appends delayed originals. Selector restoration is gated by setting type 2. These observations are recorded in the machine-readable result as pending policy, not claimed as implemented or tested camera behavior.
