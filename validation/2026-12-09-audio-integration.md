# ALPS primary audio integration and private tuning paths — 2026-12-09

## Source product selection

The candidate and ordinary audio.primary.mt6797 now include the same module.mk.
NIKEL_BUILD_AUDIO_FROM_SOURCE defaults to NIKEL_BUILD_ALPS_LIBRARIES; explicit
false keeps stock primary audio available. Private tuning defaults to the same
source-primary flag. Matching stock parser/settings implementations stay selected.
Product-variable checks confirm the ordinary source HAL and both private parser
install-copy targets are selected, competing vendor copies are filtered out,
and explicit false flags retain all four original vendor copy rules. A
contradictory private-stock-parser/source-support-library selection is rejected.

Four HAL targets (ordinary/candidate, both ABIs) and both parser install-copy
targets built in 61 seconds. Their dynamic symbol sets match the phone-validated
candidate. Both real stock ABIs passed tests proving the generated parser changes
only the two bounded .rodata literals; all other sections and ELF headers match.
Tampered inputs and wrong ABIs are rejected; original vendor files are untouched.

## Watcher failure and correction

The existing parser retried inotify_add_watch once a second. Creating its missing
external b6a folder did not help: FUSE reported root:sdcard_rw mode 0771, so the
media UID still lacked directory read permission. The two custom-directory
literals are now redirected to private media-owned paths; see
[implementation and inputs](../audio/parser/README.md).
No code, factory profile, NVRAM routine, support-library version or SELinux allow
rule changed. The temporary empty shared-storage diagnostic folder was removed.

Boot built in 37 seconds, 9854976 bytes, SHA256:
cf691a6ae61f00877211db912b3132d620046f2d259bb2986b382664628b7f1a.
verify-boot.py passed with the existing step-resume kernel and appended DTB.
Comparing all 49 CPIO entries against the previous a223ce8e Boot found exactly one
changed file: init.mt6797.rc, containing private-directory setup. Kernel, policy,
file_contexts, default properties and all other ramdisk files remain identical.
The build incremental matches the phone: eb4f5f61d8.

## Installed files and rollback

TWRP 3.2.1-1 preserved raw Boot and all four current libraries before replacement.
The ordinary HAL, both parser copies and matching Boot were installed with
byte-verified readback; library mode 0644 and existing system_file labels were
retained. No Data wipe, partition calibration write, support-library recompilation
or persistent security change was performed.

| Artifact | SHA256 |
|---|---|
| ARM32 primary | c18e54d85973bcff9bca61957a41f6110ef305b68c93c346d527e0a60edd2254 |
| ARM64 primary | ddefa1308fc427fe0cd5569f8d297e6b4d9623c6aac2b894b98b359a5366ce59 |
| ARM32 parser | 369e83f6e87932134e2888bfa949c9bfcd63e88a04b1f32b2b274234639669ae |
| ARM64 parser | 4f09bfb7b712704ea8a2da0a2cf4e2c5a4844c980ce59d1294973903d4715a82 |

Private evidence: /home/ma3axata/nikel-validation/2026-12-09/audio-integration/.
rollback/ contains the pre-change Boot and libraries plus SHA256SUMS; candidate/
and installed/ identify the new files. Previously saved NVRAM/nvdata backups
remain available in the earlier audio runtime checkpoint.

## Confirmed runtime checks

Android boot completed, mediaserver PID 355, Enforcing, ro.nikel.power_hal=1.
The first-boot and subsequent six-second speaker-test logs contain zero watcher
retries and zero fatal signals. AudioTrack played 96000 samples with matching
playback-head count after removing the external diagnostic directory.
The user confirmed clean speaker audio, an audible incoming ringtone, two-way
call audio and no post-call hang. The captured call completed one ScpSpeechOn/
ScpSpeechOff cycle; the watcher retry, empty-buffer assertion, Aurisys-open-error
and fatal-signal counters are all zero. mediaserver remained PID 355. Final boot
status is 1, both observed speech-state properties returned 0, Enforcing and the
power-HAL flag 1 are retained. The temporary test APK and this run's phone-side
logger files were removed after preserving them privately. Installed files were
pulled again and matched all four candidate hashes.

The new private watcher paths are thus validated on this b6a phone with the
ordinary provider name. Earlier extended A2DP/SCO and recording checks are in
[the previous runtime checkpoint](2026-12-09-audio-hal-runtime.md); they were not
all repeated for this path-only support-library change. Wired headset/FM and
long-term stability remain outside the confirmed scope.
A complete ROM ZIP has not been rebuilt during this integration step.


## Full-ROM follow-up

The later full ALPS build exposed an imported-source install-rule collision not
covered by the isolated-target build. The device now requires
patches/hardware-mediatek-audio-parser-provider.patch on hardware/mediatek to
omit the inactive source parser whenever the private provider owns its paths.
The corrected complete ZIP was verified and installed without wiping Data;
see [full-ROM validation](2026-12-09-all-hal-zip.md).
