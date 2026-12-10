# Morpho HDR from the sensor without ZSD

2026-12-11. Previous status: [PDAF and ZSD modes](2026-12-10-camera-pdaf-contract.md).

## Implementation

Commit f190e9e adds a separate non-ZSD capture branch for shot 0x6. After the
adapter stops preview, this branch builds a real sensor P1/P2 capture pipeline
instead of querying a nonexistent ZSD RAW consumer. Sensor size, frame rate,
pixel mode, IMGO format and aligned stride come from HwInfoHelper. Full RAW,
NV21 and thumbnail streams feed the existing Morpho HDR and EXIF/JPEG stages.
No normal-shot substitution or alternate HDR algorithm is used.

Expected frame bookkeeping is registered before submitting asynchronous work.
P1 application metadata joins P2 results; only the existing complete set of
images and metadata can trigger the encoding future. Source-count, task and
buffer cleanup execute on successful capture and failures. The ZSD branch
remains separate. Host tests exercise the actual orchestration and callbacks,
including 1-3 requests, failed RAW/3A/pipeline providers, submission/encoder
failure, repeated/late callbacks and concurrent completion using ASan/UBSan.
The existing ZSD HDR/HHT capture-command checks also pass.

## First device failure and fixes

The initial candidate lacked required ScenarioControl. Builder creation failed,
then LegacyPipelineCapture::onLastStrongRef dereferenced an unset result
processor during partial teardown. The first device run therefore crashed
mediaserver and returned camera_error_100; it is not a successful HDR check.
Commit 1134f5d supplies the capture ScenarioControl as in the ALPS sensor-capture
implementation. Commit 7218048 guards unset processors/providers in partial
capture cleanup. Its extracted-method test covers incomplete construction,
null providers and repeated teardown.

Both affected libraries rebuilt for ARM32/ARM64 and were installed with previous
working camadapter/legacy files saved and hash-verified for rollback. The first
combined validation helper erroneously continued after an ARM64 sequential
load/unload failure; its runner was corrected to reject any output other than
exact OK and use a fresh process per library. Each new camadapter and legacy
library passes isolated RTLD_NOW loading in both ABI. An A/B run with the saved,
unmodified working ARM64 pair also reproduces the sequential helper crash after
OK 1. This distinguishes that pre-existing load/unload sequence from the new HDR
capture path; it does not establish a general ARM64 runtime camera pass.

## Device checks

The diagnostic explicitly requests scene hdr and zsd-mode off and verifies both
scene readback, recorded ZSD-off readback and selected native path. The corrected first capture reports
sensor P1 -> P2 (non-ZSD), three-frame Morpho HDR backend result 1, followed by a
real application JPEG callback. The 697563-byte JPEG fully decodes at 2560x1920;
its transfer SHA-1 matches the phone. A second capture also returned a JPEG,
702072 bytes. Requested exposure times differ; these request values alone do
not establish measured sensor exposure ratios or comparative HDR image quality.
Repeated JPEG validation and ZSD/HHT/MFLL/ordinary-app controls follow below.

B6 tuning, stock metadata provider, kernel OTP, Boot and recovery are retained.
Raw images and parameter dumps remain in the private local phone-test folder.
No ROM ZIP or GitHub push is included in this task.

## Final controls

| Mode | Capture time | JPEG bytes | Result |
| --- | --- | --- | --- |
| Non-ZSD HDR first corrected run | 8577 ms | 697563 | three-frame Morpho result 1 |
| Non-ZSD HDR repeat | 7563 ms | 702072 | three-frame Morpho result 1 |
| ZSD HDR control | 9065 ms | 709075 | success |
| HHT control | 6484 ms | 528763 | success |
| Forced MFLL control | 8851 ms | 689022 | success |

All five JPEGs fully decode at 2560x1920 and their transferred SHA-1 values match
the phone. Ordinary Camera also saved two fully decoded JPEGs (1150046 bytes at
1920x2560 and 1122140 bytes at 2560x1920). This is a saved-file/control check, not
a user visual assessment of focus, HDR quality or both-camera video regression.
Only main-camera ARM32 native advanced capture was exercised; ARM64 is built
and individually loader-checked. The earlier ordinary Camera UI HDR-toggle mapping
is unchanged: the native diagnostic explicitly requests scene hdr. Do not infer
that every UI HDR control now selects this native path.

The corrected media process remains PID 14822 across the repeated HDR/ZSD/HHT/
MFLL and ordinary-app controls. Earlier first-candidate and isolated-loader
crashes are retained in the log and distinguished by PID. All 12 protected stock
ABI files still match the prior preserved baseline. The temporary MFLL force
property was restored with readback, the session logger stopped and pulled,
and the diagnostic APK removed after saving its results. SELinux is Enforcing
and /system read-only. Camadapter and legacy pipeline remain installed in both
ABI; saved previous working versions allow rollback. No ZIP or push was done.
