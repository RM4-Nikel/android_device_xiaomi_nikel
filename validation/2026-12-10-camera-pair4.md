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

A setsid phone logcat was verified running and writing before the manual check.
Both cameras, photo/video/Gallery, focus/switching and any available effects
still need confirmation at this checkpoint. ARM64 loading is not a 64-bit
capture test. No ZIP was built and no push was made. Exact file hashes are in
the preflight JSON; private logs and actual-phone backups remain locally.
