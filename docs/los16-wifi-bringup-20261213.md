# LineageOS 16 Wi-Fi bring-up — 2026-12-13

Branch: `lineage-16.0-test`. Installed and tested on Nikel without wiping Data or modifying calibration records.

## Implementation

The ALPS WLAN backend is built from source behind the Pie Wi-Fi HIDL service. The supported-feature mask is derived from the actual wiphy; unported GScan, RTT and link-layer statistics remain unsupported. The Pie supplicant uses vendor configuration and its own vendor-data socket directory. The wmtWifi node retains its system owner and grants group access to wifi.

Kernel commits `212257d6` and `80e28d91` backport upstream ambient capabilities and the securebit restriction from Linux commits `58319057b7847667f0c9585b9de0e8932b0fdb08` and `746bf6d64275be0c65b0631d8a72b16f1454cfa1`. The prctl definitions were placed alongside the existing Android extensions. Board drivers and DTB were preserved.

## Runtime validation

- Android boot completed; Wi-Fi HAL and supplicant are running and registered.
- wlan0 is present; scan completion events are received.
- A saved 5 GHz network reconnected at 5745 MHz; supplicant COMPLETED, framework CONNECTED and INTERNET VALIDATED.
- External IP ping: three replies, zero packet loss, approximately 18 ms average.
- HAL UID is wifi (1010), with declared effective/permitted/inheritable/ambient mask 0x13000, not root.
- Unprivileged ambient probe passed: unauthorized raise denied and invalid capability rejected.
- Bluetooth remained ON after reboot with zero recorded crashes. No new pairing or audio test is claimed.
- OpenGL HWUI and disabled partial updates remain in effect; no graphics configuration was changed.

Optional link statistics, wake reasons and packet fate diagnostics return NOT_SUPPORTED. Suspend-mode control returned FAILURE_UNKNOWN during initial startup and needs follow-up. 2.4 GHz, reconnect cycles, sleep/resume, hotspot and Wi-Fi Direct have not yet been validated. SELinux remains permissive during bring-up.

## Rollback and artifacts

Private local artifacts are under `lineage16-planning/phone-firstboot/20261213` in the project workspace. `rollback/wifi-hidl` contains the prior full Boot and replaced-file backups; `wifi-deployment-plan.json` and `wifi-installed-files.json` record the exact 12-file deployment and verification. Added files must be removed on rollback, while preexisting files and Boot must be restored. Do not erase Data or NVRAM.

Installed Boot SHA-256: `8b8d36cda4c038e53d8fc9463d19ad98d831dd3396ed96fa457d81a0007961f0`. Readback matched. The existing full ZIP has not been regenerated with these fixes.
