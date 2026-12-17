# Nikel Power HAL interaction test, 2026-12-17

The Pie power service mapped /system/lib64/hw/power.mt6797.so.
Both ARM and ARM64 modules were rebuilt and installed with the matching
ramdisk policy via TWRP. Readback matched both modules and the Boot image.
The underlying GED fix remains in place. No user data was wiped.

The HAL accepts a zero-duration hint and limits writes to one every 80 ms.
The interactive governor owns expiry. The handler skips screen-off, saver
and ALPS power-saving mode, and backs off for one second after a failed
write. The default boost setting stayed at 0 and boostpulse_duration at
80000 us. SELinux labels on the trigger and duration were distinct on the
phone. SELinux was permissive, so enforcing remains unverified.
The governor accepted a pulse according to the HAL log. Host tests passed
with python3 mtk/power/tests/run.py. Only the 64-bit HAL was exercised by
the live service.

## Results

Each row uses two runs of four Settings swipes. Use the same sampling
windows as the [GED report](los16-ged-dvfs-20261217.md). One extra warm
run contained only 49 usable intervals and was replaced with a full run.
Transition counters are from two cycles of Home, Recents, Home and Settings.

| Series | Settings scroll HWUI jank | Long present intervals | Launcher transition HWUI jank |
| --- | ---: | ---: | ---: |
| Original | 367/778 | 10/381 | 59/248 |
| After reboot | 131/758 | 7/385 | 47/234 |
| Warm repeat | 262/794 | 8/384 | 58/238 |

Median presentation interval was 16.37 ms throughout. The Settings scroll
counters improved in this sample. Window transitions showed no consistent
gain. Power service, SurfaceFlinger and composer PIDs stayed stable during
testing. Long-term battery impact and perceived smoothness need separate
checks.

## Rollback

The original Boot partition and both power.mt6797.so files are saved on
the build host with SHA-256 checksums. Restore Boot and the matching
/system/lib/hw and /system/lib64/hw modules together in recovery. Keep the
system_file labels and root ownership, mode 0644. The vendor power.default
fallback was not changed. For a source rollback use device revision 8be8338
and kernel 7fb9136c.
