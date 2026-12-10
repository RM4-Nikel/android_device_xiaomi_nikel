# All remaining camera source candidates — 2026-12-10

Follow-up: [camadapter contract adaptation](2026-12-10-camadapter-stock-contract.md)
now builds that module for both ABIs, changing current totals to 15 linked,
four link-blocked and two held. The original 14-module audit snapshot below is
retained; the follow-up records its remaining OEM ABI gaps and no-install status.

Indexed all 59 camera-prefixed stock module names for ARM32/ARM64 (118 ELF files).
This completes coverage of the existing 54-module recipe inventory plus five
explicit stock/OEM/algorithm boundaries. It does not mean all binaries have source
replacements or that the camera stack has been converted to source.

All 21 previously unattempted recipe names now have a reviewed preparation result:
14 libraries build for both ABIs, five fail against actual stock interfaces, and
two are held at customization boundaries. None is selected or installed.
270 available implementation files were retained; 227 units in the enabled set
were compiled for both ABIs, including 41 nested source archives. No generated
B6 feature/tuning/metadata table was built.

## Build verification

`camera/candidates/build-remaining.sh` attempts all 19 permitted candidates with
make -k; nonzero completion is expected because five have explicit unresolved
stock interfaces. It does not silently omit errors. `build-remaining-linked.sh`
rebuilds the 14 linked candidates listed in remaining/linked-modules.txt and
passed with exit code zero after the final VHDR/MFLL corrections (1 minute 16 seconds).
Both scripts use the existing CM13 Java8/Python2 environment, GCC4.9 and isolated
out-nikel-exif-candidate. Install messages refer to host output directories.
All library names/SONAMEs carry .nikel_candidate; production packages are unchanged.

The source selection is MT6797 ISP4 middleware v1.4, HDR 2.2, no stereo/CrossMount,
with existing stock shared dependencies. It is a reviewed build context, not proof
of every stock project flag. Source dependency archives are compiled from their
real units; they are not replaced with empty/success stubs. libimageio itself is
a zero-source dependency container in the original recipe, retaining that role.

The first dependency audit found that changes to nested modules.mk did not
invalidate some objects in this old make setup. Explicit additional dependencies
were added and a full 452-object recompilation performed. The added MfllNode unit
brings the final count to 454 architecture-specific dependency files, all checked
for absence of external ALPS paths. No final outcome relies on the earlier cache.
The actual used header closure is retained locally; unrelated tuning generators
were never executed. The final selected set remains reproducible without the
external ALPS checkout.

## Corrections by separate commits

- 000a82f: resolve and import all remaining recipe plans and stock rollback inventory.
- eb06df9: fix the malformed imageio source continuation, retaining crz_drv.cpp.
- 1fde03f: expose original MTK userspace/kernel and ISP declarations.
- 65ff5dd: select LegacyPipeline's own MyUtils metadata helper for MFC.
- 6c168d2: extend coverage to all stock camera library names and protected OEM boundaries.
- 0558b83: pair real ARM32/ARM64 cache UAPI declarations with the proper ABI.
- c9015f2: select CamClient buffer helpers explicitly and retain the real namespace.
  This supersedes the premature namespace-only change in 14ca42c.
- 7cc4cd1: preserve quoted character-valued recipe flags rather than splitting them.
- e9c8e17: retain the actual remaining-library header closure.
- 8e12d0b: separate a successful build checkpoint from the full incompatible-attempt harness.
- 32d8b39: make objects depend explicitly on their nested recipe.
- 94f901e: enable actual VHDR; the disabled feature variant failed stock factory imports.
- 5e2eb62: include MfllNode and the stock libmfllcore dependency required by stock consumers.
- 0dce2f9, ffcdb29: retain real 3A/VHDR/MFLL declarations and close the new header dependency set.

No B6 tuning algorithm was replaced to make a missing method link. No host
installation, phone execution, full ZIP build or push was performed.

## Final stock ABI checks

All 28 final ELF artifacts were checked against their current SHA256, ELF class,
separate SONAME, direct vendor consumers and strong dependency imports. All required
consumer imports and strong imports resolve, with no missing dependency DSOs.
The earlier missing VHDR factory and four MFLL imports were fixed by selecting the
actual implementations, not by supplying dummy exports.

This is only the first gate: named/hidden virtual methods, export sets, private
structures, ioctl protocols and dynamic lookups can still differ. The statuses
below intentionally distinguish these cases. Named slot labels can include
compiler-folded aliases, so label differences require disassembly review; table
size changes are a direct layout incompatibility. Equality of NULL/UNRESOLVED or
short hidden instruction signatures does not prove full callable equivalence.
Direct DT_NEEDED analysis does not cover unknown dlsym/OEM callers.

| Module | ARM32 | ARM64 |
| --- | --- | --- |
| `libcam.client` | stock export review | stock export review |
| `libcam.iopipe` | named slot review | hidden method review |
| `libcam.utils` | static match pending runtime | static match pending runtime |
| `libcam.vhdr` | static match pending runtime | hidden method review |
| `libcam3_hwnode` | layout incompatible | layout incompatible |
| `libcam3_hwpipeline` | static match pending runtime | hidden method review |
| `libcamdrv_isp` | static match pending runtime | hidden method review |
| `libcamdrv_tuning_mgr` | static match pending runtime | hidden method review |
| `libcamdrv_twin` | logging export review | logging export review |
| `libeffecthal.cfb` | static match pending runtime | hidden method review |
| `libfeature.face` | static match pending runtime | hidden method review |
| `libhdrproc` | static match pending runtime | static match pending runtime |
| `libimageio` | static match pending runtime | static match pending runtime |
| `libimageio_plat_drv` | named slot review | hidden method review |

Notable findings:

- libcam3_hwnode still has eight stock table-size mismatches in each ABI after
  enabling MFLL. It must remain unselected. The 69 omitted stock exports per ABI
  are logging records, but the table layout differences are a separate problem.
- libcam.client omits stock HDR/display helper exports including hdrChecker,
  HDRChecker_Function, __stricmp, get_image_size and set_image_info. No matching
  implementation was found in the inspected ALPS middleware. Direct consumers
  checked do not import them; dynamic/OEM use is not cleared.
- IOPipe/ImageIO have some differing named slot labels, plus hidden instruction
  differences; aliases and actual targets require inspection before promotion.
- Driver libraries also require explicit ioctl, register, structure and buffer
  lifetime checks. Linking successfully cannot validate those contracts.
- Even static-match modules require individual runtime tests before replacement.

## Five source attempts that do not link against stock

All implementation units were prepared and compilation was attempted for both
ABIs. The following actual stock dependency contracts prevent a canonical drop-in
candidate; no compatible behavior is invented to bypass them.

| Module | Stock boundary |
| --- | --- |
| `libcam.camadapter` | getDualPDAFSupported is absent from stock libcam_hwutils; newer ALPS ZsdShot requires it. |
| `libcam.camshot` | Newer DispatcherBase/onEarlyCallback/VTT contract is absent from stock pipeline. |
| `libcam.jni.lomohaljni` | IspTuningCustom::RGB2WMatrix is absent from protected stock customization; no replacement tuning library or stub supplied. |
| `libcam.legacypipeline` | PipelineContext::setDataCallback is absent from stock libcam3_pipeline. |
| `libimageio_plat_pipe` | CamPathPass1::updateFrameTime is absent from stock libimageio_plat_drv; coupled driver API differs. |

These are not failures to find a compiler or an excuse to install a mismatched
batch. They identify concrete per-library API adaptation work. Source-pair
replacement might resolve some names, but would require separate compatibility
and rollback validation; it is not enabled automatically.

## Protected and binary-only components

libcam.paramsmgr is held because its customization unit requires generated
custgen.config.ftbl.h tables. Those generic ALPS tables are not regenerated over
working B6 behavior. The streaming feature pipe is held at libcameracustom.camera;
its customization contract must first be isolated against stock without rebuilding
protected sensor/tuning data.

The five inventory names without an ordinary mtkcam source recipe stay stock:
libcam.client.facebeauty, libcam.cpuperf and libcam.watermark have no exact
matching LOCAL_MODULE recipe in the inspected ALPS vendor tree; libcamalgo's
vendor/nb recipe is BUILD_PREBUILT for both ABIs; libcameracustom has a source
recipe but is deliberately preserved for B6 tuning/defaults. This is a bounded
source search, not a claim that no implementation can exist in another project.
The four previously protected 3A/NVRAM/LSC/metadata-provider boundaries also remain.

## Preservation and reports

All 118 stock inventory hashes and all 20 protected baseline hashes were checked
unchanged. All 42 original/backup files for this group and every source/adaptation
hash match. B6 tuning, selected metadata providers, NVRAM/LSC and kernel OTP were
not changed. Source tuning drivers expose programming APIs, so this preservation
check does not imply every experimental implementation is globally read-only.
No candidate was executed on the phone.

[Detailed results](2026-12-10-camera-remaining-results.json) contain final artifact
hashes, build outcomes, exports, dependencies, consumers and differing table slots.
The full raw ABI comparison, failed link logs, source selection, rollback copies
and artifacts are private in workspace camera-research/2026-12-10-camera-remaining/.
Before-feature-fix binaries and comparisons are retained there separately and are
not the final reviewed artifacts. camera/stock-blob-inventory.json covers all stock
files; camera/porting-status.json gives the current state for all 59 names.
None is automatically promoted by clearing the old not_attempted label.
