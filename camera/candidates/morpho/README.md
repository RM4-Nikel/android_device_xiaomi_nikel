# Reconstructed Morpho algorithm-call candidate

This directory implements isolated HDR_Function / PhotoSolid_Function wrappers against unchanged Nikel Morpho algorithm blobs. Both ABIs build using `camera/candidates/build-morpho.sh` from the configured CM13 root. Validate with `check-morpho.py` and the actual-source host test in `tests/test-morpho.py` (see report for commands).

It does **not** provide a complete MorphoHdrShot/MorphoHhtShot implementation, exposure/selector/metadata pipeline or camera ownership/cancellation. The module is opt-in and is not connected to camadapter or product packages. Camadapter's unsupported-Morpho rejection remains. Build/link/host tests are not runtime or image-quality approval.

SDK headers are original ALPS ASUS Flo files, corroborated against Nikel call shapes; HHT declarations and additional EasyHDR entry are reconstructed from stock. The numeric HHT table is byte-identical to both stock ABIs and verified by the checker. B6 tuning, protected metadata and OTP are untouched. Conservative geometry/count/error/output restrictions are documented in the [report](../../../validation/2026-12-10-morpho.md).

A separate [shot recovery stage](shots/README.md) now compiles constructors/factory contracts and a provisional pipeline substrate into ARM/ARM64 static archives. It remains incomplete and is not connected to this leaf DSO or camadapter.
