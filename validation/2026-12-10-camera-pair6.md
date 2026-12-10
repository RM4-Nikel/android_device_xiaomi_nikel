# Camera pair 6: image-buffer utils and platform — 2026-12-10

Built libcam_utils and libcam_platform from batch2/batch7 for ARM and ARM64.
Initial import/dependency checks and both-ABI dlopen passed; the platform's
embedded canonical device libraries and factory names match stock. Hidden
ImageBufferHeap/format and PlatformEntry signatures still need separate full
review. No missing required import or named virtual slot/size mismatch was found.

## Observed failure and numeric ABI fix

The initial phone trial was not successful: mediaserver crashed during legacy
camera metadata initialization/teardown. The saved tombstone points to stock
LscImgBuf::getPhyAddr/freeBuf. Its log identifies the cause: the stock 3A asks
for a 1024x16 STA_BYTE buffer with 1024-byte stride, but the candidate interprets
format 0x118 as 16-bit unpacked Bayer, rejects the stride, then stock cleanup
dereferences the missing image buffer. Several pre-fix tombstones were retained.
No stock 3A binary, B6 tuning, provider metadata or OTP was patched to hide this.

A native dump of the actual saved stock libcam_utils established the 34-format
wire map: JPEG=0x115 and STA_BYTE=0x118. ALPS inserts unpacked Bayer/RGB48 IDs
before these codes. Commit ed3455d introduces a scoped stock-format header,
force-included for libcam_utils, libcam.feature_utils and libeffecthal.jpg.
The latter two previously installed source libraries also compare/pass JPEG IDs,
so both ABIs were rebuilt and replaced together to avoid a mixed numeric ABI.
Their actual pre-correction files were additionally backed up and hash-verified.
ALPS-only unpacked Bayer/RGB48 helpers have private unregistered constants; the
map does not advertise them as Nikel hardware support. Shared HAL SDK/B6 headers
and all protected vendor baseline files remain unchanged. The earlier JPEG
footer bounds fix remains in place.

## Corrected preflight and installation

All four modules built for both ABIs. Full required-consumer/strong dependency
checks passed, and inspected named virtual slots/table sizes match. Both ABI
sets passed dlopen/dlclose. The regression probe compared all 34 stock formats'
plane counts, image/plane bpp, 1024-wide/16-high plane geometry and JPEG string
mapping against the saved stock library; ARM and ARM64 match byte-for-byte.
These are primitive format queries, not full buffer/64-bit capture validation.

All eight files have actual-phone rollback copies on host and phone and an
updated restore procedure. Corrected file hashes match after reboot, ownership
root:root/0644, system_file context; system read-only, SELinux Enforcing. Android
completed boot, mediaserver PID 354 was running. No new tombstone relative to
the pre-correction snapshot and no LSC stride/heap creation error appeared in
the corrected boot log. Gallery thumbnail fixes remain installed. A transient
USB loss delayed installation until the user reconnected; it did not apply a
partial correction. A separate fixed-version phone logger was verified running.

At this checkpoint the ordinary-camera user workflow remains pending. Private
logs/tombstones and restore copies stay locally. No ROM ZIP, production product
selection change or GitHub push was made.
