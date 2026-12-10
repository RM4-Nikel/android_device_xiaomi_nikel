# Camadapter OEM callback follow-up — 2026-12-10

The isolated candidate now handles `MTK_CAMERA_MSG_EXT_DATA_OT` (5) using the stock byte-sized contract. It allocates exactly the supplied byte count, copies the packet without an AF prefix, sends `CAMERA_MSG_PREVIEW_METADATA` (0x1000) synchronously with index 0 and null metadata, and releases the buffer. The existing AF path still uses a word count. Invalid inputs/callbacks and empty/undersized allocations are rejected. This restores a receiver; it does not restore the absent 3A producer or establish full stock compatibility.

## Evidence and boundaries

Stock ARM64 `doDataCallback` at 0x4fb58 branches on 2 (AF) and 5 (OT). The OT branch at 0x4fbf4 allocates `_size` bytes, validates the returned buffer and size, calls memcpy with that size, invokes the data callback with 0x1000, and releases the memory. Both ABI disassemblies are retained in the private workspace evidence directory `camera-research/2026-12-10-camadapter-oem`.

Stock `takePicture(int)` saves the integer (ARM64 offset 300); the five-argument shot factory forwards it to `createInstance_MorphoHdrShot`. The current source has a no-argument entry and four-argument factory. No compatible Morpho implementation was found in the inspected ALPS middleware. These interfaces were deliberately left unchanged in this step: dropping the argument or adding successful stubs would lose stock behavior. The private stock offset is evidence, not a source-layout requirement.

Stock `doNotifyCb` handles message 5 with a three-int packet `[1, 4, (int)ext1]` and a length of 12 through a virtual call. Resolving the precise vptr address point and its callback lifecycle remains necessary before wiring this producer. The callback message number is not assumed to be the same enum as the data type. Stock `init3A` returns zero and `uninit3A` returns immediately; neither alone establishes callback registration. No guessed registration or IHal3ACb stub was added.

## Validation

- Candidate ARM and ARM64 build completed successfully (35 seconds reported by make).
- The actual source method was extracted into a host harness with mocked Android callbacks. ASan/UBSan checks passed for a 12-byte packet, allocation failure, undersized/null storage, null input, zero size, missing callback and absent callback info. This does not test Android dispatch or hardware. LeakSanitizer is unavailable under this environment's tracing; the rerun used `ASAN_OPTIONS=detect_leaks=0`.
- Required consumer imports, strong unresolved imports and missing dependencies: zero for both ABIs.
- Missing stock exports remain 283 for ARM and 236 for ARM64. Vtable and OEM algorithm gaps remain; candidate is not approved for installation.
- All 118 inventoried stock camera files and 20 protected baseline files match their saved SHA-256. All 1123 imported source records match provenance hashes.
- No device access, installation, ZIP build, push, B6 tuning, metadata or kernel OTP changes.

Reproduce the host check with `ASAN_OPTIONS=detect_leaks=0 python3 camera/candidates/tests/test-camadapter-ot.py` (requires existing g++ and sanitizers). Build with `camera/candidates/build-camadapter.sh` in the configured CM13 tree. Next work is the producer/vptr contract and Morpho/HDR boundary, not batch installation.
