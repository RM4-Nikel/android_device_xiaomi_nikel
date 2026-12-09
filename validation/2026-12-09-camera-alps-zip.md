# Full ZIP with ALPS sensor controller — 2026-12-09

Artifact: `lineage-13.0-20261209-UNOFFICIAL-nikel.zip`.
Incremental: `e49de68b7e`; size: 486905926 bytes.
SHA256: `5d0756c31aa3ce68ff7bd231f875fb712502ffc50c2fe4c82cea7d64e188bd02`.
Device source: `557f78014b2c5e529c2dea661b1f85e2c7f38a1e`.
Vendor source: `ab001ba5da74d087f529367a3ea6f6a5d87df44f`.

The complete build finished successfully in 4m34s using `out-nikel-alps`, Java 8,
the existing Python 2 wrapper, `lunch lineage_nikel-userdebug`, and `make -j6 bacon`.
Use the same ALPS/source/private-audio flags as the previous
[full HAL ZIP](2026-12-09-all-hal-zip.md). The source sensor controller now defaults
to enabled when `NIKEL_BUILD_ALPS_LIBRARIES=true`; set
`NIKEL_BUILD_HALSENSOR_RUNTIME_CANDIDATE=false` for a stock-controller product.
Both metadata-provider modules are defined for runtime or isolated candidate builds.

The archive includes source lights, vibrator, sensors/fusion, power, GPS,
consumer IR, audio, and both ABIs of the canonical ALPS `libcam.halsensor.so`
with private `libcam.b6meta.so`. Stock B6 tuning, 3A, metadata and kernel OTP
remain. The kernel/DTB payload matches the preceding working Boot exactly.

## Verification

- ZIP CRC and whole-file CMS signature against the source development test key passed.
- OTA and target-files build fingerprint, timestamp and incremental agree.
- Boot format, expected init content, source power activation and private audio
  setup passed existing checks.
- Reconstructed System from actual OTA new.dat/transfer-list commands; both
  updater range SHA1 checks passed.
- All 25 critical HAL/JNI/audio/provider files match target-files and built output.
  ARM32 sensor HAL and both metadata providers match phone-tested artifacts
  byte-for-byte. ARM64 sensor HAL differs only in `.note.gnu.build-id` and
  `.gnu_debuglink`; all other sections and every section header match.
- An additional 59 multimedia/graphics/framework/radio/config files match the
  previous working phone System exactly. Previous parser/settings checks passed.
- Updater write targets are Boot/System; no Data formatting or factory/recovery
  partition writes occur in the checked updater script.

## Installation and camera acceptance

The ZIP was installed through TWRP 3.2.1-1 without wiping Data. The on-phone ZIP
SHA256 matched, updater returned 0 and reported the updated System verified.
Installed Boot bytes and all four controller/provider hashes matched the archive.
Android completed boot into `e49de68b7e`, with SELinux Enforcing.

In ordinary Camera, the user tested both rear and front photos and videos:
files saved and played with sound, focus was normal and no artifacts appeared.
SurfaceFlinger PID 337, mediaserver PID 353 and system_server PID 825 remained
unchanged between camera-test start and finish. The final captured log contained
no `Fatal signal`, `FATAL EXCEPTION` or unresolved-symbol errors. Two camera
devices remained enumerated. Initial boot logs contained WebView reserved-space
and missing optional Widevine `libwvm.so` loader messages; these are not declared
fixed or treated as camera failures. Other platform audit messages remain.

Only boot and cameras were re-tested during this installation; this is not a new
runtime validation of every other subsystem. Earlier component checks remain in
the [camera phone report](2026-12-09-camera-halsensor-phone.md).
Private installation logs, Boot rollback and redacted status are in the local
release directory under `phone-install/`. Personal media and raw logs are not
committed.

Local release directory: workspace `releases/2026-12-09-camera-alps/`, containing
the ZIP, `SHA256SUMS`, archive verification JSON, critical comparison, build log
and verification tools. Previous generated Boot/HAL/property files were saved
before rebuilding. Original stock rollback binaries remain private. No push was
performed for this build-integration commit/report.
