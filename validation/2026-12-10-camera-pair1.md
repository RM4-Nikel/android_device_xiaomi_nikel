# Phone trial 1: libcamdrv_imem + libcam1_utils — 2026-12-10

The two source candidates were installed as a single trial for both ARM and ARM64 on the attached Nikel, LineageOS 13.0/userdebug. This was an explicit installation request following the offline candidate work. Only the four system library files were replaced. Data, B6 tuning, metadata/OTP, Boot and recovery were not changed.

Actual current phone files were saved locally and under the session directory in /data/local/tmp before installation; every original and staged file was hash-verified. The session includes a restore script for those exact files. Installation used temporary files on system, root:root/0644 and system_file SELinux context. Hashes were verified before and after reboot; system was returned read-only and SELinux remains Enforcing.

Android booted normally. Mediaserver PID 353 stayed unchanged through the test. Its maps confirm loading the new /system/lib versions. The user confirmed ordinary rear/front camera operation, photo saving and video saving/playback after the requested preview/focus/switching/audio checks. Three additional force-stop/reopen preview cycles succeeded without media restart, allocator/transform errors or new tombstones.

ARM64 libraries passed an actual on-phone RTLD_NOW dlopen/dlclose probe. The camera service is 32-bit; this is not an ARM64 allocation/capture validation.

No fatal/linker/allocator matches were found in the available camera ring buffers after user tests. A planned background phone logger did not survive; this is recorded rather than claimed as continuous logging. A subsequent host-side live log covered the three preview reopen cycles. It contained two WVMExtractor messages about absent optional libwvm.so, preserved separately. They are not imports of the changed camera libraries, no WVM file was changed, and the user's ordinary video playback passed. No unrelated DRM or SELinux policy fix was applied. Launch logs also contained media/system_server socket AVCs and a shell tombstone-directory denial; neither was treated as a demonstrated regression of these libraries.

The pair is left installed for continued testing. Original-phone backups are retained; no ROM ZIP/product selection or GitHub push was done. The companion JSON records exact original/candidate hashes and test scope. This co-test does not isolate either library's behavior beyond the tested camera workflow and does not prove leak-free operation.
