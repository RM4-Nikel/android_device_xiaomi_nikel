# Nikel image format wire contract

Compile probe.c as an Android PIE for ARM/ARM64 with libdl. Run it on the phone
with exactly one library pathname, in a separate process per stock/candidate.
It queries all 34 known stock format IDs: plane count, image/plane bpp, plane
width at 1024 and height at 16, plus the JPEG string mapping. Normalize CRLF
and compare stdout byte-for-byte with stock-nikel.txt and the actual phone's
saved working library. The regression is STA_BYTE 0x118/8 bpp and JPEG 0x115.
No camera buffer is allocated by the probe; heap lifecycle needs camera tests.

stock-format/ImageFormat.h is a scoped view of the existing ALPS header with
Nikel's wire IDs. It is force-included only by explicitly opted-in candidate recipes; inspect
compiler dependency files to confirm that each selected ABI uses this view. The shared HAL header and protected B6 providers remain unchanged.
ALPS-only unpacked Bayer/RGB48 helpers are not registered as stock formats;
their non-wire private constants do not advertise new hardware support.
Review numeric IDs for future source modules before promotion: export matching
alone cannot detect this mismatch. This test is not complete private ABI proof.
