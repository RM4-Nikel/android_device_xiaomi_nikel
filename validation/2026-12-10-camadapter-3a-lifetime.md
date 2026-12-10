# Camadapter 3A subscription lifetime — 2026-12-10

The source candidate now creates a 3A instance in the CamAdapter constructor with `IHal3A::E_Camera_3`, the sensor open ID and user string `DefaultAdapter`. If creation succeeds, it attaches this adapter's IHal3ACb interface to message 5. The destructor detaches the same callback before destroying the instance with the same user string, then clears the pointer. This completes the registration/lifetime part left unverified by the prior receiver-only report. It does not establish full camadapter runtime compatibility.

## Stock evidence

The ARM64 constructor calls `IHal3A::createInstance` at 0x5030c, stores its result at private offset 304, and calls vptr offset 96 (attachCb) with message 5 and the callback base at this+80. The destructor calls offset 104 (detachCb) at 0x4f9c4, then destroyInstance via offset 16. The referenced read-only string at 0xb7910 is `DefaultAdapter`. Constructor/destructor disassembly for ARM and ARM64, and both candidate ABIs, is retained privately under `camera-research/2026-12-10-camadapter-capture`.

The implementation uses source interfaces and a source-owned pointer, without copying opaque private offsets. A null factory result skips attachment and cleanup. As stock does, an attach error does not fail construction; destruction still attempts detachment and releases the acquired instance. No new runtime toggle, fake success or algorithm stub was added. The stock init3A/uninit3A functions remain unchanged: the subscription belongs to the object lifetime.

## Build and tests

The candidate builds for ARM and ARM64 (36 seconds reported by make). The new extracted-source host test exercises the actual constructor/destructor blocks against a mock 3A service. It verifies success, null factory and failed attach cases, matching user strings/sensor/version/message, detach-before-destroy order, and a live callback target during both calls. It does not prove asynchronous quiescence in the proprietary 3A implementation. The existing packet-forwarding test also passes. Both use ASan/UBSan with leak detection disabled because LeakSanitizer is unavailable under this environment's tracing.

Reproduce using the existing compiler:

```
ASAN_OPTIONS=detect_leaks=0 python3 camera/candidates/tests/test-camadapter-3a-lifetime.py
ASAN_OPTIONS=detect_leaks=0 python3 camera/candidates/tests/test-camadapter-ot.py
```

Candidate ARM64 machine code uses the same attach/detach vptr byte offsets 96/104 and message 5 as stock. This supports the SDK interface interpretation; it is not proof of the complete CamAdapter ABI.

## Remaining boundary

The no-argument source takePicture entry and four-argument factory remain unchanged. Stock takePicture(int) saves an opaque option and forwards it to a five-argument factory, which can pass it to Morpho HDR. No compatible implementation of that OEM algorithm has been recovered from the inspected ALPS sources. Adding an export while discarding the option would not restore behavior. This follow-up changes only the proven subscription lifetime; Morpho/HDR, MFLL and complete virtual-table compatibility remain future work.

The candidate remains excluded from production replacement. No phone access, installation, ROM ZIP build or push occurred. B6 tuning, metadata and kernel OTP were not modified.

ABI inspection finds zero missing required consumer imports, zero unresolved strong imports and zero missing dependencies for both ABIs. Missing stock exports remain 278 (ARM) and 231 (ARM64); unchanged counts are expected from a lifecycle-only change. All 118 stock inventory files, 20 baseline files and 1123 source provenance entries match recorded SHA-256. Static checks and mocked tests do not approve device installation.
