# Isolated ALPS EXIF candidate

ARM32 and ARM64 build successfully for CM13. This module is opt-in, separately
named `libcam.exif.nikel_candidate`, and is not in PRODUCT_PACKAGES. Default product selection remains stock. A separately opted-in canonical variant
is now installed for phone testing; `libcam.exif.v3`, tuning/metadata and kernel
OTP remain unchanged.
Original MediaTek notices and all imported source/header bytes are retained;
`import.json` records provenance and SHA256. The common six units are linked
into the candidate directly rather than an extra static module.

From the prepared CM13 root, with Java 8 and the Python 2 wrapper in PATH:

```sh
bash device/xiaomi/nikel/camera/exif/build-candidate.sh
python3 device/xiaomi/nikel/camera/exif/check-compat.py "$PWD" /tmp/nikel-exif-check
python3 device/xiaomi/nikel/camera/exif/tests/run-host-test.py "$PWD" /tmp/nikel-exif-host
```

Build output: `out-nikel-exif-candidate/target/product/nikel/system/lib/` and
`lib64/libcam.exif.nikel_candidate.so`. No build/test script contacts a phone.
Static checks require existing pyelftools; host fixtures use existing g++, ASan
and Pillow, with logging/property test stubs. They test common source code on
x86_64, not ARM binaries or the proprietary stock implementation.

The static checker compares all defined dynamic exports, strong imports and
vendor consumer imports and resolves six virtual tables including stock APS2
relocations. Hidden short inline getters are compared by instruction bytes.
Matching names/tables does not prove complete struct layout or runtime behavior.
Host fixtures check valid APP1 output with GPS off/on, independent EXIF tags
and untouched guard bytes. Arbitrary invalid inputs and every debug block are
not covered. See the [report](../../validation/2026-12-09-camera-exif-candidate.md).

Stock rollback copies, built artifacts and detailed logs are private under
workspace `camera-research/2026-12-09-exif-candidate/`. The authorized phone test passed photo/EXIF checks for both cameras; see the
[phone report](../../validation/2026-12-09-camera-exif-phone.md). For the controlled
canonical build, set `NIKEL_BUILD_EXIF_RUNTIME_CANDIDATE=true`, build `libcam.exif`
and `libcam.exif_32`, then pass `libcam.exif.so` as the ELF checker third argument.
Do not infer that the latest full ZIP includes this runtime-only installation.
