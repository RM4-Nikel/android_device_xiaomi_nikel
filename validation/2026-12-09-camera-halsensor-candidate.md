# Nikel ALPS libcam.halsensor candidate — 2026-12-09

## Result

Both ARM32 and ARM64 candidates built with CM13 GCC 4.9 / Java 8 in the isolated
`out-nikel-halsensor-candidate` tree. No full ROM/ZIP build or phone installation.
The final provider rebuild completed successfully after symbolic isolation.

The source controller uses the stock B6 metadata factories through a private
provider. `libcameracustom`, 3A, metadata-provider HAL, ISP dependencies, tuning,
NVRAM and kernel OTP remain stock. The earlier stock-kernel disassembly and saved
runtime trace establish that B6 WB OTP already belongs to the kernel; the source
controller adds no second OTP application.

## Build adaptations

- Imported 12 MT6797 controller units, without the reference project's sensor tuning.
- Added opt-in, separately named dual-ABI modules and a separate output directory.
- Supplied the platform MT6797 NVRAM-size header, not the smaller generic header,
  and MTK pixel-format definitions. Existing layout assertions pass in both builds.
- Replaced self-dlopen for static metadata with a pinned private stock provider.
- Kept the provider process-wide; used `RTLD_NOW | RTLD_LOCAL` and `DT_SYMBOLIC`
  to prevent source/stock private class and global-singleton interposition.
- Limited SDK headers to the union of GCC dependencies from all 24 objects.

## Static checks

For each ABI, all direct dependencies resolve, and candidate strong imports
resolve against the dependency closure of the installed-ROM output and stock
vendor. Twenty-four stock vendor consumers import three distinct symbols from
`libcam.halsensor`; the candidate exports all three. There are no missing
consumer symbols in this scope.

The private provider retains all original dynamic exports, including 124 metadata
factories absent from the source candidate. Its `.text`, `.rodata` and other
allocated sections are identical except `.dynstr` and `.dynamic` for the two
bounded changes. Tests on the real blobs validate those bounds and reject wrong
ABI, corrupted and already patched inputs. No original blob was modified.

Public `IHalSensorList` and `HWSyncDrv` vtable ordering matches in both ABIs.
ALPS private `HWSyncDrvImp` has one fewer virtual entry; the provider's own old
objects are isolated rather than bound to the candidate's definitions. Three
other stock exports (`doSyncRoutine`, `checkNeedSync_INIT`, `showCustInfo`) are not
provided by the source candidate; none is directly imported by the 24 checked
consumers. Unknown dynamic callers and private ABI equivalence remain unverified.

## Working checkpoint

Read twenty camera/ISP/tuning library files from the connected phone without
writing to it. All match the vendor originals and the local rollback copies by
SHA-256. The phone has retained its canonical stock HAL throughout.

Private artifacts, rollback copies, build logs, full ELF inventories and selected
vtable analysis are in the workspace's
`camera-research/2026-12-09-halsensor-candidate/` directory. The candidate filenames
are `artifacts/{lib,lib64}/libcam.halsensor.nikel_candidate.so` and
`artifacts/{lib,lib64}/libcam.b6meta.so`.

[Machine-readable sizes, hashes and results](2026-12-09-camera-halsensor-candidate-results.json)

## Limits

No Android loader, preview, photo, video, camera switching or synchronization
runtime test was performed for this candidate. This is a hybrid candidate,
not a validated replacement or a completely source-only camera stack. Do not
remove stock dependencies or apply Hermes OTP/LSC over Nikel kernel calibration.
