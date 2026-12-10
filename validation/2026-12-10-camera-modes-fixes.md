# Advanced capture fixes: first implementation

2026-12-10. Follow-up to the [failing mode checks](2026-12-10-camera-modes.md).

## MFLL factory selection

Commit a6f4b20 aligns libcam.legacypipeline MTKCAM_HAVE_MFB_SUPPORT with
NIKEL_CAMADAPTER_MFLL. Previously the adapter enabled MFLL but the legacy pipeline
used MFB=0, selecting the generic MFCNode factory that returns NULL. ALPS already
contains a real MfllNode factory in the installed source libcam3_hwnode; no dummy
factory or replacement blending algorithm is needed. Both newly built
PipelineBuilderMFC objects reference MfllNode::createInstance, and both installed
HWNode libraries export that exact symbol. A checked node/actor guard rejects an
unavailable factory before actor initialization.

## Preview pause locking

Commit 2dc0397 releases the pause-control mutex before submitting settings or
requests to the pipeline. A blocked P1 queue can therefore no longer prevent
pausePipeline from acquiring that mutex. Empty paused destination streams wait
on the condition and re-read state after wake; explicit request streams retain
priority. This change addresses the observed mutex dependency, but does not by
itself prove all P1 backpressure or advanced capture issues resolved.

The host regression harness runs the actual three request-thread methods with
ASan/UBSan and a deliberately blocked pipeline submit. Current code passes pause,
resume, destination selection and empty-stream wake checks. The previous method
fails the same blocked-submit pause check.

## Build and installation

The original 47 candidate library targets built successfully for ARM32 and
ARM64 with NIKEL_CAMADAPTER_MFLL=1 and NIKEL_CAMERA_SOURCE_3A=true. Only the two
libcam.legacypipeline.so files were installed in this session. Canonical SONAME
conversion preserves imports, exports, dependencies and virtual-table contents.
Both candidates pass RTLD_NOW loading against the currently installed source
stack, and installed SHA-1 hashes match local candidates.

Actual previous legacy pipeline, HWNode and camadapter files for both ABI are
saved and hash-verified in the private phone-test session. No B6 tuning, metadata
provider, kernel OTP, Boot, recovery or user data was changed. System was restored
to read-only after replacement.

## Runtime status

The first diagnostic activity returned activity_paused after 48 ms while the
screen was locked, before capture. This is not an MFLL result. The temporary
force property was restored immediately. Await unlocked-device retries of MFLL,
HHT and HDR, with native backend/frame-count evidence plus decoded JPEG checks.
Advanced modes remain unvalidated. No ZIP or GitHub push was performed.

## Unlocked-device retries

Commit 5f9bd16 corrects a second independent failure: single-result HDR, ZSD HDR,
MFLL, ZSD MFLL and stock HHT previously used MTK extended image callbacks, which
CM13 CameraClient does not dispatch as the standard API1 JPEG callback. These
single-image modes now use standard JPEG delivery. Engineering mode and other
multi-result vendor modes retain extended callbacks. An extracted-method host
regression checks both policies. Camadapter rebuilt and passed RTLD_NOW loading
for both ABI before replacing only those two files, with hash checks and saved
originals.

On ARM32, forced MFLL now completes: four inputs reach the real MfllNode and
stock MFLL backend, generateOutputYuv completes, JPEG encoding completes and the
application receives its JPEG callback. The saved 690,276-byte 2560x1920 JPEG
fully decodes. Probe elapsed time: 8,139 ms. The temporary force property was
restored. This validates this MFLL capture path, not automatic policy, ARM64
hardware capture or comparative image quality.

HHT now passes pausePipeline but fails at RAW acquisition. A clean mediaserver
repeat confirms that ZSD preview cannot start P1: dual_cal_pmx_sel_0 line 1374
rejects PDO offset + width against stride (DUAL_MESSAGE_INVALID_PDO_STRIDE_ERROR),
then runTwinMain and P1 hardwareOps_start fail. ZsdSelector has no frames and
getSelectorData times out. This is not fixed by the callback change. Keep the
existing B6 tuning and investigate PDO/statistics configuration rather than
bypassing Twin validation or claiming successful HHT blending.

Explicit non-ZSD HDR now has a precise failure: forceStopAndCleanPreview returns,
MorphoHdrShot is created, but beginCapture cannot find the RAW StreamBufferProvider
in the ConsumerContainer. Current reconstructed Morpho capture requires a live
ZSD RAW provider; non-ZSD routing needs a real capture-source implementation.
No HDR JPEG was produced. Both HDR and HHT report 90-second client timeouts.

Results and raw logs are retained privately. The diagnostic APK was removed after
pulling its results; all logcat processes matching this exact session's remote
log path were stopped. Temporary properties were restored. Media was restarted
for normal-camera control. SELinux remains Enforcing and /system read-only.
B6 tuning, metadata provider, OTP, Boot and recovery remain untouched.
