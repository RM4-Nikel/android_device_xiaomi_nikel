# ALPS power HAL installation and runtime validation — 2026-12-08

The candidate was installed with its matching Boot/init/SELinux policy. Before
installation, the actual current Boot partition, both default libraries and
System build.prop were pulled again and compared with the preserved working
state. No Data/factory partition was modified. System build.prop was unchanged.

424616f moves ro.nikel.power_hal=1 to PRODUCT_DEFAULT_PROPERTY_OVERRIDES so that
activation travels with Boot/default.prop and its policy, avoiding an unrelated
System properties rewrite. Boot was rebuilt with the current system build ID
eb4f5f61d8. The exact stock kernel and DTB, secure ADB defaults, power property,
init import and policy bytes were checked before flashing. Installed Boot was
pulled back and compared byte-for-byte over its declared length.

Installed Boot SHA256:
3f39acd975142edcc94fc028ffb039cb0f3abb72ab1cbe18fb114a55e28de057.
HAL ARM32: e29aa5a62edfa41da109f1e0f8e64148d2cfab315656292e3bd0ecb58c7d54b7.
HAL ARM64: db49040961fb0292ece2af4cc202c2689b9519274fe37d5cb4dce1fb592c9000.
Android completed boot with flag=1 and SELinux Enforcing. Both policy nodes are
root:system 0664 with dedicated nikel_power_proc labels. Power HAL logged native
policy availability. CM reports three available profiles.

## API tests

No direct shell proc writes were used to validate modes. ADB shell already has
DEVICE_POWER, so hints and Battery Saver went through PowerManager Binder API.
The framework's CM profile hint ID=0x12 was used with profile values 0/1/2. The
persisted CM user profile remained 1. This validates the PowerManager-to-HAL path,
not manual selection of each profile in Settings.

A temporary platform-signed diagnostic APK was rejected by CM13's deliberate
platform-package/data-install policy. That policy was not modified or bypassed;
no APK was installed. A short-lived app_process clock tool ran as UID 2000 with
existing shell permissions and no wake lock, background service or root ADB.

| Request | PPM readback | CPU policy readback |
| --- | --- | --- |
| balanced | Performance | Default |
| power-save profile | Low_Power | Low_power_Mode |
| performance | Performance | Performance_Mode |
| balanced restored | Performance | Default |
| Android Battery Saver enabled | Low_Power | Low_power_Mode |
| saver overrides performance hint | Low_Power | Low_power_Mode |
| Battery Saver disabled; CM balanced | Performance | Default |

Android Battery Saver was enabled through its real API after temporary
`dumpsys batterymanager unplug` because Android disallows enabling it while
charging. mLowPowerModeEnabled=true and reduced policy readbacks were verified.
A subsequent performance hint did not override active saver. Disabling saver
returned to balanced. The debug battery override was reset, real USB charging
updates resumed, original absent global low_power key restored, and balanced
profile 1 retained. No auto-trigger threshold was changed.

## Sleep/wake

USB-connected Awake -> Asleep -> Awake transitions passed, and balanced native
policy remained intact. Over ~16.8 seconds, elapsedRealtime and uptime increased
identically; suspend_stats success=0/fail=0. This is only a display sleep test,
not evidence of deep suspend. The physical unplugged standby test confirmed deep suspend. Before: elapsed=367811 ms, uptime=367811 ms; after: elapsed=743389 ms, uptime=454267 ms. The difference grew by 289122 ms (~289 seconds). suspend_stats success increased from 0 to 2, fail stayed 0. User confirmed normal wake/unlock. system_server remained PID 807; boot completed, SELinux Enforcing, balanced Performance/Default and real USB charging were retained.

Private before/after Boot backups and raw logs are in the power-hal/runtime
artifact directory; original fallback modules remain packaged and unchanged.

## Remaining log findings and cleanup

Despite successful suspend and user-visible wake, failed_resume increased to 2.
Device 2-007a identifies as step_counter. Kernel logs show I2C error -121,
chip-ID read failure and resume return -5. This is an unresolved kernel sensor
resume issue; this test does not establish whether it predates the power HAL.
Do not describe the suspend/resume logs as clean or disable this driver blindly.
Repeated mediaserver SELinux denials reading mnt_user_file/primary are also
present and require separate investigation. Captured logcat contains no FATAL
EXCEPTION, ANR or fatal signal; no nikel_power_proc AVC was found in captured
kernel/logcat buffers. These are bounded observations, not long-term guarantees.

The temporary clock JAR was removed from /data/local/tmp. Battery simulation is
reset, global low_power is absent as before, persisted CM profile is 1 and three
profiles are advertised. Long-term battery drain, thermals and manual Settings
profile selection have not been measured. No full ZIP or GitHub push was made.

Rollback: in TWRP restore runtime/boot-before.raw.img to the Boot partition and
remove /system/lib/hw/power.mt6797.so and /system/lib64/hw/power.mt6797.so;
preserved power.default modules then take over. System build.prop was unchanged.
Keep the private backup/artifact directory; do not wipe Data.

Current out-nikel-alps contains opt-in power build outputs. For a future full
release explicitly select NIKEL_BUILD_POWER_FROM_SOURCE=true and regenerate
Boot/default.prop and System properties; when switching the flag off use a
separate OUT_DIR or clear stale generated candidate install/policy/property
outputs. A flag change alone is not proof that old outputs disappeared.

## Follow-up kernel correction

The step-counter resume error observed above was subsequently corrected in the
stock kernel. An unplugged retest confirmed ~139 seconds of suspend, success=2
and failed_resume=0, with sensor streams preserved after wake. See the
[step resume report](2026-12-08-step-resume.md) for scope and rollback.
