# ALPS compass/orientation — 2026-12-08

## Preserved working state

The previously installed HAL with working accelerometer, gyro and magnetic field
was pulled before changes and preserved privately at
`/home/ma3axata/nikel-validation/2026-12-08/sensors-alps/orientation-rollback/sensors-three-working.mt6797.so`,
SHA256 `63f073844598f2b84b4d1724858460f626795172fe63d75008b7e6d4e929229c`.
Original Bosch rollback remains `phone-before-sensors.mt6797.so` in the parent
artifact directory, SHA256
`18b37a17d0125f12b7699304d8254a56053034b44b91f89e3bdc0cb0605fa807`.
No factory profile or calibration matrix was read or modified.

## Implementation commits

- 62392db: East/North/Up rotation basis and Android-compatible legacy
  azimuth/pitch/roll in degrees. Internal accelerometer ownership keeps the shared
  BMI160 running for orientation-only clients, independently of public requests.
  Fresh gravity snapshots come from the existing FIFO reader; no second ring
  reader and no additional gyro worker are started.
- 9d505b3: ID_ORIENTATION in ALPS uses YAS537 measurements with tilt compensation.
  Magnetic and orientation subscriptions/periods are independent. The internal
  accelerometer is released when orientation closes. Bounded queues preserve
  both event types when the caller's output buffer has only one slot.
- 56e41e4: exercise actual backend code with mocked hardware: orientation-only,
  failed dependency startup, shared event delivery, malformed measurement with
  an already queued event, and releasing orientation while public mag stays on.
- fccb9a5: avoid a second phase gate for clients already at the hardware timer
  rate. The first phone test showed magnetic delivery falling to ~22.58 Hz;
  ordinary completion-time jitter caused valid samples to be dropped. Slower
  clients still use phase-based downsampling.

Math conventions match local CM13 SensorManager.getRotationMatrix/getOrientation.
Unit tests verify N/E/S/W, positive pitch/roll, stale/future gravity rejection,
non-finite values, free fall and a field parallel to gravity. Samples older than
250 ms and strong linear acceleration are rejected rather than fabricated.
Output is relative to magnetic north, without geographic declination. Physical
axis alignment and calibrated heading accuracy require independent phone tests.
Status remains UNRELIABLE; this implementation does not claim Bosch fusion or
hard/soft-iron calibration parity. Gyro data is not integrated into the heading.

## First installed test

The initial build succeeded and Android booted. With auto-rotation temporarily
disabled and no public accelerometer/magnetic listener, an orientation-only
listener received real azimuth/pitch/roll events. All four streams then worked
together, and orientation continued when the three raw listeners unsubscribed.
When the last orientation listener closed, logs showed BMI160 mask=0 and YAS537
mask=0. Internal dependencies were released. There were no backward/future
sample timestamps. Accel/gyro stayed near 50 Hz; orientation reached ~25 Hz in
the final phases. The magnetic rate regression described above prompted fccb9a5.
ADB disconnected while fetching the finished result; reconnect recovered the
log without a phone reboot. Auto-rotation was restored and read back as 1.
The temporary probe was removed before installing the rate correction.

## Final installed result

Build including fccb9a5 succeeded in 37 seconds. Its TWRP readback matched the
compiled ARM64 module byte-for-byte. Installed SHA256:
`3f90cf37ec81c441104678b5c625ae41572ebc47686f70561f035479d0b171cc`.
The repeated 40-second test used no other compass/sensor application and
verified orientation-only -> all four -> orientation-only -> fully released.

| Phase | Orientation | Magnetic field | Accelerometer / gyro |
| --- | --- | --- | --- |
| Orientation only, 15s | 373 events / 25.000 Hz | no public subscription | no public subscriptions |
| All four, 15s | 374 / 24.997 Hz | 373 / 25.000 Hz | 748 each / 50.000 Hz |
| Orientation only again, 10s | 249 / 24.997 Hz | no public subscription | no public subscriptions |

Every measured stream had zero backward/future timestamps. Final logs show
BMI160 mask=0 and YAS537 mask=0 after the last listener unregisters. This confirms
that the internal dependency is acquired and released without requiring public
raw-sensor subscriptions. Magnetic frequency is restored to 25 Hz.
Android finished boot with SELinux Enforcing. Auto-rotation was restored to its
saved value 1 and verified. The temporary org.nikel.orientationprobe app was
uninstalled successfully. The working source HAL remains installed.

The user then opened the compass, turned the phone and tilted it, and confirmed:
"Стрелка и углы меняются" (the needle and angles change). This confirms the
compass/orientation UI is no longer stuck. Absolute north accuracy, calibrated
hard/soft-iron compensation, controlled axis signs and long-term/suspend behavior
remain separate validation; accuracy status is still honestly UNRELIABLE.
No stock Bosch calibration profile was substituted or reset to obtain this result.

Both the three-working-sensor ALPS rollback and original Bosch file remain intact.
No Boot image, user data, vendor blob, full ROM ZIP or GitHub repository was changed.
