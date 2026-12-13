# Device installation of platform cleanup — 2026-12-13

Branch: `lineage-16.0-test`. Installed through TWRP 3.2.1-1 without wiping Data. Boot was backed up but not replaced. Firmware, calibration, B6 tuning and camera metadata were not changed.

## Deployment and rollback

Four files were installed: the device-local ARM32 Bluetooth HIDL implementation, ARM64 libsurfaceflinger, and ARM32/ARM64 libhwc2on1adapter. The existing Bluetooth service binary was unchanged. The former generic Bluetooth implementation was backed up and removed to avoid ambiguous passthrough discovery. Ownership, mode and SELinux labels were applied, and SHA-256 values were checked after installation and again in Android.

Private rollback material is under `lineage16-planning/platform-patch-cleanup/phone-rollback` in the project workspace. `phone-deployment.json` records the five original file states, metadata and hashes. To roll back from TWRP, restore originally present files with their metadata and remove the new .nikel HAL, which was previously absent. Boot need not be restored for this library-only update. The unchanged Boot backup SHA-256 is `a52f8065453abb4cecd7285bf22a64da71686e20fdea5df03b0f3fbf197949e8`.

## Runtime results

- Android reports boot completed.
- lshal confirms registration of Bluetooth HCI and Wi-Fi HIDL; passthrough discovery lists the `.nikel` Bluetooth implementation.
- Bluetooth is ON with zero recorded crashes. The user confirmed peripheral connection; a follow-up dumpsys reports STATE_CONNECTED (mConnectionState: 2). Media playback and call audio were not confirmed in this test.
- Wi-Fi reconnected to the saved 5 GHz network after boot. It also reconnected after a disable/enable cycle. Both external IP tests returned three replies with zero loss; the repeat averaged about 17.5 ms.
- SurfaceFlinger reports three framebuffer buffers, app phase 1 ms and SF phase 10 ms. OpenGL HWUI and disabled partial updates remain selected.
- Settings, Home and Recents transitions and scrolling were exercised. The rolling frame sample contains 120 valid frames, median 7.36 ms, p90 13.55 ms, maximum 38.19 ms. Aggregate Settings gfxinfo also reports jank/high input latency, so this does not establish that every transition meets the frame deadline or that optimization is complete.
- The user confirmed smooth transitions with no stripes, flicker or missing icons. This complements the timing measurements; it does not establish that all frames meet their deadline.

Host ADB briefly lost the connection; restarting the host server recovered it without changing phone settings. Other bring-up errors remain in boot logs, including sdcardfs setup and missing thermal/GNSS/fingerprint dependencies. This test does not claim those subsystems are fixed.

No new ZIP was built or published. Raw logs and frame measurements stay in the local workspace because they may contain device/network identifiers.
