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
performed. The user confirmed both ordinary cameras, saved photos/video,
Gallery display/playback with sound, and camera UI rotation. Both new ARM
libraries are mapped in mediaserver. Three further ordinary-camera reopen
cycles succeeded; mediaserver stayed PID 359, no new tombstones or fatal/linker
matches were found, and the fresh preview log had no error matches for the two
candidate tags. No new source correction was required.

The first detached logcat did not survive its ADB shell. A replacement started
with setsid was verified running and its log retrieved; buffered logs cover the
available user-test interval, and a foreground host logger covers the three
subsequent preview cycles. This is not a claim of uninterrupted logging of the
whole manual test. Existing codec buffer/GuiExt/FreeBuffer, audio timestamp and
BWC warnings were recorded; successful user playback does not mean those
unrelated warnings were fixed.

The pair remains installed after this ordinary-camera workflow check. ARM64
only has dlopen/dlclose coverage, not a 64-bit camera capture. UI rotation is
not proof of all internal sensor-listener callbacks; EXIF byte/tag conformance
and extended lifetime/leak tests remain separate work. Hidden ARM64 destructor
review is not declared complete. Private logs and actual-phone restore scripts
remain in the local phone-tests session. Exact hashes are in the preflight JSON.
