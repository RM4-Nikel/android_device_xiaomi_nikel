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

## Further unlocked-preview ABI failures

After callback registration was corrected, preview reached stock AfAlgo::initAF
but its output reference was null. ARM32 disassembly places the result reference
at entry SP + 328448 and the split input begins at entry SP - 8, proving a 328456
byte input aggregate. ALPS added a final sensor-temperature word and rounded the
aggregate to 328464, shifting the following reference by eight bytes. A scoped
AF header removes that unsupported tail. ARM64 keeps 328464-byte alignment and
passes the large aggregate by pointer. Final debug definitions and compile-time
checks verify the separate sizes. This fixes the observed initAF fault; the next
actual attempt reaches AE initialization.

AE then crashed on the EV-table pointer. Stock getAEParam copies a 176-byte
configuration prefix, whereas ALPS described 172 bytes; the stock complete ARM
parameter copy is 1888 bytes. The metering region contains six stock words rather
than five named ALPS words. Because private names remain unverified and the source
manager does not inspect them, the scoped header preserves that region as six
opaque words. No tuning values are generated or changed. Static checks enforce
prefix size, BV/capture tail offsets and EV pointer offsets 288/304. An isolated
native probe reads the real stock main/sub/main-second providers in both ABIs;
all six tests return valid EV tables beginning 1024, 1097, 1176.

The first build after adding the AE override did not rebuild existing objects:
the override was not in their old compiler dependency files. A repeated capture
therefore still entered the old AE code. The recipe now lists every scoped
compatibility header as an additional dependency, forcing coherent rebuilding.
The dependency checker verifies AF manager, AE manager and adapter .P files for
both ABIs. Do not claim an installed correction until this check and the final
build pass. Camera runtime remains failed/pending further correction at this stage.

## Statistic queues and ISP dispatch during black preview

After the full ABI-header rebuild, an unlocked Camera client stays active without
new native crashes, but AFO repeatedly dequeues empty vectors. The newly imported
next-stack IHalCamIO.h still contained ALPS mShutterTimeNs, unlike the already
corrected source ImageIO/P1 group. It now uses the same stock cookie-plus-vector
layout with compile-time offsets/size checks. Both ABIs build; six next-stack
modules were staged together, all twelve files passed isolated loading and hashes.
The dependency audit checks all actual IHalCamIO.h variants used by source 3A.
The repeated empty queue storm no longer appears in the next sample. The user
reports working camera switching but black preview; a live client is not an image
quality or saved-capture pass.

The resulting trace contains repeated stock ISP ISO_MAPPING_ERROR. The ALPS
IspTuningCustom interface adds a virtual RGB2WMatrix operation that the Nikel
stock table does not have. It shifts later refinement and ISO mapping dispatch
by one slot: source value-to-index invokes stock index-to-value with a real ISO
value as an index. A scoped header keeps the unused RGBW helper out of virtual
dispatch. All 55 slots and named entries from slot 6 onwards match the actual
stock customization tables in ARM and ARM64; value-to-index is slot 47. No B6
customization values or original DSO bytes are changed. Both ABI rebuild and
unlocked preview verification remain required before marking this final correction
successful. The source does not implement a new RGBW helper.

## Photo capture: SWNR included the old ISP dispatch view

With preview restored, the user triggered a photo and mediaserver crashed in
stock evaluate_ANR_TBL_CT_index from SwNRParam::update. The intended operation
was ISO lower-index lookup; its scalar ISO value was interpreted as a RAWIspCamInfo
pointer. capturenr.cpp used the qualified isp_tuning/isp_tuning_custom.h include,
which bypassed the scoped unqualified header used by preview. The actual compiler
dependency files identify this as the only source 3A unit still using solely the
old customization declaration. The capture unit now includes the same corrected
header as preview; both ABI dependency checks cover that path explicitly. This
retains real stock SWNR/tuning, rather than disabling noise reduction or faking a
successful shot. Capture retest remains required after the dual-ABI rebuild.

## Latest verified capture after the corrections

Both ABI dependency audits pass for the corrected preview and capture includes.
Both source 3A variants build, pass isolated loading and were installed with
transport hashes checked. The user confirms restored preview after the ISP fix.
A subsequent photograph exposed the qualified-include SWNR defect described
above, now corrected in 5138689. An authorized ordinary-app shutter event after
that correction saved a 1,133,064-byte JPEG at 1920x2560 with 18 top-level EXIF
entries. The file was pulled, transport SHA-1 matched and Pillow decoded the full
image. Its SHA-256 is in the results manifest; the image itself remains private
outside Git. mediaserver retained PID 6558 through the capture and no new native
crash appeared in that sample. This is one capture validation, not proof of both
cameras, video, image quality or advanced HDR/HHT/MFLL. The user has been asked to
retest both cameras, Gallery enlargement and video playback with sound.

All seven corrections are separate commits. No protected customization/metadata
blob, Boot, kernel OTP, recovery or user data was replaced. Known good original
rollback and successive failing candidates remain local for comparison. No push
or ZIP build was performed.

## Final normal-camera group result

The user confirms both cameras work: photographs save and open/enlarge in Gallery,
short videos save and play with sound. Final logs through 22:47 phone time contain
no fresh native/Java fatal error, ISO_MAPPING_ERROR or continuous empty-statistic
queue signature after the last correction. mediaserver stays PID 6558 from before
the controlled JPEG through the user test. All twelve preserved stock ABI files
still match the actual pre-trial backup. SELinux remains Enforcing and /system is
read-only. The working installed hash manifest is saved locally as
working-source-stack.json alongside the original rollback.

Six remaining camera error-level lines are retained in the final bounded sample:
DisplayClient enqueue No such device, AAO/AFO zero-vector dequeue, PD free,
missing MMSDK and an abandoned UI buffer. They cluster at 22:46:35 with app onPause,
stopPreview, NormalPipe stop, VF_EN=0 and already-stopped statistic pipes. These
are shutdown diagnostics, not silently suppressed or presented as an active
preview failure. They are distinct from the corrected continuous queue storm.

The session logger was stopped by matching its exact command line. Its complete
263 MB log remains on the phone; USB disappeared before the optional full-file
copy. Final bounded logs, crash buffers, device state, capture verification and
per-correction snapshots are already saved locally. Raw images/logs are not in Git.
HDR/HHT/MFLL, native ARM64 capture and untested OEM features remain pending; this
normal-use group pass does not mark every source code path compatible.

Advanced-mode follow-up: [explicit HDR/HHT/MFLL device failures and restored normal control](2026-12-10-camera-modes.md). This supersedes only the earlier advanced-mode pending status; the normal-camera pass remains valid.
