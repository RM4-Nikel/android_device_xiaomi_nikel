# Camera pair 4: hardware utils and effect base — 2026-12-10

libcam_hwutils and libeffecthal.base built for ARM/ARM64 from the prepared ALPS
batch3 recipes in out-nikel-exif-candidate. No new source correction was needed.
Both libraries retain required stock consumer imports; strong imports and
DT_NEEDED dependencies resolve. Canonical SONAME copies preserve the inspected
ELF contracts. Both ABI pairs passed RTLD_NOW dlopen/dlclose on the phone before
installation. libeffecthal.base inspected slots match; libcam_hwutils retains
the previously documented ARM64 AutoCPTLog hidden destructor signature difference.
This is not a claim of full private-layout or hidden-method equivalence.

Actual phone copies of all four files were saved locally and on the phone,
SHA-256 verified, with an exact restore-pair.sh procedure. Installation used
root:root/0644 and system_file contexts. Hashes match after reboot; Android
completed boot, mediaserver PID 351 was running, SELinux Enforcing, system
read-only. Initial buffered logs have no fatal/missing-symbol matches. Both
Gallery-fix libstagefright hashes and all twelve previous camera-pair file
hashes remain unchanged. B6 tuning, metadata providers, kernel OTP, Boot and
recovery were not changed; all 20 protected vendor-baseline hashes match.

A setsid phone logcat was verified running and writing before the manual check,
retrieved after the checks and then stopped. The user confirmed both cameras,
photo/video operation and replied that everything worked after the requested
focus, switching, saving and Gallery playback checks. Both new ARM libraries
are mapped in mediaserver. Three further ordinary-camera reopen cycles passed;
mediaserver remained PID 351, no new tombstones or fatal/missing-symbol matches
appeared, and no candidate-tag errors were found in the collected phone log or
the fresh foreground preview log. No new source correction was needed.

This is ordinary-camera workflow validation, not proof of all effect Binder
transactions or specific image filters: no named effect was separately confirmed.
ARM64 coverage is dlopen/dlclose, not a 64-bit capture. Extended memory lifetime,
private layouts and the ARM64 hidden destructor remain separately reviewable.
The pair stays installed. No ZIP was built and no push was made. Exact hashes
are in the preflight JSON; private logs and actual-phone backups remain locally.
