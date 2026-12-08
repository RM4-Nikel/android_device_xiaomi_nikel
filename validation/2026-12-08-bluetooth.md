# Bluetooth transport validation — 2026-12-08

## Failure and fix

Bluetooth repeatedly restarted while entering BLE startup (state 14). Logcat
reported init_uart: Can't open serial port, hal_open unable to open the uart
serial port, Open BT NVRAM fails errno 13 and an SELinux search denial on
mtk_nvram_data_file. No functioning controller connection was established.

Commit e1a11fc restores the MIUI ueventd ownership for /dev/stpbt:
0660 bluetooth net_bt_stack, and labels it hci_attach_dev, which the platform
Bluetooth policy already permits. A device Bluetooth policy permits read-only
access to the existing mtk_nvram_data_file label so libnvram can read BT_Addr
and FILE_VER through /data/nvram -> /nvdata. Existing DAC permissions remain
in force: BT_Addr is root:net_bt_stack 0660, FILE_VER root:system 0664.
Bluetooth receives no NVRAM file write/create permission. No factory record is
replaced or manually edited, and no MAC address is hard-coded.

The vendor library ABI and ALPS driver code were inspected. libbt-vendor.so
calls libbluetooth_mtk.so, whose init_uart opens /dev/stpbt and whose firmware
configuration reads the BT NVRAM record using NVM_GetFileDesc(..., ISREAD).
No Bluetooth library replacement was needed for controller initialization.

## Installation and evidence

Boot build and verify-boot.py passed, retaining the working stock kernel.
Boot SHA256: 9ad4b317e0b5815847e0062e176a24e3767eebad19da1d6dcdfbf0a068a89a3e.
The previous sensor-fixed Boot was saved. The new Boot was written in TWRP and
read back for byte comparison. Data was not wiped. Before the test, BT record
metadata/checksum was saved through a temporary ro,noload nvdata mount; record
contents and addresses are not published in this report.

After Android completed boot and Bluetooth was enabled:
- Firmware initialization commands 3..6 reported success, including HCI reset.
- SCO configuration reached its initialization thread.
- Adapter transitioned 14 -> 15 -> 11 -> 12 (ON).
- The captured enable log contains zero UART-open errors, zero BT NVRAM-open
  errors and zero SELinux denials from the bluetooth domain.
- Headset, A2DP and GATT services are present.

The user paired headphones and confirmed two-way headset-call audio after the
transport fix. Media sound still came from the phone: the A2DP service connected,
but the audio-policy A2DP module had handle 0 and audio.a2dp.default.so was absent.

## Multimedia fix and validation

Commit ab6d3b7 adds audio.a2dp.default to PRODUCT_PACKAGES. The standard CM13 A2DP
HAL was built for ARM32 and ARM64 and installed through TWRP with byte readback
and system_file labels. The 32-bit library is required by this build's 32-bit
mediaserver. Full product builds select both shared-library variants; direct
module targets audio.a2dp.default and audio.a2dp.default_32 built the test files.
The Bluetooth pairing database and primary MTK audio HAL were retained.

Installed SHA256:
- lib/hw/audio.a2dp.default.so: d3bd1cd0dc839bfc76e70fa953aa3b1d97d8fe3a11ab9b2b572d22c72bb17b8e
- lib64/hw/audio.a2dp.default.so: ea0cae378532803eb2c51b7658c79b3586c4ab9fa15d6c66202253a1dfefad19

After reboot, the A2DP module had handle 7 and the headphones reconnected.
The user confirmed multimedia audio now plays through the headphones. A short
HEVC test clip had one active audio track on output 0x80 (BLUETOOTH_A2DP).
Bluetooth, mediaserver, SurfaceFlinger and system_server PIDs stayed unchanged
between the playback snapshots. The earlier a2dp-final-* automated snapshot
caught the headphones disconnected and speaker output; it is excluded from the
successful test. The valid connected playback is in a2dp-connected-* captures.

Headset-call sound/microphone were user-confirmed before installing the A2DP HAL;
media-to-call-to-media transition after that install was not separately tested.
BLE peripheral operation, HID, PAN, reconnect after sleep and long-term stability
remain unvalidated. Unrelated mediaserver mnt_user_file symlink-read denials
remain in the journal and are not claimed fixed by these Bluetooth changes.

Private captures/backups: /home/ma3axata/nikel-validation/2026-12-08/bluetooth.
No complete ZIP has been rebuilt and no commits have been pushed for this fix.
