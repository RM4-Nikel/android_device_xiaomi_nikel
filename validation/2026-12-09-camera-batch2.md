# Camera source candidates, second group — 2026-12-09

Prepared libmtkcamera_client, libcam_utils, libcam1_utils and libcam.feature_utils
for ARM32/ARM64. All eight separately named candidates build in the existing
isolated out-nikel-exif-candidate. Nothing was installed, selected for the runtime
product, added to a full ZIP or pushed. B6 tuning, static sensor metadata/3A,
NVRAM and kernel OTP remain unchanged. The broader migration is still incomplete:
38 inventory names remain unattempted, and four protected 3A/B6 interfaces require
a boundary audit. See camera/porting-status.json for per-library state.

## Changes by commit

- fdaf313: imported the four-module source group with original notices/provenance.
- 64314de: ABI checker accepts explicit groups and rejects missing artifacts.
- e0f9c08: sync, MTK GrallocHelper and platform utility headers exposed.
- 2f56b41: explicit MTK_ION_SUPPORT plus legacy libion_mtk include bridge.
- 77d47ef: assert actual ELF architecture and separately named candidate SONAME.
- 65c3413: retain the 23 additional headers actually used; remove absolute ALPS roots.
- 7d74aad: restore 13 Xiaomi MtkCameraParameters string objects, exact from both stock ABIs.
- 5d262b7: independent stock-versus-candidate check for all parameter string objects.

No replacement algorithm, tuning data or stub buffer implementation was added.
MTK_ION_SUPPORT enables ImageBuffer's ION backend; USING_MTK_ION is a separate
IMEM convention. Gralloc remains enabled. Candidates link existing stock MTK
dependencies, not the unvalidated candidates from another module.

The final build after the Xiaomi key correction took 35 seconds. A prior
self-contained header-closure build also succeeded (37 seconds). Install lines
in these logs mean copying to a host staging directory, never the phone.

## Compatibility findings

| Module | ARM32 | ARM64 |
| --- | --- | --- |
| libmtkcamera_client | Required imports resolved; all stock exports retained | Same |
| libcam_utils | Required imports resolved; exports/tables match | Imports/exports match; hidden functions need review |
| libcam1_utils | Required imports, exports and resolved tables match | Same |
| libcam.feature_utils | Required imports and tables match | Same |

The initial client build missed 13 Xiaomi string exports; ten were required by
scanned stock consumers. All 13 were recovered as raw NUL-terminated symbol bytes
from stock ARM32 and ARM64, verified equal between ABIs, then declared in the
candidate-local header and defined in source. These cover HDR/HHT, beauty,
watermarks and preview rotation. They preserve parameter names, not implementations
of those features. All 279 MtkCameraParameters string objects now match stock
byte-for-byte in each ABI, not just the added keys. ALPS additionally exports nine
parameter-key strings absent in stock (EIS/MZAF/post-view/stereo variants); they
were not removed or treated as newly validated features. Export sets are thus
not identical, despite all stock parameter strings being preserved.

The MtkCamMsgExtDataHelper constructor bytes match stock in both ABIs. Field
accesses agree at 0/4/8/12/16/20 on ARM32 and 0/8/16/24/32/40 on ARM64; object
sizes 24/48 are inferred from declarations/alignment, not a new stock sizeof probe.
This does not prove every class/object layout or runtime Binder behavior.

All eight candidates have no unresolved strong imports or missing required
vendor-consumer API/dependency libraries against the existing ROM closure.
libcam_utils retains all stock exports. It additionally exports five format
vtables for RGB48 and unpacked Bayer variants. These additional declarations
do not establish hardware support or authorize enabling new camera modes. Its ARM64 hidden function signatures in
ImageBufferHeap and six image-format classes differ in initial PC-relative
instructions; table sizes and named slot order match. Full function/data-reference
comparison remains necessary; the short signatures are not treated as proof of
a regression or as proof of compatibility. ARM32 resolved tables match.

libcam.feature_utils lacks two stock template-local _xlog_rec data exports.
The scanned direct consumers do not import them; this is a logging-record
export difference, not an absent feature function. Dynamic symbol lookups and
all runtime paths have not been proven. No new candidate is approved for a batch
installation by this report.

## Preservation and reproducibility

All 20 original vendor camera baseline hashes remain unchanged. Eight original
libraries from this group are saved privately for rollback. Source/header bytes
match their recorded original or adapted SHA256; only two client files were
adapted for Xiaomi strings. Shared working sensor/metadata headers were not edited.

From the prepared CM13 root with Java 8/Python 2 wrapper:

```sh
bash device/xiaomi/nikel/camera/candidates/build-batch2.sh
python3 device/xiaomi/nikel/camera/candidates/check-abi.py "$PWD" /tmp/nikel-batch2 libmtkcamera_client libcam_utils libcam1_utils libcam.feature_utils
python3 device/xiaomi/nikel/camera/candidates/check-parameter-keys.py "$PWD" /tmp/nikel-batch2
```

Private evidence: workspace camera-research/2026-12-09-camera-batch2/ contains
build logs, before/after ABI JSON, parameter-key and helper-layout verification,
disassembly, original rollback and final artifacts. Adjacent results JSON contains
the redacted static findings; no personal media or raw device logs are published.
No phone/host runtime execution of the new ARM binaries is claimed.
