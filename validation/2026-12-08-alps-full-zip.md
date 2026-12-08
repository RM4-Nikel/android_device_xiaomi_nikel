# Full ALPS HAL ZIP — 2026-12-08

LineageOS `13.0-20261208-UNOFFICIAL-nikel`, build `eb4f5f61d8`.
Device source HEAD: cb6db1e46849229829277a9e2f8b5234fa2037db.
Vendor HEAD: ab001ba5da74d087f529367a3ea6f6a5d87df44f.

Artifact: `lineage-13.0-20261208-UNOFFICIAL-nikel.zip`.
Size: 486868859 bytes. SHA256:
`e2e5fea4b3f210a0a10d6b4313ba453ce38080635294e5dddd9f9805c91b301a`.
A separate verified copy and logs are saved in the workspace under
`releases/2026-12-08-alps-hal/`; the preceding release is preserved.

## Build

Existing patched CM13 workspace, Java 8, Python 2/curl compatibility PATH,
`OUT_DIR=out-nikel-alps`, `lunch lineage_nikel-userdebug`, `make -j6 bacon`.
Explicit selection:

```sh
export NIKEL_BUILD_ALPS_LIBRARIES=true
export NIKEL_BUILD_LIGHTS_FROM_SOURCE=true
export NIKEL_BUILD_SENSORS_FROM_SOURCE=true
```

Vibrator is already included by device.mk, with TARGET_USES_VIBRATOR_HAL=true.
The frameworks/base VibratorService patch was verified as applied before build.
The general ALPS library selection matches the preceding working full ROM;
stock speech parser/settings overrides remain selected by audio-compat.mk.

The initial packaging attempt exposed stale generated build properties from
December 7. It was stopped. Only the generated
`out-nikel-alps/target/product/nikel/obj/ETC/system_build_prop_intermediates/build.prop`
was removed, allowing Make to regenerate dependent properties/images. No platform
source patch or tool installation was needed. envsetup/lunch generated the fresh
build identifier eb4f5f61d8. Final make completed successfully in 4m51s.
Metadata now agrees across build.prop, fingerprint and OTA timestamp.

## Archive validation

- ZIP CRC: PASS.
- Whole-file CMS signature against only the source development test certificate: PASS.
- Nikel device metadata, version/date/incremental consistency: PASS.
- Boot header/checksum, exact stock kernel+DTB and required init files: PASS.
- Sensor init permissions file and its import match the source: PASS.
- System reconstructed from the OTA's actual new.dat/transfer list: PASS.
- Both post-install System range SHA1 values: PASS.
- All seven critical packaged files match target-files, built outputs and the
  binaries previously tested on the phone: PASS (see table).
- Stock audio parameter parser/settings compatibility overrides: PASS.

| Installed System path | SHA256 |
| --- | --- |
| `lib/hw/lights.mt6797.so` | `c5e1bea023df6fb783da6186a2994d1c6c314a143c51a4ada26a22cf5b463e1d` |
| `lib64/hw/lights.mt6797.so` | `d8935c5e061c1923d2faf47182645a1327073df45ee7097dd4ba6c14822f6d0f` |
| `lib/hw/vibrator.mt6797.so` | `d138a560cb99d8e513b18e212e1a8c656a23396cc62e5ca5d827e142aef0092c` |
| `lib64/hw/vibrator.mt6797.so` | `8023266ebea2ef3561b548f54b0636f46524959c45d227cce36bc28ef6d50079` |
| `lib64/hw/sensors.mt6797.so` | `3f90cf37ec81c441104678b5c625ae41572ebc47686f70561f035479d0b171cc` |
| `lib/libandroid_servers.so` | `ed74759a88cf890e3c463acdac602229e593a83f707937fd0ffc0e0328d81a7a` |
| `lib64/libandroid_servers.so` | `c75240b0a487bc4c2b98797b18b84eedc1adf17d22b622a8c6f3f8dc751b22a0` |

Boot size: 9848832 bytes, below the 16777216-byte limit.
Boot SHA256: `9b1a0f70c35d684278bbab159dc8cd7696dc804be5940178a78734d4bbdf07ee`.
System range SHA1: `4b0a4b38dfaf2278746a178c22d5ab7e0e83107d` and `43015fcb2b7dbb5cf8ab642420193c7bb5959336`.

The ZIP includes working source lights, vibrator and sensors (including compass/
orientation) with their actual JNI dependency, rather than requiring manual HAL
replacement after flashing. No Data format or direct recovery/factory-partition
write is present in the updater. This remains a userdebug development-key build.
The new ZIP has not been flashed; previous phone confirmations apply to the
identical packaged HAL/JNI binaries, not to a fresh-install test of this ZIP.
Magnetic calibration/absolute heading accuracy remain unverified. No phone or
GitHub changes were made during this build task.

## Installed follow-up

This ZIP was subsequently installed without wiping Data. Boot, exact installed
HAL/JNI files and physical functions were verified.
[Post-flash phone report](2026-12-08-alps-zip-phone.md).
