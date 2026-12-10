# Camera source candidates, fifth group — 2026-12-10

Prepared libfeature_eis, libfeature_cfb and libfeature_vfb for ARM32 and ARM64.
All six candidates build with local headers; final build passed in 32 seconds
(first build: 42 seconds). All six exported symbol sets match stock exactly.
Required direct vendor consumer imports, strong imports and dependency closure
resolve. These offline checks do not approve installation. 27 inventory module
names remain unattempted; the broader migration is incomplete.

## Changes by commit

- ef75b33: import six source units, original notices/provenance and opt-in recipes;
  save original stock copies for both ABIs.
- 546bde3: omit experimental EIS GIS calibration writeback to shared NVRAM cache
  and persistent storage, retaining stock reads and in-memory calculations.
- 2fc48ce: retain 33 actually used local headers and remove external ALPS include roots.

No compilation failure required a source API stub or a replacement algorithm.
Original and adapted hashes are recorded separately in candidates/import.json.

## Build verification

Use camera/candidates/build-batch5.sh from the configured CM13 Java8/Python2
build environment. All modules use separate .nikel_candidate.so SONAMEs and the
isolated out-nikel-exif-candidate output. No candidate is selected by production
PRODUCT_PACKAGES. All 12 compiler dependency files were verified to contain no
external ALPS paths. No full ZIP or kernel build was requested or performed.

Stock camalgo, cameracustom, NVRAM, IOPipe, halsensor, SensorListener and camera
utility implementations remain linked. Other unvalidated source candidates are
not implicitly substituted. EIS_ALGO_READY remains enabled; no FakeGyro source
or fake stabilization algorithm was added. Algorithm/customization headers are
interfaces; actual algorithm and tuning implementations remain stock.

## Stock ABI comparison

| Module | ARM32 | ARM64 | Remaining gate |
| --- | --- | --- | --- |
| libfeature_eis | Exports and inspected tables match | Exact exports; hidden EIS method/callback signatures differ | GIS/NVRAM layouts, ISP callbacks/register assumptions, sensor timing and hidden method targets |
| libfeature_cfb | Exports and inspected tables match | Exports and inspected tables match | camalgo/customization structures, image buffers and controlled still-facebeauty tests |
| libfeature_vfb | Exports and inspected tables match | Exact exports; one hidden halVFBTmp signature differs | Hidden method target, private algorithm structures, video buffers and timing |

ARM64 EIS differences are slots 30/31 of EisHalImp and EisHalObj<0..3>
(272-byte tables), plus slot 2 of EisP1Cb and TuningNotifyImp_SGG2
(48-byte tables). ARM64 VFB differs at slot 2 of halVFBTmp (80 bytes).
Named inspected slots and table sizes match. Short hidden signatures include
PC-relative instructions; differences alone do not demonstrate a broken ABI,
and matching sizes/exports do not prove implementation or private-layout
compatibility. Full target disassembly remains a gate. Unresolved/NULL entries
in the table reader are not independent validation of callable targets.
Consumer discovery covers direct DT_NEEDED vendor DSOs, not unknown dlsym users.

## Calibration preservation

Original EIS copies its calculated GIS structure into the shared NvBufUtil
feature buffer and calls NvBufUtil::write on uninit. The candidate intentionally
omits both operations and logs that writeback is disabled. It still reads the
stock feature/GIS data and may update its private in-memory algorithm state.
New calibration is not persisted between sessions. This is a deliberate candidate
behavior difference, not a claim of full functional equivalence to stock.

Both final ELFs were checked: NvBufUtil getInstance/getBufAndRead imports are
present, NvBufUtil::write is absent. This confirms removal of that direct write
path, not a proof that every dependency is globally read-only. Stock GIS/NVRAM
structure layouts and callback contracts still need review before runtime use.
This candidate must not be installed as an approved EIS replacement yet.

All 20 protected vendor baseline files and all source/adaptation provenance hashes
were checked unchanged or matching their recorded adaptation. All six stock
rollback files match their manifests. B6 tuning, sensor metadata providers,
NVRAM/LSC, 3A and kernel OTP remain unchanged. No sensor default tuning source was
compiled or selected. The source import only adds candidate files and interfaces.

## Reports and rollback

[Machine-readable results](2026-12-10-camera-batch5-results.json) retain candidate
SHA256, exports, imports, dependencies, consumers, virtual tables and the EIS
NVRAM import check. Stock originals, artifacts and logs are private in workspace
camera-research/2026-12-10-camera-batch5/. Nothing was installed, no phone access
was used, no runtime product selection changed and no push was performed.
Each candidate requires a separate controlled runtime test after its review gates.
