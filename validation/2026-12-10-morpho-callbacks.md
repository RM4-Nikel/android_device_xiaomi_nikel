# Morpho callbacks and capture retries — 2026-12-10

## Result

Continued offline validation after [factory integration](2026-12-10-morpho-factory.md). Both ARM and ARM64 candidates rebuilt successfully in 32 seconds. No phone access, installation, ZIP build, push or production package change occurred. Main candidate factory routing remains enabled.

## Corrections

The earlier callbacks checked request membership before acquiring the encoding-job mutex. A callback could then wait for completion, acquire that mutex and reinsert stale data; duplicate results could also mutate source data after the async worker started. Metadata/image callbacks now check source count, request membership and the in-flight future under a consistent job → results lock order. Once encoding starts or collection is aborted, late results cannot change EncJob. Unsupported stream IDs are ignored before error handling.

RAW ownership is detached once under locks, then returned to the selector outside both locks. Completion similarly collects pending buffers and retires the job under locks before returning buffers externally. This avoids selector reentry while holding an internal mutex. Completion/abort remains idempotent and broadcasts the wait condition.

Capture cleanup now clears the futures vector after waiting, including when task.get() reports an error. Previously an invalid but retained future could block encoding on the next capture using the same object. Production factory refresh does not replace this object-level cleanup requirement.

Selected P1 app metadata is now stored with the request and passed to TimestampProcessor rather than a newly empty object. The external timestamp callback is outside the result-map lock. App results merge selected P1 with accumulated P2 parts, preserving earlier partial results. This changes per-capture metadata flow; protected B6/customization/metadata binaries remain unchanged.

## Validation and limits

A new host test compiles actual onMetaReceived/onDataReceived/finishCapture bodies with real mutexes and fake Android providers. For each class it tests 1–3 source frames, 60 shuffled arrival sequences per count, duplicate callbacks before/after completion, unknown requests/streams, metadata/image errors, P1+P2 accumulation, selector reentry on image return and completion, and 100 concurrent duplicate-versus-abort scenarios. It checks one encode start at most and exactly one return per RAW buffer. ASan/UBSan pass. This concurrent stress test is not a proof that every scheduling race is absent; ThreadSanitizer was not run.

The actual capture-command host tests now retry on the same object after each injected provider/3A/settings/streams/pool/pipeline/selector/submission/callback/encode failure. Capture and async JPEG regression tests pass under ASan/UBSan. Providers, pipeline and Exif are mocked; actual Android callback timing, 3A exposures, ISImager conversion, algorithms and images still require a phone test.

Final ELF checks pass for both ABIs: all stock direct Morpho class methods are defined, no own-method imports, missing dependencies or unresolved strong imports remain, and no stock camadapter dependency is used. Parent factory calls and stock HHT receiver slot 26 remain checked (ARM 104 bytes, ARM64 208 bytes).

Preservation checks match 118 stock camera inventory files, 20 protected baseline files and 1141 provenance records. B6 tuning, protected metadata libraries and kernel OTP code were not changed. Working stock rollback files remain intact. Generated .so files remain local artifacts.

## Reproduce

From the configured CM13 root:

```sh
bash device/xiaomi/nikel/camera/candidates/build-morpho-shots.sh
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-callbacks.py
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-capture-flow.py
python3 device/xiaomi/nikel/camera/candidates/tests/test-morpho-encode-flow.py
python3 device/xiaomi/nikel/camera/candidates/check-morpho-shots.py /home/ma3axata/cm13 /tmp/morpho-callbacks
python3 device/xiaomi/nikel/camera/candidates/check-morpho-routing.py /home/ma3axata/cm13 /tmp/morpho-routing
```

Artifacts: `out-nikel-exif-candidate/target/product/nikel/system/{lib,lib64}/libcam.camadapter.nikel_candidate.so`. Companion JSON records hashes and check results. The next hardware validation boundary remains an explicitly authorized candidate installation; it was not performed here.
