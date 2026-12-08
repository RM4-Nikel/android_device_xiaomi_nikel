# Post-flash ALPS HAL validation — 2026-12-08

ZIP: lineage-13.0-20261208-UNOFFICIAL-nikel.zip  
SHA256: e2e5fea4b3f210a0a10d6b4313ba453ce38080635294e5dddd9f9805c91b301a  
Build: eb4f5f61d8, LineageOS 13.0.

## Installation and boot

Installed through TWRP 3.2.1-1 with no wipe/format command. The ZIP's SHA256 was
verified on both host and phone before installation. recovery.log records
verified System, updater RC=0 and operation status=0 (37 seconds).
USB/MTP disconnected during writing, but host ADB restart recovered access;
no reboot or interruption was issued during the write. The update completed.
The optional updater test executable was absent (SU-presence check); the main
updater still returned success. No Data format was requested or performed.

Current Boot was saved privately before installation. After the update, all seven
HAL/JNI hashes and the installed Boot prefix matched the verified ZIP exactly.
Android completed boot as 13.0-20261208 / eb4f5f61d8 with SELinux Enforcing.
The existing sensor-test application remained installed in Data, and the user
unlocked the existing installation. Data was retained. Automatic recovery update
remains false. The phone was not factory-reset or re-enrolled.

## Hardware checks

- Display backlight: requested/read 40 then 200; user confirmed visible change.
- Button backlight: user confirmed the buttons light on touch.
- VibratorService: startup logged HAL dispatch; 300 ms and 600 ms test calls are
  present in dumpsys vibrator. User felt both; timed-output readback returned 0.
- LED: temporary red notification configured timer 500 ms on / 1000 ms off with
  screen off; user confirmed red flashing. Removing it and waking the screen
  restored green=255 with battery Full. Test notification was cancelled.
- Motion capture: accelerometer and gyro both 2005 events in the 40-second test,
  ~49.969 Hz. Their three axes changed during the user's rotations.
- Magnetic field and orientation: 1001 events each, ~25.016 Hz. Magnetic axes
  changed; azimuth ranged ~14.66..284.34 degrees, with pitch/roll changes.
  User confirmed the compass needle and angles move after the ZIP installation.
- Proximity changed from 1 to 0 when covered. Both states are recorded.
- Lighting follow-up: the live SensorService history recorded up to 47736 lux
  under the flashlight, then 0 and tens of lux after light removal (e.g. 35 lux).
  The first timed captures only had 0 lux, so they alone were not called a pass.

All measured motion/magnetic/orientation streams reported zero backwards/future
timestamps. Accuracy remains UNRELIABLE for source motion/fusion as documented;
this functional check is not a calibration or absolute-north accuracy claim.

## Logs and cleanup

Final main/system/crash log capture contains zero FATAL EXCEPTION, Fatal signal
or ANR markers, and no AVC denials mentioning the checked sensor/vibrator/light
control nodes. This is a bounded post-flash observation, not a claim of all-device
long-term stability. Intermittent USB/ADB loss recurred and was recovered by
restarting host ADB; no phone reboot was needed for those recoveries.

Temporary flashprobe, vibprobe and ledprobe packages were uninstalled. Test
notifications and vibration were cancelled. Restored/read back: brightness mode
1, brightness setting 254, screen timeout 600000 ms, notification pulse 1 and
auto-rotation 1. Vibration readback is 0; boot_completed remains 1.
Raw logs and before/after Boot partition backups are preserved privately in
/home/ma3axata/nikel-validation/2026-12-08/zip-alps-install/.
No calibration/factory partition was modified. No GitHub push was performed.
