# ZsdVendorShot stock-contract restoration — 2026-12-10

The remaining stock-only ZsdVendorShot exports are restored together with their behavior and callsites. Both camadapter candidate ABIs build. The production stock library, B6 tuning/metadata files and kernel OTP remain unchanged. No phone access, installation, firmware ZIP build or push occurred.

## Exposure sequence: updateCaptureParams

Stock exposes `(int shotCount, Vector<CaptureParam_T>& output)`, while the available ALPS source used a third vector pointer for original exposures. Stock always queries capture delay, appends the requested modified exposures to the output vector (ISP gain 1024, other copied fields preserved), destroys the acquired 3A instance, then appends the unchanged original exposure once per delayed frame. The candidate now implements that exact sequence and signature. The separate original-exposure vector is removed.

ARM64 stock evidence: 3A controls 0x283/0x284/0x28a at 0x70d68/0x70d84/0x70da8, modified exposure loop at 0x70dd4, then original-delay append loop at 0x70e4c. Candidate machine code independently uses the same control IDs. Both stock and candidate method disassemblies for ARM and ARM64 are kept privately in `camera-research/2026-12-10-zsdvendor`.

## RAW request selection: applyRawBufferSettings

The extra stock integer is the requested output count, not an ignored flag. After submitting all settings to preview, stock keeps at most the first requested number of returned request IDs before setting ZsdRequestSelector. Trailing delay requests are therefore not selected as output images. The candidate restores the settings/count signature and this selection logic. The existing provider/flow-control/helper checks, sensor-size request metadata and selector installation remain intact.

ARM64 evidence: input count saved at 0x753ec; returned vector size compared with sign-extended count at 0x756b8; prefix copied at 0x756d8, or entire vector copied at 0x75948. The source uses the same size_t comparison: a negative count selects the entire vector, zero selects none, and an oversized count selects all. This preserves stock boundary behavior; negative counts are not an intended user capture mode.

## HDR request route and output count

The stock onCmd_capture path sends exposure settings to the preview pipeline before obtaining RAW. For each exposure (including delayed originals), it copies the existing app/HAL request metadata, adds the 36-byte AE capture packet, writes focus-pause value 0 for index zero and 1 for later requests, and sets app scene mode HDR (18). It appends that SettingSet and submits the growing prefix immediately. Each iteration overwrites the previous submission result; the last result determines success, matching stock. Although submitting prefixes is unusual, it is established by the actual branch back from 0x77440 to 0x7723c and was not replaced with a guessed one-shot batch.

The requested output count stays fixed (the current vendor-shot constant is one). Appended delay exposures do not increase the encoder source count or the number of captured output images. The newer ALPS per-output injection of HDR exposure/focus metadata after RAW selection is removed; the stock path passes the selected request metadata through to capture instead.

Compile-time assertions validate CaptureParam_T size 36 and request constants 0x30002 (AE packet), 0x3000c (focus pause), 0x10010 (scene tag), HDR value 18. These operate on generated capture requests; no protected B6 tuning/metadata blobs or templates were edited.

## Verification and limits

The dual-ABI build completed successfully in 40 seconds. All stock exports containing ZsdVendorShot are present in both candidates. The ZsdVendorShot virtual-table size and resolved slot fingerprints match stock for ARM and ARM64. Matching slots/names do not validate complete method bodies or hardware behavior.

`test-zsdvendor.py` extracts the actual exposure method, selector block and HDR request block. With mocked 3A/metadata services, ASan/UBSan checks passed for zero/one/multiple output exposures, zero/two delayed exposures, modification/original order, 3A query/destruction ordering, negative/zero/short/equal/oversized selector counts, preservation of pre-existing metadata, exact AE packets, focus/scene values, growing request prefixes, fixed output count and last-submission-result behavior. It does not execute the whole Android pipeline or test asynchronous camera hardware. Leak detection is disabled because LeakSanitizer is unavailable under the environment tracer.

Reproduce with the existing CM13 build environment:

```
bash device/xiaomi/nikel/camera/candidates/build-camadapter.sh
ASAN_OPTIONS=detect_leaks=0 python3 device/xiaomi/nikel/camera/candidates/tests/test-zsdvendor.py
```

Morpho HDR/HHT remains outside this change and still lacks available wrapper source. This candidate is not approved for installation as a complete camera replacement. Runtime preview/selector/flash/HDR behavior requires a later, separately authorized device test.

## Separate commits

- 168d57a: two-argument exposure method and delayed-original ordering.
- d6a9781: output-count argument and RAW request-ID selection.
- 27a2d36: HDR preview requests, output count and capture metadata route.
- f6a93fb: reproducible extracted-source contract tests.

Final ABI inspection: required consumer imports, unresolved strong imports and missing dependencies are all zero in both ABIs. Missing stock exports dropped from 139 to 137 per ABI; none belong to ZsdVendorShot. The remainder is the previously documented Morpho/other boundary. All 118 inventoried stock files, 20 protected baseline files and 1130 source provenance entries match their recorded SHA-256.
