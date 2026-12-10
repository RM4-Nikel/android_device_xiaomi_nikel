# Camera source candidates and staged promotion

Current follow-up: [coherent 53-library candidate, 3A and HDR/HHT/MFLL](../../validation/2026-12-10-camera-next.md). Both ABIs build; advanced-mode hardware validation remains pending. Historical stages below retain their original validation limits.


The requested full camera migration is tracked in
[`../porting-status.json`](../porting-status.json). The inventory finds 54 stock
module names in 72 literal ALPS mtkcam recipes; this is not 54 verified MT6797
ports. Alternate platform recipes, conditional sources and proprietary algorithm
dependencies must be resolved per module. Thirty-eight module names have not yet
been attempted; four B6/3A/NVRAM boundaries require separate audits.

## First group

All four separately named libraries build for ARM32/ARM64:

- libcamdrv_imem.nikel_candidate: required imports and resolved virtual tables match.
- libcam.exif.v3.nikel_candidate: imports match; ARM64 hidden ExifIdMap destructor
  instruction signatures differ and require full relocation-aware review.
- libcam.utils.sensorlistener.nikel_candidate: imports match; ARM64 hidden thread
  destructor instruction signatures require review.
- libcam.metadata.nikel_candidate: missing unsigned-64 ABI was fixed in local
  headers/source, including stock type numbering and conversion dispatch.
  Required imports and IEntry/Implementor tables now match. Default tag tables,
  hidden tagset destructors, serialization roundtrips and runtime still need checks.

No new candidate is installed or selected in PRODUCT_PACKAGES. All normal source
and provider selections remain unchanged. Source metadata transport must not be
confused with permission to replace B6 static factories/tuning or generic NVRAM.

From prepared CM13 root with Java 8/Python 2 wrapper:

```sh
bash device/xiaomi/nikel/camera/candidates/build-batch1.sh
python3 device/xiaomi/nikel/camera/candidates/check-abi.py "$PWD" /tmp/nikel-batch1-check
```

OUT_DIR remains the isolated out-nikel-exif-candidate. Install messages refer to
host output directories. Candidate SONAMEs intentionally differ from production;
prepare and verify a canonical-SONAME variant before a controlled runtime test.
The checker rejects missing strong imports/dependencies. Hidden instruction
signature differences are reported, not silently declared compatible: PC-relative
address changes can cause such differences, but size/exports alone cannot clear them.

Before promotion: retain exact current library and Boot rollback; test ONE library,
check logs, both cameras, photos/video/EXIF and relevant buffer/sensor behavior;
fix failures separately or restore the known good file. Do not install the batch.
The first runtime queue entry is IMEM after its known fault-path audit and an
explicit controlled test. No implicit phone root/security change is permitted.

Original notices and provenance hashes are retained in import.json. Entries with
adapted_sha256 record Nikel-specific changes separately from original ALPS bytes.
Private artifacts, original rollback and logs are under workspace
camera-research/2026-12-09-camera-batch1/. See the
[batch report](../../validation/2026-12-09-camera-batch1.md).

## Second group

`build-batch2.sh` builds libmtkcamera_client, libcam_utils, libcam1_utils and
libcam.feature_utils for both ABIs, all with separate candidate names. Required
consumer imports/dependencies now resolve. The client restores all 13 stock
Xiaomi keys; all 279 parameter strings match both stock ABIs. libcam_utils ARM64
hidden methods still require review; feature_utils differs in two unused logging
record exports. None are selected or installed. See the
[second-group report](../../validation/2026-12-09-camera-batch2.md).

## Third group

`build-batch3.sh` builds libcam_hwutils, libcam.hal3a.v3.dng,
libeffecthal.base and libfeatureio.featurefactory for both ABIs. All stock exports
are retained and required imports/dependencies resolve. Hidden methods in hwutils
and featurefactory still need review; DNG needs a B6 NVRAM/LSC layout audit.
No production replacement is enabled. There are now 34 unattempted inventory
module names. See the [third-group report](../../validation/2026-12-09-camera-batch3.md).

## Fourth group

`build-batch4.sh` builds libeffecthal.jpg, libcam.featureio.pipe.utility,
libcam.featureio.pipe.panorama and libcam.feature.ot for ARM32/ARM64. All eight
export sets match stock exactly and required imports/dependencies resolve.
JPEG ARM64 hidden destructors remain under review. Utility's internal VA narrowing
is fixed, but its public 32-bit JPEG address contract still needs review. No
production replacement is selected; 30 inventory module names remain unattempted.
See the [fourth-group report](../../validation/2026-12-09-camera-batch4.md).

## Fifth group

`build-batch5.sh` builds libfeature_eis, libfeature_cfb and libfeature_vfb for
ARM32/ARM64. All six export sets match stock exactly; required imports and
dependencies resolve. EIS GIS calibration writeback is disabled in the candidate;
stock reads remain. ARM64 hidden EIS/VFB methods and calibration/algorithm layouts
need review before runtime use. No production replacement is selected. There are
27 unattempted inventory module names. See the
[fifth-group report](../../validation/2026-12-10-camera-batch5.md).

## Sixth group

`build-batch6.sh` builds libcam3_utils, libcam3_app and libcam3_pipeline for
ARM32/ARM64. Required imports/dependencies resolve. The stock pipeline callback
interface is restored in batch6-local headers; compared critical tables match
exactly. Utils/app exports match stock; pipeline differs only in 28 unused stock
logging objects per ABI. Hidden methods, buffer/fence lifetimes and runtime still
require review. 24 inventory module names remain unattempted. See the
[sixth-group report](../../validation/2026-12-10-camera-batch6.md).

## Seventh group

`build-batch7.sh` builds libcam.device1, libcam.device3 and libcam_platform for
ARM32/ARM64, including their common static source units. Exact exports, required
imports/dependencies, inspected table sizes/named slots and factory names match
stock. Hidden methods and device/session lifetimes still require review. No
production replacement is selected; 21 inventory names remain unattempted. See
the [seventh-group report](../../validation/2026-12-10-camera-batch7.md).

## Complete remaining-library preparation

The [full camera audit](../../validation/2026-12-10-camera-remaining.md) covers
all 59 stock camera module names. Of the 21 previously unattempted names, 14 now
build for both ABIs, five are blocked by stock API differences and two are held
at customization boundaries. VHDR and MFLL are enabled where stock imports
require them. All 28 final artifacts resolve required imports, but layout/export,
hidden-method, ioctl and runtime gates remain. No production replacement or phone
installation is enabled. Earlier dated group counts describe their historical state.

Use `build-remaining-linked.sh` for the 14-module successful checkpoint.
`build-remaining.sh` intentionally includes the five failing stock-API attempts
and returns nonzero. Both require the usual existing CM13 environment and keep
output isolated. See remaining/resolved-recipes.json for source selection/corrections.

## Camadapter stock-contract follow-up

`build-camadapter.sh` now builds both ABIs after restoring stock ZSD setup and
the six-word/24-byte ConfigParams contract in a camadapter-only view. No dummy
DualPD method or source tuning replacement was added. Required imports resolve,
but OEM shot/notification/MFLL/Morpho/HDR exports and table coverage remain
incomplete; keep the production blob. The linked list now has 15 modules; this
new member was built directly, not tested on a phone. See the
[contract report](../../validation/2026-12-10-camadapter-stock-contract.md).

Camadapter now preserves the stock OT byte-sized data callback. Both ABIs build and host buffer checks pass with ASan/UBSan. OEM takePicture/3A/Morpho coverage remains incomplete; keep the production blob. [OEM callback report](../../validation/2026-12-10-camadapter-oem.md).

Camadapter now implements the stock IHal3ACb receiver and forwards the 12-byte OT packet. Both ABIs build and extracted-source ASan/UBSan checks pass. Callback registration and full OEM compatibility remain unverified. [3A follow-up](../../validation/2026-12-10-camadapter-3a.md).

Camadapter now pairs stock constructor 3A subscription with destructor detach/release. Both ABIs build; lifecycle and OT host tests pass ASan/UBSan. This supersedes the prior unverified-registration boundary; full OEM/runtime compatibility remains unproven. [Lifetime report](../../validation/2026-12-10-camadapter-3a-lifetime.md).

Camadapter now builds both ABIs with real ALPS MfllShot/MfllShotEng and stock libmfllcore. OEM takePicture(int), the five-argument factory, IShotCallback slots and stock ShotParam (76/104 bytes) are restored. MFLL table fingerprints match stock in both ABIs. Morpho HDR/HHT wrappers remain unavailable; unsupported HDR fails explicitly. No phone installation/runtime approval. [OEM/MFLL report](../../validation/2026-12-10-camadapter-oem-mfll.md).

ZsdVendorShot now restores stock exposure-delay ordering, output request selection and HDR preview submissions, with both stock method signatures. Both ABIs build; all stock class exports are present and table fingerprints match. Extracted-source ASan/UBSan checks pass; no phone installation/runtime approval. Morpho remains incomplete. [ZSD vendor report](../../validation/2026-12-10-zsdvendor.md).

Standalone reconstructed Morpho HDR/HHT algorithm wrappers now build for ARM/ARM64 against unchanged stock DSOs. Dependency checks and actual-source mocked ASan/UBSan tests pass; HHT parameters match both stock images byte-for-byte. Shot classes/factories and pipeline integration remain missing; camadapter is not switched. No phone installation. [Morpho report](../../validation/2026-12-10-morpho.md).

Morpho shot recovery now compiles constructors/factories and provisional pipeline substrate into ARM/ARM64 static archives. Object layout checks and mocked factory ASan/UBSan tests pass. This is not a linked/runnable .so: capture/callback, exposure, conversion and JPEG/error paths remain incomplete. No phone installation. [Recovery report](../../validation/2026-12-10-morpho-shots.md).

Morpho shots now link into the opt-in source camadapter candidate, not just contract archives. See [capture validation](../../validation/2026-12-10-morpho-capture.md) and [shot notes](morpho/shots/README.md). Product routing is still guarded; no phone installation.

Morpho-enabled source camadapter now has connected main factory/adapter routing. [Factory report](../../validation/2026-12-10-morpho-factory.md); host provider tests do not establish real-camera behavior.

Morpho callback/retry hardening and metadata accumulation: [follow-up report](../../validation/2026-12-10-morpho-callbacks.md). Use test-morpho-callbacks.py for actual-body concurrent stress with fake providers.

Use build-all.sh for all 47 source candidates, then prepare-camera-trials.py for the 59-library inventory, separate stock rollback and canonical copies. The manifest retains explicit virtual/NVRAM/paired-driver holds. [All-camera report](../../validation/2026-12-10-camera-all.md). No automatic install.
