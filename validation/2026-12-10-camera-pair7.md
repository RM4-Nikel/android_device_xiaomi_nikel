# Camera pair 7: device1 and camera3 utilities — 2026-12-10

libcam.device1 and libcam3_utils were built for ARM/ARM64 in the isolated
out-nikel-exif-candidate directory with batch7/batch6 enabled. Commit 3d453ba
opts both recipes into the scoped stock-format view. No direct shifted-format
constant references were found in their translation units, but all 24 compiler
dependency files (5 device + 7 utility per ABI) confirm the same wire-format
header for their shared inline interfaces. Shared HAL SDK and B6 data stay intact.

All required consumer and strong imports/dependencies resolve. Inspected virtual
table sizes and named slot order match stock. Factory strings/exports and default
canonical device-library names match stock. Both candidate ABI pairs passed
RTLD_NOW dlopen/dlclose on the phone before installation. Known device1 ARM64
and stream-utils ARM/ARM64 hidden instruction signature differences remain;
these checks do not prove full private layout, method or fence/lifetime behavior.

Actual installed copies of all four target files were saved locally and on the
phone and SHA-256 verified; an exact restore-pair.sh is retained. Candidates
were canonicalized without changing inspected ELF contracts, installed with
root:root/0644/system_file, and hash-verified again after reboot. Android completed
boot, mediaserver PID 359 was running, system read-only and SELinux Enforcing.
No new tombstone or boot fatal/missing-symbol/LSC-stride error appeared. All eight
files from the previous wire-format correction and both Gallery-fix library
hashes remain unchanged. All 20 protected vendor baseline hashes match.

## Phone result

A setsid rotating phone logcat was verified running before the manual workflow,
retrieved with both retained files and stopped afterward. The user confirmed
both cameras and photo/video operation after the requested focus, switching,
Gallery/zoom, playback/audio and optional resolution checks. Both new ARM
libraries are mapped in mediaserver. Three further ordinary-camera reopen
cycles passed; mediaserver stayed PID 359, no new tombstone or fatal/missing
symbol match appeared, and all installed candidate hashes still match.

The broad error-text filter initially flagged streambuf warnings: 161 in the
retained phone logs and 22 in the fresh preview-cycle log. All are WARN messages
for producer release without USED, status 0x8:0x8; no other candidate-tag error
matched. The same message occurs 112 times in the previous pair6 log while
cam3_utils was stock, and both saved pre-pair7 cam3_utils files match vendor
stock hashes. StreamBuffers.cpp marks unproduced content ERROR and documents
flush/cancel as a possible cause. The message and behavior were preserved,
not silenced. These baseline warnings do not prove complete healthy buffer
ownership or full race/leak/fence behavior. The reviewed result records this
classification instead of presenting the raw grep matches as new regressions.

This validates the ordinary 32-bit camera workflow and repeated HAL1 client
open/close. It does not validate every v3 graph/fence/flush path, complete HAL3
sessions, ARM64 capture/allocation, or full hidden-method/private-layout ABI.
ARM64 coverage is loader/unloader only. No additional implementation defect
requiring a source patch was demonstrated by this trial.

Both candidates stay installed with exact rollback copies. Protected tuning,
metadata providers, calibration/OTP, Boot, recovery and user data were not
modified. No ZIP/product-selection change or push was performed. Private logs
and actual-phone rollback copies remain in the local session.
