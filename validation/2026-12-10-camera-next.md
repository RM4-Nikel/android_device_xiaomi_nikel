# Coherent camera source stack: 3A, NVRAM, parameters and streaming

2026-12-10. This follows the working 47-library normal-camera trial. Six additional
source candidates build for ARM32 and ARM64 in the isolated candidate output:

| Module | Implementation and retained boundary |
| --- | --- |
| libcam.hal3a.v3.lsctbl | ALPS LSC table implementation; B6 shading data unchanged |
| libcam.hal3a.v3.nvram | ALPS NVRAM buffer/driver; stock B6 default/customization functions |
| libcam.hal3a.v3 | ALPS real 3A control; unchanged proprietary algorithm DSOs |
| libcam.paramsmgr | ALPS parameter manager; pinned stock B6 feature-table provider |
| libmtkcam.featurepipe.streaming | ALPS streaming/core/3DNR; stock get_3dnr customization |
| libcam.cpuperf | Reconstructed stock wrapper around existing HDR affinity backend |

## Unified build and contracts

From the prepared CM13 root with Java 8:

```sh
JAVA_HOME=/usr/lib/jvm/java-8-openjdk-amd64 bash device/xiaomi/nikel/camera/candidates/build-complete.sh
```

This is a host-only opt-in build, not a PRODUCT_PACKAGES switch or phone installer.
It builds the next six and previous candidates, enabling MFLL, Morpho HDR/HHT and
`NIKEL_CAMERA_SOURCE_3A=true`. The last flag selects the full ALPS capture payload
only when the producer is source 3A. The default stock-3A trial still uses the safe
four-byte capture type; never install the full-payload P1 consumer with stock 3A.
The public QBufInfo layout remains stock cookie plus vector, without the ALPS
shutter extension. Long-exposure timeout behavior remains to be tested.

The coherent proposed set is 53 source library names / 106 ABI files, plus two
`libcam.b6params.so` provider files. The latter is the original stock parameter
blob with only a shorter SONAME and DT_SYMBOLIC added in unused dynamic space.
The preparation script rejects unexpected input hashes and verifies changed-byte
ranges. All 38 stock B6 feature query exports forward to this provider. No generic
feature table is substituted. The original vendor blobs remain unmodified.

All six pass required consumer/strong import resolution in both ABIs. LSC and
CpuPerf public tables match; IHal3A and Hal3AAdapter3 now match stock public slot
order and size including HHT. Private 3A/streaming implementation tables still
have differences; source-owned class layout changes are not universal stock ABI
compatibility. The full proposed group has no unresolved strong imports and
passes isolated on-device dlopen tests in both ABIs.

## 3A and capture modes

The stock one-argument PD factory is used. Stock customization does not export
`cust_getFlashMaxIDuty`; the unsupported factory flash-calibration call returns
-38 before changing hardware/calibration state. Normal flash is not disabled.
Camera-calibration loading delegates to unchanged stock customization; kernel OTP
is unchanged. This does not replace the closed algorithm libraries.

The missing stock HHT public query was recovered from both stock implementations.
Source AE state tracks brightness changes and the seven/eighth stable update
transition; anti-motion and packed signed-BV behavior have host ASan/UBSan tests.
Real Raw/SMVR flows forward the query, with the default dummy flow returning zero
as stock does. OEM automatic HHT scene callback event 8 is not yet reconstructed.
MFLL and Morpho capture/callback/conversion/factory host tests pass (11 suites),
but real HDR/HHT/MFLL image capture and quality are still unverified.

## First coherent device failure and correction

The initial common installation booted Android but mediaserver crashed during
camera capability discovery. The backtrace entered lib3a AfAlgo::SetCalibResult
from source SyncAFWriteDatabase, which intended to read getPosRecBuf. The ALPS
interface inserted targetAssistMove and had a different stereo tail, so dispatch
reached the wrong slot with a large-result calling convention. The scoped source
interface now matches all 37 inspected stock public AF slots in both ABIs.
getPosRecBuf is slot 33. A stock-derived interface checker passes; both ABIs
rebuild and pass isolated loading. Unsupported ALPS stereo aggregate operations
and targetAssistMove emit explicit diagnostics instead of calling unknown slots.
This does not claim stereo calibration compatibility. The Nikel lens/defaults
and OTP remain stock. After the corrected dual-ABI installation, Android boot completes, mediaserver
remains at its original boot PID 356, two camera devices enumerate, SELinux is
Enforcing and /system is read-only. No fresh fatal log or tombstone appears in
that postboot sample. Ordinary-camera recording is active; user image checks
and advanced captures remain pending.

## NVRAM correctness and preservation

Enabling NVRAM_SUPPORT is essential: without it the imported source silently
skips I/O and stock defaults while reporting success. Stock disassembly contains
the enabled path. The source now enables it, fixes assignment instead of equality
in sensor filename selection, propagates missing/short read and failed write
errors, and checks close results. Extracted actual-helper ASan/UBSan tests cover
main/sub/main-second names, round trips, absent/short files and directory rejection
(LSan disabled for the host execution environment).

The twelve NVRAM structure sizes match the stock size table. This is necessary
but not proof of every field offset. Existing camera files live in /nvcfg/camera,
not the initially inspected /nvdata camera-name search. Both actual files and all
118 current inventory library files were saved before this trial. No calibration
values or device identifiers are included in Git.

## Boundaries and runtime status

Preserved stock: libcameracustom (B6 tuning), libcam.metadataprovider (B6 static
metadata), libcamalgo, libcam.client.facebeauty, libcam.watermark and
libcam.hal3a.v3.dng. The three algorithm/feature modules lack complete usable
source here. DNG builds both ABIs and getOB matches stock code exactly; remaining
noise/color/shading field access review is open, so its candidate is not installed.
There are no fabricated algorithm-success stubs.

The new coherent set has passed build, host contract and isolated loader checks.
Phone installation and ordinary-camera/advanced-mode results are tracked in the
[results manifest](2026-12-10-camera-next-results.json). Do not interpret pending
runtime checks as passed. Boot/recovery, kernel OTP and user data are unchanged.
Raw logs, images and rollback remain local in phone-tests/complete-camera-20261210T193802Z.
No ZIP build or GitHub push is part of this change.

## Ordinary-camera launch failure: callback registration

The first unlocked preview attempt crashed mediaserver in
Hal3AAdapter3::attachCb from the DefaultAdapter constructor. The latter correctly
registers stock OT event 5, but the source callback set array had only five
elements (0..4). Its unchecked index read memory beyond the array. This is a
separate failure from the earlier AF algorithm dispatch correction.

Commit faf5e03 reserves stock callback IDs through 8 in the scoped source 3A
interface, with 6/7 kept explicitly reserved. attachCb/detachCb reject out-of-range
IDs and null receivers before indexing. Extracted actual registration bodies pass
host ASan/UBSan for IDs 0..8, invalid -1/9/80 and null receivers. Both ABI candidates
build and pass isolated loading. Corrected libcam.hal3a.v3 files were installed
and hashes verified; media was restarted without changing Boot or user data.

This fixes storage/registration; it does not invent missing OEM event producers
or claim OT/HHT automatic event delivery. The attempted post-fix Camera launch was
paused by the PIN/keyguard, so lack of a new crash in that sample is not a preview
pass. An unlocked ordinary-camera retest is requested. Raw failure/corrected logs
and prior 3A candidate copies remain in the local phone-test session.
