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
