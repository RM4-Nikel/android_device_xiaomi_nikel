# GPS source HAL phone installation — 2026-12-08

## Installation and rollback checkpoint

Both gps.nikel_candidate.so ABIs from the verified candidate were installed as
/system/lib/hw/gps.mt6797.so and /system/lib64/hw/gps.mt6797.so through TWRP
3.2.1-1. Mode/owner/context are root:root 0644, system_file. Both installed files
were read back and matched the candidate, including a later Android-side pull.
ARM32 SHA256 534c887da4ed237a841a7878592fbf8d792a73af0786453a741d68eba8e37676;
ARM64 SHA256 7fecebd2592815727061c0cbf89934aaad770c635191e98d3537fef9ae6e837b.

Fresh stock copies were pulled before mutation and matched the preceding
rollback backups and vendor originals:
ARM32 e56455dc6c7c35d337494ca64878b7074595a493921f6c75a9063aaf8be132ec;
ARM64 9407a66bf9b01e7221084da424a13b6798e40bc0108ab51d40d8bf7628d7c52f.
A complete 16 MiB Boot partition backup was also saved; its image prefix equals
the working power/step-resume Boot. Boot was not flashed during this task.
TWRP readback confirmed stock /system/xbin/mnld SHA256
e546e02748ea5a6362499cf77032f766ffa781fe695da237776e5edf33aef658.
Normal shell could not read the daemon executable due to its existing label;
no permission/SELinux exception or root ADB was enabled to work around that.

Only the two GPS HAL libraries were replaced. mnld, libmnl, firmware, Boot/init/
policy and factory/calibration partitions were not replaced; Data was not wiped
and aiding data was not manually reset. GPS settings remained gps.

## Runtime API tests

The user could only test inside a room. No window/open-sky acquisition claim is
made. A shell-UID app_process probe with existing LocationManager permissions
requested normal 1 Hz GPS updates. No APK installation or new permission grant
was needed. Its output omits latitude, longitude and NMEA; only counts, SNR and
fix validity/accuracy/age are reported. Raw native logs remain private because
the stock daemon itself logs NMEA.

| Run | Duration ms | Started | Status events | Max satellites | Max SNR | Fixes |
| --- | --- | --- | --- | --- | --- | --- |
| probe-first.txt | 90013 | true | 95 | 12 | 42.1 | 0 |
| probe-second.txt | 300010 | true | 316 | 11 | 42.8 | 0 |
| probe-final-restart.txt | 30012 | true | 30 | 11 | 43.0 | 0 |

Start and satellite callbacks were received on all three requests. The final
native log reports GPS status 2 (SESSION_END) and 4 (ENGINE_OFF) after removal of
the request. Thus request/restart and stop were observed with the source HAL
and unchanged stock daemon. Both abstract GPS socket entries were present.

No coordinate fix was obtained. In the sampled receiver NMEA, GGA quality was
0 (54 records) and RMC validity V (54 records); no mnl2hal_location producer
message was found in the saved active/final buffers. These bounded observations
indicate the receiver was not supplying a valid fix in this test; they do not
prove acquisition will work under open sky. Satellite delivery and startup are
validated, but position callback delivery, accuracy and TTFF remain unvalidated.
The old user-confirmed stock fix near a window is not attributed to this HAL.

Android remained booted, system_server PID 819 and boot ID were unchanged across
the three requests, mnld stayed running and global SELinux remained Enforcing.
There were no GPS HAL error-tag lines in the final capture. Kernel capture had
20 GPS-related audit records, all permissive=1 from the existing mtk_daemon
domain. They are existing policy debt, not claimed fixed or enforcement blocks;
no new grant or permissive domain was added for this experiment.

## Diagnostic helper correction

The first two probe processes logged IllegalStateException after printing their
results because prepareMainLooper creates a queue that cannot quitSafely.
Those failures belonged to the shell probe, not system_server or the GPS HAL.
Commit 14e64c6 fixes the helper to remove its request/listener then System.exit(0),
and retains its source under gps/hal/tests/phone/. A fresh 30-second run using
that helper completed normally. Neither old nor fixed probe JAR remains in
/data/local/tmp. No location mode, debug property or aiding-data override was
left behind by the test.

## Current state and next validation

The source candidate is left installed on the phone for further testing. The
repository's ordinary product still selects the stock GPS provider; this was an
incremental installation, not a rebuilt full ZIP. No GitHub push was performed.

To roll back GPS through TWRP, restore both private runtime/lib-gps.before.so
and runtime/lib64-gps.before.so to their respective system/lib{,64}/hw/gps.mt6797.so
paths, with the original owner/mode/context above, sync and reboot. No Data wipe
or Boot rewrite is needed for this HAL-only rollback.

Private checkpoint, installation.json, results.json, logs and full Boot backup:
/home/ma3axata/nikel-validation/2026-12-08/gps-hal/runtime/.
An actual fix test near a window or outside is still needed, followed by accuracy,
continued tracking and optional AGPS/measurement/navigation tests. No source HAL
bug was established from the lack of an indoor fix, so the receiver's controls
or parsing were not changed merely to make that result look successful.

## Follow-up position validation — 2026-12-09

The later window capture confirmed 58 fresh source-HAL position callbacks in
60 seconds, with reported accuracy 2.4–5.5 m and age 1–28 ms. See the
[window report](2026-12-09-gps-hal-window.md). The earlier indoor no-fix results
remain historical observations, not the current validation boundary.
