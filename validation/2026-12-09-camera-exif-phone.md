# ALPS EXIF controlled phone test — 2026-12-09

The separately enabled canonical `libcam.exif.so` variant built for both ABIs
and passed the same static export/import/six-vtable checks as the isolated
candidate. `0c9f660` adds the runtime build flag and copy overrides; `fd9edd8`
adds a reversible hash-checked recovery installer. Default products still use
stock EXIF; no new full ZIP or push was performed.

## Installation and preservation

Both stock EXIF and EXIF v3 libraries were read from Android and verified against
vendor originals before installation. They remain in private rollback storage.
TWRP 3.2.1-1 installed only lib/lib64 libcam.exif.so, verifying ownership, mode,
SELinux file context and pre/post hashes. Data and Boot were not changed.
All 12 protected runtime files remained byte-identical before/after installation
and after photo tests: both ABIs of halsensor, private B6 metadata provider,
libcameracustom, libcam.metadata, libcam.metadataprovider and EXIF v3.
Kernel OTP, 3A and B6 tuning were untouched.

Installed hashes, also read back successfully from Android:

- ARM32: `bdd2091b08e1be869a4e9bd1b8a18c002881cc44b74127fb674bb0a8d9952332`.
- ARM64: `7b2339c603fc27a84bf1867bb640452dddbdba05a779f81012ca0106a5d0b9e0`.

## Ordinary Camera results

Android completed boot on e49de68b7e, with SELinux Enforcing. The user tested
ordinary Camera, not the diagnostic probe. Three files timestamped after this
boot were decoded and parsed locally; personal images and location data are
not included in the public report.

| Capture | JPEG / EXIF dimensions | ISO | Exposure | Aperture / focal length |
| --- | --- | ---: | --- | --- |
| Rear photo | 4160x3120 / same | 371 | 0.029996 s | f/2, 3.5 mm |
| Front portrait photo | 1920x2560 / same | 221 | 0.030008 s | f/2, 3.5 mm |
| Video snapshot | 1920x1088 / 1920x1080 | 863 | 0.033329 s | f/2, 3.5 mm |

All JPEGs fully decoded, make/model are Xiaomi/Redmi Note 4, timestamps are
present and no stock reference EXIF tag IDs are missing. Two quirks were checked
against older ordinary-Camera files generated with stock EXIF: front portrait
Orientation=0 and video-snapshot encoded height 1088 versus EXIF height 1080.
Both already exist with stock; no orientation or dimension fix is claimed.
Rear orientation is 1. Different ISO/exposure values reflect different captures,
not an equal-light comparison.

SurfaceFlinger PID 335, mediaserver PID 349 and system_server PID 815 stayed
unchanged from boot through the tests. The final captured log contained zero
Fatal signal, FATAL EXCEPTION, unresolved-symbol or dlopen-failure messages.
This does not imply all platform warnings are eliminated. The installed ARM64
file is statically verified; actual execution of both ABI paths was not proven.
No new EXIF regression was found in these tests; video decoding/audio and all
camera modes are not independently revalidated by this photo/EXIF check.

## Evidence and current state

ALPS EXIF remains installed. Stock rollback is retained under private workspace
`camera-research/2026-12-09-exif-phone/rollback/`. Other evidence there includes
install.log, compatibility.json, Android readback, protected-runtime hashes,
photo-validation.json, phone-validation.json and raw logs/photos. Only the
redacted validation summary is committed. Original working copies can be restored
through TWRP; no root/security weakening was needed in Android.
