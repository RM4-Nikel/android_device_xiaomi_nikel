# Nikel Pie sensor, audio and MTK policy checks, 17 December 2026

The baseline diagnostic image had 55 combinations of source type,
target type, class and requested permissions. Keep audit at 2048 events
per second with 1024 queued and global Permissive for comparison.
No wipe. Boot and the four system files were backed up and verified.

## Changes

* Only five built-in drivers mark their devices for dedicated evdev names.
  The HAL opens named nodes instead of probing every key and touch device.
  EventHub tried to open these nodes during the first pass, so the final
  kernel places them outside the input subsystem under /dev/nikel_*.
  The sensor control node gets its own ioctl filter.
* The stock audio parser now resolves custom XML under /data/misc/nap.
  Both ABI tests verify the stock hashes and changes limited to two strings.
  Factory parameters stay in place. Never import shared storage overrides.
* Init provisions /nvdata/fstab.mt6797 directly. The stock daemon copy
  replaces just the cp and chmod shell commands with the shell built-in
  colon. WMT enumerates a dedicated directory with unchanged file labels.

The tester confirmed rotation, compass, automatic brightness, video sound,
Wi-Fi and Bluetooth on the first pass. The follow-up trace also showed
the 0x9105 no-data enable request on /dev/hwmsensor.

## Intermediate checks

The first pair reported 32 groups. Five EventHub attempts to open the HAL
nodes were rejected by file permissions. Moving these nodes to the dedicated
kernel class eliminated those messages. The second pair passed 120 local
libsepol checks on the active policy. The HAL used the new nodes and
reported accelerometer, gyroscope, rotation vector and magnetometer events.
The rawdata denial on that boot matched the magnetometer inode, distinct
from the gyroscope rawdata attribute. All 50 sysfs paths mentioned by
init.mt6797.sensors.rc are covered by the final genfs mapping.

## Paired installation and rollback

Keep boot and /system/lib64/hw/sensors.mt6797.so together. The new paths
depend on kernel commits a0359654 and 1ea09a3a. The audio parser and init
paths also require a matching boot image. The installed set includes
/system/lib/libaudio_param_parser.so, /system/lib64/libaudio_param_parser.so
and /system/bin/nvram_daemon. Use the corresponding full set from the same
backup when rolling back in TWRP. Preserve original owners, modes and labels.
The /system/etc/firmware directory itself needs nikel_firmware_dir on the
new set and system_file on the previous set. Do not recursively change the
firmware labels. No NVRAM partition image or data wipe is necessary.

## Final boot and limits

TWRP readback matched the flashed Boot. Both five-file manifests passed
SHA-256 checks. Android completed boot in Permissive with 0 lost events
and no gaps in audit serials 2 through 36. Using the same grouping as the
baseline, numbered denial events fell from 144 to 34 and groups from 55
to 30. Each capture also contained five unnumbered lines. Workloads can
vary between boots.

No boot denials from hal_sensors_default, hal_audio_default or mtk_daemon
were observed. Some other domains still request getattr on mtk_agpsd.
EventHub reported no sensor open failures. SensorService showed motion
and magnetic samples. Audio, connectivity, AGPS, radio and camera services
were running. The two fstab hashes matched. ADB returned to shell UID 2000.

All 124 selected access checks against the loaded policy passed. This
does not exercise all ioctl subcommands or prove Enforcing readiness.
Remaining work includes camera storage probes and scheduling, composer
property writes, TEE logging, init, WebView and privileged app probes.
Investigate the callers before allowing any broad capabilities.
