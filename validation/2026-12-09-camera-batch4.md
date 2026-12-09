# Camera source candidates, fourth group — 2026-12-09

Prepared libeffecthal.jpg, libcam.featureio.pipe.utility,
libcam.featureio.pipe.panorama and libcam.feature.ot for ARM32 and ARM64.
The final build after the pointer fix passed in 34 seconds. All eight artifacts
have exactly the stock exported symbol set, with no missing consumer imports,
unresolved strong imports or missing dependency libraries. Static inspection is
not runtime approval. There are now 30 unattempted inventory module names.

## Changes by commit

- 7461b3d: import nine source units and local headers, opt-in recipes, stock rollback copies.
- 3f6ead2: expose HAL3, SImager and feature declaration roots after missing headers.
- 0ad371c: select MT6797 DP and camera parameter interfaces.
- 4ce1cde: expose Xiaomi parameter and platform thread priority declarations.
- f50451e: pair the utility JPEG encoder with stock JpgEncPipe headers.
- b24b62a: retain 30 new actually used headers and remove external ALPS include roots.
- 858766d: fix native virtual-address narrowing inside utility HAL without changing public signatures.

## Build checks

Run camera/candidates/build-batch4.sh from the CM13 root in the existing
Java8/Python2 environment. Both ABIs use separate .nikel_candidate.so SONAMEs
under out-nikel-exif-candidate. They are opt-in and absent from production
PRODUCT_PACKAGES. Original ALPS notices and source hashes are retained in
camera/candidates/import.json; adaptations have separate hashes and explanations.
All 18 compiler dependency files were checked for absence of external ALPS paths.
The final recipe is self-contained within this checkout and existing CM13 headers.

Stock dependencies remain selected: camalgo, cameracustom, 3A, halsensor,
SensorListener, DP, JPEG encoder, IOPipe, EXIF and effect base. Other unvalidated
source candidates are not implicitly linked. Additional platform libraries in
DT_NEEDED are listed in the machine-readable results.

## Stock compatibility checks

| Candidate | ARM32 | ARM64 | Remaining review |
| --- | --- | --- | --- |
| libeffecthal.jpg | Exports and inspected virtual tables match | Exports match; two hidden destructor table signatures differ | Full hidden destructor/branch-target review; JPEG and thumbnail buffer behavior |
| libcam.featureio.pipe.utility | Exports and inspected virtual tables match | Exports and inspected virtual tables match | Legacy address contract, EXIF buffers and runtime utility paths |
| libcam.featureio.pipe.panorama | Exports and inspected virtual tables match | Exports and inspected virtual tables match | camalgo/3A structures and runtime panorama behavior |
| libcam.feature.ot | Exports and inspected virtual tables match | Exports and inspected virtual tables match | DP/OT private structures and runtime tracking |

The differing JPEG tables are Mhal_jpg and SDK_jpg, both 56 bytes in stock and
candidate ARM64. Differences are confined to their first two hidden slots;
remaining inspected slots match. Short instruction signatures include bytes after
a return and PC-relative branches, so neither difference nor equality alone proves
method equivalence. No speculative ABI stub was introduced. The checker also
cannot validate unknown dlsym callers or all private structure layouts.

## Utility address fix

ALPS BufInfo had a native-width virtual-address field but a 32-bit constructor
parameter. Two internal JPEG/YUV call sites also cast virtual addresses to
MUINT32. Both local header copies now accept MUINTPTR; those call sites retain
native-width virtual addresses. ARM32 width and exported HAL signatures stay
unchanged. Rebuilding and stock export/table checks passed for both ABIs.

The public createPanoJpegImg interface still takes 32-bit JPEG virtual/physical
address arguments, matching stock. Its ability to carry an arbitrary ARM64
allocation is NOT established; do not widen the public signature without updating
and validating its consumers. Buffer capacities/error paths and utility EXIF
string handling also remain runtime/source audit gates. No phone execution was
used to claim this fix is validated end-to-end.

## Preservation and rollback

All 20 protected vendor baseline hashes were checked unchanged, along with every
imported/adapted source hash. B6 tuning, sensor metadata providers, NVRAM/LSC,
3A and kernel OTP remain unchanged. No source algorithm or sensor default tuning
table was substituted. Interface headers include algorithm/OT tuning structures;
actual algorithm and customization implementations remain stock.

Original copies of all four stock libraries for both ABIs, SHA256 manifests,
build logs and candidates are private in workspace
camera-research/2026-12-09-camera-batch4/. The
[machine-readable report](2026-12-09-camera-batch4-results.json) records artifact
hashes, dependency closure, exports, consumers and virtual-table comparisons.
No phone access, installation, full ZIP build, runtime product selection change
or push was performed. Each candidate still requires an individual review and
controlled runtime test before promotion.
