# Morpho HDR/HHT shot candidate

The capture, callback, exposure and postprocessing recovery now links into `libcam.camadapter.nikel_candidate.so` for ARM and ARM64, together with the source camadapter infrastructure and real stock Morpho algorithm DSOs. It does not import stock camadapter to fill missing shot methods. The earlier static archives are historical contract artifacts only.

Use `camera/candidates/build-morpho-shots.sh` from the configured CM13 root, then `check-morpho-shots.py <cm13-root> <report-directory>`. The build enables isolated candidates only; parent production shot routing remains guarded and no product switch is enabled.

Main frames use NV21; thumbnails use YUY2. Packing/unpacking respects active row widths and per-plane strides. ISImager performs conversion/resizing, including intermediate buffers for >32x upscaling. Metadata is carried from the first exposure into the JPEG encoder. B6 tuning, protected metadata and kernel OTP remain stock.

All stock direct class methods are defined in both linked candidates, with the checked stock class sizes/offsets and vtable byte sizes. This is not complete behavioral ABI approval. Optional Xiaomi CPU boost/watermark integration is not reconstructed. Capture/callback timing, real algorithms, AE and conversion still require device tests. No installation occurred.

See the [capture recovery report](../../../../validation/2026-12-10-morpho-capture.md).

Update: main factory and adapter routing are now enabled in the opt-in candidate; the earlier guard statement above is historical. See [factory integration](../../../../validation/2026-12-10-morpho-factory.md). No production package switch or phone test.

Callback/retry follow-up now serializes late results, returns RAW outside internal locks and preserves selected P1/accumulated P2. [Validation](../../../../validation/2026-12-10-morpho-callbacks.md); still not device tested.
