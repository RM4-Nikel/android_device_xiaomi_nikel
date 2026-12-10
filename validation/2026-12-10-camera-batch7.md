# Camera source candidates, seventh group — 2026-12-10

Prepared libcam.device1, libcam.device3 and libcam_platform for ARM32/ARM64.
All six candidates build from local headers; final build passed in 32 seconds
(first build: 33 seconds). Export sets match stock exactly; required direct
vendor consumer imports, strong imports and dependency closure resolve. Every
inspected virtual table size and named method order matches stock. Offline
inspection does not approve installation. 21 inventory module names remain
unattempted; earlier candidates also retain their individual review gates.

## Changes by commit

- 85cad56: import 12 source units, original notices/provenance, opt-in recipes
  and original stock rollback copies for both ABIs.
- a585bcb: retain 18 compiler-observed headers and remove external ALPS roots.
- 07398be: add reproducible offline comparison of factory names and exports.

No compile error, missing required export or named virtual-slot mismatch required
a source ABI shim in this group. Imported implementation units remain ALPS bytes.

## Build selection and verification

libcam.device1 combines DefaultCam1Device with four middleware/common/v1/device
units that the ALPS recipe normally incorporates as libcam.device1.common.
libcam.device3 combines default/Cam3DeviceImp with three common/v3/device units
normally incorporated as libcam.device3.common. libcam_platform includes the
three default HAL1/HAL3 entry units. No missing common archive is replaced by
linking a stock device implementation into its own candidate.

Stereo and CrossMount implementations are excluded. HAL1/HAL3, sensor HAL,
3A and display client are enabled; direct CAMDRV, heart-rate monitor and HAL
memory adapter are disabled. Character-valued ALPS flags use 49/48 for '1'/'0'.
Factory/export comparison agrees with the stock default device configuration.
This does not prove every feature flag or private object layout is equivalent.

Run camera/candidates/build-batch7.sh in the configured CM13 Java8/Python2
environment. Output stays in out-nikel-exif-candidate with separate
.nikel_candidate.so SONAMEs. All 24 compiler dependency files were checked for
absence of external ALPS paths. Production PRODUCT_PACKAGES is unchanged.
Candidates link existing stock dependencies, including camera utilities, clients,
adapters, parameter manager, 3A, sensor HAL, metadata providers and v3 middleware.
Other unvalidated source candidates are not implicitly substituted.

## Stock ABI comparison

| Candidate | ARM32 | ARM64 | Remaining gate |
| --- | --- | --- | --- |
| libcam.device1 | Exact exports and inspected tables | Exact exports; two hidden table signature differences | AutoCPTLog/ReferenceMover target review, object/client lifetime and HAL1 open/close/preview tests |
| libcam.device3 | Exact exports and inspected tables | Exact exports; two hidden table signature differences | Cam3DeviceImp/ReferenceMover target review, session/flush/buffer lifecycle |
| libcam_platform | Exact exports; one hidden table signature difference | Exact exports; one hidden table signature difference | Hidden method target review and real device selection/open/close |

Hidden differences: device1 ARM64 ReferenceMover<ICamClient>::Renamer slot 2
and AutoCPTLog slot 1; device3 ARM64 Cam3DeviceImp slot 7 and
ReferenceMover<IMetaStreamBuffer>::Renamer slots 1/2; PlatformEntry slot 0
on ARM32 and slot 1 on ARM64. Sizes match. The short signatures include branch
addresses or bytes after a return (PlatformEntry ARM32 begins with the same
Thumb return). They are not full-function equivalence checks. No speculative
implementation change was made to silence these differences. NULL/UNRESOLVED
reader entries do not independently establish callable targets.

## Factory checks

check-device-factories.py compares selected embedded createCam1/3Device names,
canonical library names and exported createCam* functions against the real stock
ELFs. All six comparisons pass. HAL1 exports createCam1Device and
createCam1Device_Default; HAL3 exports createCam3Device and
createCam3Device_Default. Canonical libcam.device1.so/libcam.device3.so references
match. HAL1 retains optional MtkAtv/MtkStereo lookup strings like stock, without
enabling those implementations. A lookup string is not proof an optional factory
exists or is active.

Reproduce with Python3, the CM13 root and an output JSON path as arguments to
camera/candidates/check-device-factories.py. The checker does not execute dlopen,
prove all possible dlsym paths or validate a runtime-selected candidate. Separate
candidate names do not replace the canonical production libraries. A future
controlled test must deliberately prepare canonical SONAMEs and a rollback.

## Preservation and reports

All 20 protected vendor baseline hashes and all imported/adapted source hashes
were verified, as were both the stock and backup copies of all six rollback files.
B6 tuning, sensor metadata providers, NVRAM/LSC, 3A and kernel OTP remain
unchanged and selected. No tuning default source was substituted. This group
adds device/entry candidates and interface headers only.

[Machine-readable results](2026-12-10-camera-batch7-results.json) include artifact
hashes, dependencies, consumers, exports, tables and factory comparisons. Private
stock originals, manifests, artifacts and logs are under workspace
camera-research/2026-12-10-camera-batch7/. No phone access, installation, full ZIP
build, production selection change or push was performed. Review private layouts
and remaining hidden targets before testing each library separately on the phone.
