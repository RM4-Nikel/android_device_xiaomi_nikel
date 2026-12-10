# Nikel PDAF boundary and ZSD RAW startup

2026-12-10. Follow-up to [advanced capture fixes](2026-12-10-camera-modes-fixes.md).

## Root cause and correction

The stock B6 libcameracustom GetPDBuf_Type returns 5 for main sensor 0x30c8.
ALPS expected EPDBuf_PDO=0x11, so its PD manager logged an undefined buffer type,
never created the real custom PD buffer manager and never programmed PDO.
The statistics controller independently enabled PDO based on sensor capability.
Twin correctly rejected its zero/uninitialized stride; disabling that validation
would hide a real invalid DMA configuration.

Commit a49ee6a restores the stock ordinal enum (VC 1, VC Open 2, RAW 3, RAW Open 4,
PDO 5, PDO Open 6), replaces ALPS open-type bit tests with explicit classification,
and restores the 40-byte SPDProfile_t layout passed to stock custom code. Both
stock PDMgr implementations copy 40 bytes, inspect sensor type at profile offset
12 and gate PDO at value 5. Stock custom IsSupport reads ZSD at offset 8; the
frontal-binning check reads offset 36. Stock custom exports/vtables were inspected
for both ABI. Existing real sensor factory and algorithm are retained.

The scoped compatibility header is selected by actual pd_mgr dependencies for
ARM32 and ARM64. Final unstripped DWARF definitions agree on size 40 and all field
offsets. The cross-GCC layout check and open-type classification check pass.
The six next-library targets built successfully in both ABI; only source 3A was
replaced. Both 3A candidates passed RTLD_NOW loading and installed hash checks.
Actual previous source 3A/camadapter files are saved privately for rollback.

## Initial device results

With corrected 3A, configPdoHW reports real BPCI/PDO geometry: BPCI 7679/0,
PDO 519/575, TG width 4208, bit depth 10, valid allocated buffer. The old undefined
type and Twin startup failure no longer block the tested ZSD capture.

HHT selected three capture requests and returned a 533,228-byte JPEG after
7,319 ms. The 2560x1920 file fully decodes. ZSD HDR then returned a 717,679-byte
2560x1920 JPEG after 8,731 ms. These initial checks exercised ARM32 hardware;
ARM64 is built/loader-checked. Backend-result logging and repeated controls
are recorded below after their completion.

Non-ZSD HDR is a separate unresolved path: reconstructed MorphoHdrShot expects
a live ZSD RAW provider, which ordinary capture has already stopped. The new
hdr-zsd diagnostic explicitly requests ZSD and checks readback; its result must
not be presented as a fix for hdr with ZSD off. No alternate algorithm or normal
capture is silently substituted for Morpho HDR.

B6 tuning, stock metadata provider and kernel OTP are retained. No ROM ZIP,
Boot/recovery replacement or GitHub push is part of this session. Raw photographs,
parameter dumps and device logs stay outside Git in the private phone-test folder.

## Repeated backend checks and cleanup

Commit 6c0c90b adds backend/frame-count status and logs the modified exposure
packet rather than the unchanged base packet. Both camadapter ABI were rebuilt,
loader-checked and installed. The actual source-boundary header dependency audit
also passes after the 3A rebuild.

| Test | Backend proof | Saved JPEG |
| --- | --- | --- |
| HHT repeat | MorphoHhtShot, PhotoSolid_Function, frames=3, result=0 | 530935 bytes, 2560x1920, 7304 ms |
| ZSD HDR repeat | MorphoHdrShot, HDR_Function, frames=3, result=1 | 703515 bytes, 2560x1920, 8510 ms |
| Forced MFLL regression | MfllShot, real MFLL pipeline retained | 688061 bytes, 2560x1920, 7737 ms |
| Ordinary Camera control | NormalShot and real JPEG callback | 677888 bytes, 1920x2560 |

HDR submitted modified exposure times 89998, 142862 and 31819 at gain 16384.
These are request values; they do not by themselves prove actual sensor exposure
ratios or comparative HDR image quality. All repeated diagnostic JPEGs fully
decode and their transfer SHA-1 matches the phone. The ordinary app control JPEG
also fully decodes. Front-camera/video visual controls remain for the user.

All 12 protected stock ABI file hashes match the preserved baseline. Temporary
AF-debug/MFLL properties were restored with readback, this session's own logger
was stopped, logs/results were pulled, and the separate diagnostic APK removed.
The ordinary Camera app was opened after a media restart. System remains
read-only and SELinux Enforcing. New files stay installed with previous working
copies retained for rollback. Non-ZSD HDR remains the next implementation task.
