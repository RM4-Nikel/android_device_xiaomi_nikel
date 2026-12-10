# Camadapter stock-contract adaptation — 2026-12-10

libcam.camadapter now builds from ALPS for ARM32/ARM64 against the existing
stock dependencies. The previous getDualPDAFSupported link failure is removed
without implementing a dummy capability method or replacing HwInfoHelper.
Build completed with exit code zero in 47 seconds. This is a build/contract
milestone; full stock ABI and phone compatibility are NOT cleared.

## Evidence and changes

ALPS HwInfoHelper::getDualPDAFSupported only queries the sensor when static
PDAF_Support equals 4 (DualPD raw mode). The separate getPDAFSupported path handles
normal raw PDAF type 1; these are not interchangeable capability checks.
The available S5K3L8 driver source reports type 1 with FPTPDAFSUPPORT enabled,
otherwise 0; that define is commented in the inspected kernel source. The
S5K5E8YX source inspected does not explicitly advertise DualPD. These are source
observations, not new runtime sensor measurements or an assertion about every
possible Nikel sensor variant. No phone query was run.

More decisive evidence comes from actual stock ELFs in both ABIs. Stock
ZsdShot::createPipeline goes directly from the legacy mode/default parameter setup
to LegacyPipelineBuilder::createInstance; it does not instantiate/update an
HwInfoHelper and query DualPD at this point. The candidate restores that same
stock path. It does not return false from a fake getDualPDAFSupported method or
substitute ordinary PDAF for DualPD. Sensor drivers, normal focus/PDAF operations,
B6 tuning and OTP code are unchanged.

The adaptation also exposed a public argument-layout mismatch. Stock
PipelineBuilderBase constructors copy exactly 24 bytes from ConfigParams:
ARM32 copies four words then two words; ARM64 copies two 64-bit words then one
64-bit word. The stock ZSD callsite initializes six 32-bit words, with burst
enabled at offset 12. Original ALPS ConfigParams contains 32 bytes, inserting
DualPD and eisMode fields before the remaining fields. Removing only the method
call would have left wrong offsets for the stock builder.

A camadapter-only header view restores these fields and offsets:

| Field | Offset |
| --- | --- |
| mode | 0 |
| enableEIS | 4 |
| enableLCS | 8 |
| enableBurstNum | 12 |
| optimizedCaptureFlow | 16 |
| disableFrontalBinning | 20 |

The view has compile-time size/offset assertions and was compiled for both ABIs.
It is scoped to camadapter and its 18 source archives (19 module definitions).
No other remaining candidate shares those archive definitions. The shared ALPS
header and the experimental LegacyPipeline implementation retain their original
view; production stock is never rebuilt. The new include is explicitly canonical
to avoid relying on the former header directory.

## Separate commits

- 8304170: add the stock six-word ConfigParams view and compile-time guards,
  scoped to camadapter's source closure.
- 0b5562b: restore the stock ZSD setup, removing the newer DualPD query/field.
- 7a193c4: resolve the isolated header's ILegacyPipeline include path.

Original source/adapted hashes are recorded separately in candidates/import.json.
No camera algorithm or calibration implementation was stubbed to make it link.

## Build and ABI checks

Use camera/candidates/build-camadapter.sh in the existing CM13 Java8/Python2
build environment. It builds two separate .nikel_candidate.so files in
out-nikel-exif-candidate. A successful direct build of this new member was run;
the broader linked-modules list now includes it for future combined checkpoints.

Both ELF classes/SONAMEs match their intended candidate ABIs. Required direct
vendor consumer imports and strong dependency imports resolve; no dependency
DSO is missing. Neither artifact imports getDualPDAFSupported. All 100 compiler
dependency files are local. The 26 that reference LegacyPipelineBuilder.h use
only the isolated compatibility header, with no original 32-byte view in those
translation units. Stock constructor/callsite and candidate callsite disassembly
are retained privately for review.

## Remaining stock differences — no installation approval

| ABI | Missing stock exports | Extra exports | Stock tables absent | Present-table size mismatch |
| --- | --- | --- | --- | --- |
| lib | 283 | 35 | 8 | 0 |
| lib64 | 236 | 5 | 7 | 0 |

These differences are separate from the fixed DualPD/ConfigParams blocker.
Notable stock-only interfaces include CamAdapter::takePicture(int), its stock
notification signature, the extended createShotInstance factory, MfllShot and
Morpho/HDR helpers such as HDR_Function/PhotoSolid_Function. Some omitted symbols
are templates or logging objects; others are functional OEM entry points.
The current recipe has MFB disabled for camadapter, so missing MFLL features
also need source/flag/contract review. Missing implementation is not repaired
with fabricated compatibility exports.

Remaining common table sizes match, but some ARM32 named slot labels differ;
compiler-folded aliases can affect those labels and require target disassembly.
ARM64 has further hidden-method instruction differences. The table reader's
short signatures, NULL or UNRESOLVED labels are not full implementation checks.
Direct DT_NEEDED analysis does not cover unknown dlsym users or virtual calls
made through an opaque stock interface. OEM shot and 3A notification contracts
must be reconciled before an ordinary camera test or installation is appropriate.

## Preservation and rollback

All 118 stock camera inventory hashes, 20 protected baseline hashes and imported
source/adaptation hashes were checked. Original camadapter DSOs for both ABIs
were copied to private rollback files with the stock hashes. B6 tuning, selected
metadata providers, NVRAM/LSC and kernel OTP remain untouched. Neither a full ZIP
nor a boot image was built; no phone access, installation or push occurred.

[Machine-readable results](2026-12-10-camadapter-stock-contract-results.json)
contain final artifact hashes, complete export/table differences and contract
checks. Private evidence and rollback files are in workspace
camera-research/2026-12-10-camadapter/. Current overall preparation is 15 linked
dual-ABI candidates among the former 21 remaining recipe names, four link-blocked
attempts and two protected customization holds. Linking is not runtime approval.
