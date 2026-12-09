# Camera library preparation, first group — 2026-12-09

This is the first stage of the requested broader migration, not completion of
all camera libraries. The inventory records 54 stock module names/72 ALPS recipe
matches. Four existing source ports/selections are recorded, four new candidates
were built, four B6/3A/NVRAM interfaces are held for boundary audits, and 42 names
remain unattempted. Recipe matches include alternatives for other platforms.

## Build and separate corrections

- 31dd61a: full recipe inventory and first source group.
- a690e9d: opt-in IMEM, EXIF-v3, SensorListener and metadata modules, both ABIs.
- d9c32da: bridge original m4u_lib.h include to the existing MT6797 v2 API.
- bb2b9b6: existing MT6797 driver logging header exposed to candidates.
- e70b6ba: missing MTKCAM_LOGENABLE_DEFAULT supplied for IMEM.
- 10c35d1: actual external header closure retained; absolute ALPS roots removed.
- 4c27e51: record/reject initial metadata ABI mismatch instead of installing it.
- 10dd37f: stock unsigned-64 metadata operations and type numbering restored locally.
- 2ca4f51: candidate-local metadata declarations take precedence over unchanged
  headers used by the working sensor controller.

Final make completed successfully in 35 seconds with all eight ABI outputs.
All modules have separate .nikel_candidate SONAMEs, use an isolated output and
are absent from runtime PRODUCT_PACKAGES. No new library, ZIP or Boot was
installed; no phone connection or push was performed for this work.

## Compatibility result

All eight outputs resolve required direct vendor consumer imports and strong
imports against the existing ROM dependency closure. No dependency library is
missing. IMEM resolved virtual tables match exactly in both ABIs.
EXIF-v3 and SensorListener ARM32 tables match. ARM64 has hidden destructor
instruction-signature differences that are not yet cleared; initial differing
instructions are PC-relative, so these are not proven ABI defects either.

The original metadata candidate lacked stock MUINT64 push_back/itemAt imports
and three virtual slots, shifting later methods. Disassembly showed stock
MUINT64 type 4, double type 5, and the expected storage/order. Local copies of
IMetadata declarations and type definitions were adapted; shared HAL headers
and B6 providers were not changed. Storage/copy/access, diagnostic text handling
and Android conversion dispatch were extended. The signed Android type-64 path
and shifted double/rational numbering are handled explicitly. Missing imports
are now zero; IEntry and its Implementor tables match both stock ABIs. Remaining
ARM64 hidden tagset destructor signatures and actual tag/type maps need review.
No runtime or host roundtrip validation of this metadata extension is claimed.

ABI results JSON is adjacent. These static checks are not a declaration that all
four libraries are safe for runtime selection; promotion remains per-library.
Known IMEM stock failure-path issues remain as documented in its earlier audit.

## Preserved state and remaining work

All 20 original vendor camera baseline libraries retain their hashes. Original
versions of all four new libraries, both ABIs, were copied privately for rollback.
Source provenance and adapted hashes were checked. Current halsensor/EXIF,
B6 tuning, static sensor metadata, 3A, NVRAM and kernel OTP remain untouched.

Next implementation layers: resolve each unattempted recipe's active MT6797
source/static-library closure, then transport/utils, ISP/imageio, pipeline/device,
features and finally audited 3A/custom boundaries. Closed algorithm dependencies
may remain stock; recipe presence does not mean their implementations are open.
Do not replace libcameracustom or the B6 metadata provider with generic defaults.

Private evidence is under workspace camera-research/2026-12-09-camera-batch1/:
logs build through build-6, pre-fix/final ABI JSON, metadata disassembly, artifacts,
rollback and preservation.json. Original source/SDK bytes and adaptation hashes
are tracked by camera/candidates/import.json.
