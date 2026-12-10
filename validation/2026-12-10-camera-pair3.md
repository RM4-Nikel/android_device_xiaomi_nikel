# Camera pair 3: EXIF v3 and sensor listener — 2026-12-10

libcam.exif.v3 and libcam.utils.sensorlistener were built from the prepared ALPS
sources for ARM and ARM64 in out-nikel-exif-candidate. The existing candidate
recipes required no new source correction. Both required-import/dependency
checks passed. Canonical SONAME copies preserve exports, imports, dependencies
and virtual tables. Both ABI pairs passed RTLD_NOW dlopen/dlclose on the phone
before installation. These checks do not establish full hidden ABI equivalence:
the previously documented ARM64 private destructor signatures differ at
PC-relative instructions (ExifIdMap and SensorListenerImpThread).

The actual four installed phone files were saved locally and on the phone,
with SHA-256 verification. A restore-pair.sh script retains their exact restore
procedure. All four source candidates were installed with root:root/0644 and
system_file contexts, hash-verified again after reboot. Android completed boot;
mediaserver PID 359 was running, SELinux Enforcing and system read-only. No
new tombstones appeared. Both libstagefright files still match the Gallery
thumbnail fix. The initial boot buffer includes optional missing libwvm.so and
a WebView reserved-address-space warning; no camera-candidate missing symbol
or fatal signal was found. These unrelated messages are not claimed fixed.

B6 tuning, static metadata providers, kernel OTP, Boot and recovery were not
modified. Previous camera candidates remain installed; no new ZIP or push was
performed. A rotating logcat capture was started on the phone before the user
workflow check. Both cameras, photo/EXIF, sensor-driven rotation, video and
Gallery playback still need manual confirmation for this pair; this report is
an installation checkpoint, not a full runtime pass. Backups and private logs
remain in the local phone-tests session. Exact hashes are in the preflight JSON.
