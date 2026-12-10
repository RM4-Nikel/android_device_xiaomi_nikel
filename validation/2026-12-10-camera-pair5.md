# Camera pair 5: common utils and JPEG effect — 2026-12-10

libcam.utils and libeffecthal.jpg were built for ARM/ARM64 from the prepared
ALPS remaining/batch4 recipes in out-nikel-exif-candidate. Common utils provides
the framework callback thread and the included camera utility archives. JPEG
effect uses the current EXIF, image buffer and effect dependencies; no B6 tuning,
metadata provider, calibration/NVRAM or kernel OTP source was substituted.

## JPEG buffer correction

Source review found SDKcreateJpegImg checked payload length against the entire
destination without reserving the camera3_jpeg_blob at its end. A nearly full
payload could overlap the footer; the previous total also used signed int
arithmetic. Commit 4948839 reserves sizeof(camera3_jpeg_blob) and checks each
length by subtracting remaining space before copies. The guard handles invalid
destination width and cannot wrap its sum. Public signatures and class layouts
are unchanged. Provenance retains the original source hash and an adapted hash.
The native boundary regression test passed with ASan/UBSan, including exact-fit,
one-byte-short, footer-only and SIZE_MAX cases. This tests the capacity guard,
not a full hardware JPEG encoder or every allocation/error path.

## Preflight and installation

The initial full vendor-consumer/dependency check found no missing strong or
consumer imports. After the fix, both ABIs rebuilt and final exports, imports,
DT_NEEDED, ELF class and SONAME remained unchanged; virtual table sizes and
named slots were retained. The previously noted ARM64 Mhal_jpg/SDK_jpg hidden
destructor signatures still require separate review. Canonical SONAME copies
preserve the inspected contracts. Both ABI pairs passed RTLD_NOW dlopen/dlclose
on the phone before installation; this is not complete runtime ABI validation.

Actual current phone copies were saved locally and on the phone, SHA-256
verified, with an exact restore-pair.sh procedure. All four candidates were
installed root:root/0644 with system_file contexts and verified after reboot.
Android completed boot; mediaserver PID 358 was running, SELinux Enforcing,
system read-only. Both Gallery-fix library hashes and the sixteen prior
camera-pair hashes remain unchanged. All 20 protected vendor baseline hashes
match. Boot, recovery and user data were not modified. A setsid rotating phone
logcat was verified running before the manual check.

At this checkpoint, both-camera photo/video/Gallery tests remain pending.
Private logs and rollback copies are in the local phone-tests session. No ZIP
was built, production product selection was not changed and no push was made.
