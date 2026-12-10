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

## Phone result and limits

The user confirmed both cameras, photo/video saving and operation after the
requested focus/switching, Gallery opening/zoom and playback checks. Three
subsequent ordinary-camera reopen cycles passed. Mediaserver stayed PID 358,
no new tombstone or fatal/missing-symbol match appeared, and candidate-tag
error checks in the available phone/preview logs were clear. Both installed
ABIs still match the candidate hashes. The rotating phone log was stopped and
its files preserved locally after the test.

libcam.utils is mapped in the active 32-bit mediaserver and participates in
this ordinary-camera workflow. libeffecthal.jpg was not mapped there at the
collected checkpoints, and no JPEG-effect tag execution was observed. Therefore
its direct SDK/effect encode path is NOT phone-validated by these ordinary
photos. It has both-ABI build/import/dlopen coverage and the host bounds-test
coverage described above. ARM64 capture, full SDK JPEG/thumbnail encoding,
hidden destructors, callback leak/race behavior and prolonged workloads remain
separate validation work. Both files are left installed for further testing.
No additional phone-triggered source correction was necessary.

Private logs and rollback copies remain in the local phone-tests session. No
ZIP was built, production product selection was not changed and no push was made.
