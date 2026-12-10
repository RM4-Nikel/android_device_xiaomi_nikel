# Camadapter IHal3ACb follow-up — 2026-12-10

The isolated source candidate now inherits `NS3Av3::IHal3ACb` and implements the stock notification receiver. Message 5 becomes the three-int packet `[1, 4, (int32_t)ext1]`; `doDataCallback` receives OT type 5 and exactly 12 bytes. Other message types are ignored; ext2/ext3 are unused, as in stock. No guessed callback registration or new enum value was introduced.

## Resolved virtual-call ambiguity

The ARM64 stock constructor at 0x5016c sets the primary vptr to `_ZTVN7android16NSDefaultAdapter10CamAdapterE + 24` (instructions 0x50208–0x5022c). The raw ELF helper omits two pointer words, while this class's actual address point follows three words. Consequently the call at vptr offset 472 resolves to raw helper slot 60 (`doDataCallback`), not slot 59 (`doNotifyCallback`). The callback's message number stays 5; it passes a stack packet and size 12. ARM stock independently shows the same packet and virtual byte offset 236. Both disassemblies and the constructor evidence are retained privately in `camera-research/2026-12-10-camadapter-3a`.

The implementation uses the C++ interface, not hardcoded vtable indices or object offsets. The prior OT handler copies the stack packet synchronously into allocated camera memory before invoking the client callback.

## Validation and remaining boundaries

Both ARM and ARM64 candidate builds succeeded (37 seconds reported by make). An extracted-source host test covers the combined `doNotifyCb` → `doDataCallback` route: ignored message types, ext2/ext3 independence, 12-byte payload, signed ext1 and 64-to-32-bit truncation, allocation failure, undersized/null buffers, null data, zero length and missing callbacks. ASan/UBSan passed with `ASAN_OPTIONS=detect_leaks=0`; this remains a mocked host test, not Android/hardware validation.

Both candidates export the stock notification symbol and adjusted-this thunk. The thunk adjustment matches stock (40 bytes ARM, 80 bytes ARM64). The IHal3ACb table size matches (20/40 bytes). The complete CamAdapter table still differs: candidate 508/1016 bytes versus stock 504/1008. Equal base-table size or thunk adjustment alone does not establish the full class ABI.

Callback registration/lifetime remains unverified and was not changed. A receiver implementation does not prove that production 3A will invoke it. Stock takePicture(int), the five-argument factory, Morpho/HDR and MFLL paths remain incomplete. Keep the production blob; this candidate is not approved for installation.

B6 tuning, metadata and kernel OTP remain unchanged. No phone access, installation, ZIP build or push was performed.

Required consumer imports, unresolved strong imports and missing dependencies are all zero for both ABIs. Missing stock exports decreased from 283/236 to 278/231 (ARM/ARM64), but these counts are not a functional compatibility score. The standard checker excludes Android-namespaced tables; this follow-up explicitly records CamAdapter and IHal3ACb tables separately. All 118 stock inventory files, 20 protected baseline files and 1123 source provenance records passed SHA-256 verification.
