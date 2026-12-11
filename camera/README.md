# ALPS sensor-controller candidate for Nikel

Brightness follow-up: [adaptive photo/video FPS](../validation/2026-12-11-camera-brightness.md) is user-confirmed on both cameras; this is an app-only correction.

Current source-kernel B6 status: both cameras enumerate; photo/video operation
passed during bring-up, and Boot#9 restores stock orientation companion writes
to remove front red shadows. User confirmed clean black and normal front photo.
Stock B6 tuning/metadata and single kernel OTP application remain intact.
See the [current kernel/camera checkpoint](../validation/2026-12-11-custom-kernel-working.md).
Advanced-mode reports below are historical stock-kernel checkpoints.

Earlier explicit [HDR/HHT/MFLL checks](../validation/2026-12-10-camera-modes.md) fail; ordinary photo/video remains the tested working baseline.

Current follow-up: [coherent 53-library candidate, 3A and HDR/HHT/MFLL](../validation/2026-12-10-camera-next.md). Both ABIs build; advanced-mode hardware validation remains pending. Historical stages below retain their original validation limits.


Status: ARM32 and ARM64 candidates built and installed for controlled phone tests
on 2026-12-09. Both cameras are user-confirmed working in normal Camera, including rear focus
and sharpness and front video recording/playback.
ALPS product builds now select this controller by default; a full ZIP was built
and installed through TWRP without wiping Data. Both cameras passed normal
Camera photo/video tests after installation. See the
[ZIP report](../validation/2026-12-09-camera-alps-zip.md).

## Implementation boundary

`hal/src` contains the 12 ALPS MT6797 sensor-controller C++ units. The SDK is
limited to the 56 headers actually used by both fixed-flag builds. Original
MediaTek notices are retained. No kernel sensor driver, OTP algorithm or sensor
tuning tables are compiled here.

The source controller keeps stock `libcameracustom`, `libcam.metadata`,
`libcam_utils`, `libcamdrv_isp` and the existing 3A stack. Stock B6 metadata
factories are embedded in the original `libcam.halsensor.so`, so they are loaded
explicitly from a separate `libcam.b6meta.so`. This provider is still proprietary;
this is not a completely source-built camera stack.

`metadata-provider/prepare.py` accepts only the audited stock hashes. It changes
only the bounded SONAME string and one unused dynamic-table slot to add
`DT_SYMBOLIC`. A following `DT_NULL` is retained; section sizes, code, metadata,
relocations and exports are unchanged. `RTLD_LOCAL` keeps the provider out of the
global lookup group, while `DT_SYMBOLIC` makes its internal references bind to
its own definitions before the source HAL. This matters because the stock and
ALPS private HWSync classes differ. The provider stays loaded for process lifetime.
Only its metadata factories are called; its sensor/HWSync singleton APIs are not
used by the metadata bridge. Missing provider loading fails metadata construction.

Nikel B6 OTP WB is already applied by the kernel on sensor open. The source HAL
adds no OTP multiplier. Existing engineering OTP commands are only passed through
when explicitly requested; normal metadata construction does not issue them.
Preserve B6 default tuning, metadata, 3A and NVRAM. For the custom kernel use
the documented B6 source/OTP and matching sensors-HAL checkpoint above.

## Build

From the CM13 root, use the existing Java 8 and Python 2 compatibility environment:

```sh
export JAVA_HOME=/usr/lib/jvm/java-8-openjdk-amd64
export ANDROID_JAVA_HOME="$JAVA_HOME"
export PATH="/home/ma3axata/nikel-validation/python2-bin:$JAVA_HOME/bin:$PATH"
bash device/xiaomi/nikel/camera/build-candidate.sh
```

The opt-in flag is `NIKEL_BUILD_HALSENSOR_CANDIDATE=true`; the script uses
`OUT_DIR=out-nikel-halsensor-candidate`. It builds:

- `libcam.halsensor.nikel_candidate` and its `_32` target;
- `nikel_cam_b6meta32_candidate` and `nikel_cam_b6meta64_candidate`.

Host outputs are under `out-nikel-halsensor-candidate/target/product/nikel/system/`:
`lib/` and `lib64/` each contain `libcam.halsensor.nikel_candidate.so` and
`libcam.b6meta.so`. A build log saying `Install:` means copying into this host
output directory, not installing on the phone. For the canonical-SONAME phone variant, set
`NIKEL_BUILD_HALSENSOR_RUNTIME_CANDIDATE=true` and build `libcam.halsensor`,
`libcam.halsensor_32` and both provider modules. The conditional product copy
overrides prevent stock copies from replacing the source module. The build script
does not install anything on the phone.

## Verification and rollback

```sh
python3 device/xiaomi/nikel/camera/tests/check-provider.py vendor/xiaomi/nikel/proprietary
python3 device/xiaomi/nikel/camera/tests/check-elf.py "$PWD" /tmp/nikel-camera-check
```

The ELF checker uses the host's existing `pyelftools`. It checks dependencies
against the latest `out-nikel-alps` system and stock vendor files, both ABI
consumer imports, provider symbol preservation and unchanged allocated sections
other than `.dynstr` / `.dynamic`. It copies the four candidates into its report
directory. Provider tests reject corrupted, wrong-ABI and already patched inputs.

Twenty original libraries were copied both from vendor and from the connected
phone to the private workspace checkpoint. All hashes match `stock-baseline.json`.
The later authorized phone test replaced only the controller and added the private
metadata providers. Original backups and the kernel were preserved.
Use the original stock `libcam.halsensor.so` for rollback, never the renamed provider.
Private checkpoints live under `camera-research/2026-12-09-halsensor-candidate/`
in the user's workspace; binaries and raw device logs are not committed.

Both cameras produced photos and videos in the public-API probe. Normal Camera
front video preview, recording and playback passed the user test, including tilt.
The probe alone showed temporal split frames with both stock and ALPS controllers;
this was absent in normal Camera. Rear AF callback succeeded; the user confirmed rear focus and sharpness and
withdrew the front darkness/softness concern after checking ordinary Camera. See the [phone report](../validation/2026-12-09-camera-halsensor-phone.md). The source controller does not reproduce
all private stock HWSync methods. Static checks do not establish every camera mode
or full ABI equivalence. See the [build report](../validation/2026-12-09-camera-halsensor-candidate.md).

## Next source candidate

The [next-library audit](../validation/2026-12-09-camera-next-library.md) selects
`libcam.exif` for an isolated build. Both ABI candidates now build and pass static
export/import/vtable checks plus host APP1 fixtures. The canonical variant is now installed and passed ordinary Camera photo/EXIF
checks. It is not selected by default or included in the latest ZIP; B6 tuning,
metadata and kernel OTP remain unchanged. See
[EXIF build and limits](exif/README.md).

## IMEM audit

The [libcamdrv_imem audit](../validation/2026-12-09-camera-imem-audit.md) compares
stock ABI, buffer structures, ION/M4U requests and ownership against MT6797 ALPS.
No IMEM build or installation has been performed. Normal paths are close, but
inherited error-handling hazards and generated ABI require further checks.

## Camera migration inventory

The [complete recipe inventory](porting-status.json) tracks the broader source
preparation. Four new dual-ABI candidates are built in the
[first group](candidates/README.md); pending ABI/runtime reviews are recorded
separately from build success. No batch replacement is enabled.

The [second group](../validation/2026-12-09-camera-batch2.md) adds four more
dual-ABI client/utility candidates, preserving Xiaomi parameter strings. No new
candidate is installed; per-library ABI review remains required.

The [third group](../validation/2026-12-09-camera-batch3.md) adds dual-ABI
hardware helpers, DNG and effect framework candidates. Hidden method and B6
NVRAM/LSC review gates are recorded before any future runtime test.

The [fourth group](../validation/2026-12-09-camera-batch4.md) prepares JPEG,
utility, panorama and object tracking wrappers for both ABIs, retaining stock
algorithms and B6 data. Runtime and private layout reviews remain separate gates.

The [fifth group](../validation/2026-12-10-camera-batch5.md) prepares EIS, CFB
and VFB for both ABIs. Stock algorithms and B6 data remain selected; experimental
EIS calibration persistence is disabled pending layout and runtime review.

The [sixth group](../validation/2026-12-10-camera-batch6.md) prepares v3 stream
utilities, app and pipeline libraries. Stock callback table compatibility is
restored locally; hidden methods and buffer/fence lifetimes remain review gates.

The [seventh group](../validation/2026-12-10-camera-batch7.md) prepares HAL1/HAL3
device and platform entry candidates, including common source units and offline
factory checks. Hidden targets and runtime device lifetimes remain review gates.

The [complete remaining-library review](../validation/2026-12-10-camera-remaining.md)
now indexes all 59 camera module names: 14 further dual-ABI candidates, five
stock API blockers and two protected customization holds among the 21 remaining
recipe names. B6 data and production selection are unchanged. Build success is
not runtime approval; current states are in porting-status.json.

The [camadapter follow-up](../validation/2026-12-10-camadapter-stock-contract.md)
fixes the DualPD link blocker and the stock ConfigParams argument layout. Both
ABIs link, but OEM shot/notification/feature interfaces still block promotion.

Camadapter now preserves the stock OT byte-sized data callback. Both ABIs build and host buffer checks pass with ASan/UBSan. OEM takePicture/3A/Morpho coverage remains incomplete; keep the production blob. [OEM callback report](../validation/2026-12-10-camadapter-oem.md).

Camadapter now implements the stock IHal3ACb receiver and forwards the 12-byte OT packet. Both ABIs build and extracted-source ASan/UBSan checks pass. Callback registration and full OEM compatibility remain unverified. [3A follow-up](../validation/2026-12-10-camadapter-3a.md).

Camadapter now pairs stock constructor 3A subscription with destructor detach/release. Both ABIs build; lifecycle and OT host tests pass ASan/UBSan. This supersedes the prior unverified-registration boundary; full OEM/runtime compatibility remains unproven. [Lifetime report](../validation/2026-12-10-camadapter-3a-lifetime.md).

Camadapter now builds both ABIs with real ALPS MfllShot/MfllShotEng and stock libmfllcore. OEM takePicture(int), the five-argument factory, IShotCallback slots and stock ShotParam (76/104 bytes) are restored. MFLL table fingerprints match stock in both ABIs. Morpho HDR/HHT wrappers remain unavailable; unsupported HDR fails explicitly. No phone installation/runtime approval. [OEM/MFLL report](../validation/2026-12-10-camadapter-oem-mfll.md).

ZsdVendorShot now restores stock exposure-delay ordering, output request selection and HDR preview submissions, with both stock method signatures. Both ABIs build; all stock class exports are present and table fingerprints match. Extracted-source ASan/UBSan checks pass; no phone installation/runtime approval. Morpho remains incomplete. [ZSD vendor report](../validation/2026-12-10-zsdvendor.md).

Standalone reconstructed Morpho HDR/HHT algorithm wrappers now build for ARM/ARM64 against unchanged stock DSOs. Dependency checks and actual-source mocked ASan/UBSan tests pass; HHT parameters match both stock images byte-for-byte. Shot classes/factories and pipeline integration remain missing; camadapter is not switched. No phone installation. [Morpho report](../validation/2026-12-10-morpho.md).

Morpho shot recovery now compiles constructors/factories and provisional pipeline substrate into ARM/ARM64 static archives. Object layout checks and mocked factory ASan/UBSan tests pass. This is not a linked/runnable .so: capture/callback, exposure, conversion and JPEG/error paths remain incomplete. No phone installation. [Recovery report](../validation/2026-12-10-morpho-shots.md).

Morpho shot capture recovery now links both ABI shared candidates; see [the capture report](../validation/2026-12-10-morpho-capture.md). Earlier static-only reports describe historical stages. No device installation or production routing change.

Main candidate factory now routes Morpho HDR/HHT. [Integration and validation](../validation/2026-12-10-morpho-factory.md) supersedes the earlier factory-guard boundary; no phone installation.

Morpho callback lifetime, RAW return and capture retry corrections are documented in the [follow-up](../validation/2026-12-10-morpho-callbacks.md). Both ABI builds and host checks pass; no device installation.

All available source candidates now have a common dual-ABI build and offline trial inventory. See [full coverage, remaining stock boundaries and tests](../validation/2026-12-10-camera-all.md). Build success does not approve batch installation.
