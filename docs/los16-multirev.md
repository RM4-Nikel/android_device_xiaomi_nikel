# LineageOS 16 multirevision Boot test

Only Boot was installed through TWRP 3.2.1-1. The original 16 MiB partition
was saved and verified against two device reads before flashing. The
9,740,288-byte candidate matched readback. No data wipe or system
replacement was performed. The backup remains private.

The test image SHA-256 was
`b8384e7fcf701ab034782cef38448df3a2ecc5fa3da2ff3193b95ea7000773ce`.
The audit, sensor and policy changes used in this test are now on the
test branches. The digest identifies the tested image only. A clean
build of the merged branches has not been flashed.

## Results

* Android reached LineageLauncher with `sys.boot_completed=1` on Linux
  3.18.22+ build 58. SELinux stayed Permissive. ADB returned to UID 2000.
* LK selected Tianma Phantom, BoardID 0. Display and backlight recovered
  after sleep. The tester confirmed scrolling, edge touches and pinch zoom.
* BOEN FT5346 T1.0 bound to 4-0038. No flash-mode entry appeared in its
  startup trace. The other two touch addresses remained unbound.
* The installed fingerprint init script matched the candidate. Goodix
  returned zero from HAL initialization and Android obtained a HAL ID.
  Both services stayed running after wake. No fingers were enrolled.
  Enrollment and unlocking were skipped.

The FPC bridge exposes IRQ, reset, clock and wake controls for the system
HAL. Goodix uses the companion Binder service. Verify each scanner with
PIN fallback, enrollment, cancellation, rejection, unlock and reboot on a
matching handset. No Enforcing compatibility claim is made.

[Kernel coverage and untested variants](https://github.com/RM4-Nikel/android_kernel_xiaomi_nikel/blob/lineage-16.0-test/Documentation/nikel-multirev-los16.md).
