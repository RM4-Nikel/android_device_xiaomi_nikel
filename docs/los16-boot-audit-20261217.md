# Nikel Pie boot audit, 17 December 2026

All hardware runs used lineage_nikel-userdebug in global Permissive.
The previous 16 MiB boot partition was saved and checked against the last
readback. SHA-256 `a85dcc0ad78cccc66a7fabdb140c0ed49308679907cd525423b02a431d67ee35`.

## Capture method

Pie logd registers for audit with a rate limit of 5. On this phone the extra
boot arguments were absent from /proc/cmdline. That run still showed lost
messages and is excluded. Kernel commits c5a89a80 and 90aedbe8 provide an
opt-in diagnostic build. Export NIKEL_BOOT_AUDIT=1 for the kernel build
and verify CONFIG_NIKEL_BOOT_AUDIT=1 in kernel/.audit.o.cmd. The diagnostic
kernel changes the logd request of 5 to 2048 and raises the initial backlog
limit to at least 1024. The root-only /proc/nikel_audit_status shows counters.
Normal builds without the option or the diagnostic boot parameter keep
the original rate and queue settings.

Diagnostic ramdisks used ro.logd.size=4M and ro.logd.size.events=4M.
Boot images were verified before installation and read back through TWRP.
Capture kernel and all logcat buffers when ADB first responds and again
after sys.boot_completed. Keep the raw files local. Count distinct kernel
audit serials across these captures to avoid duplicate logcat entries.
Missing serials and audit_lost are separate checks. Serial counts exclude
userspace-only messages without a kernel audit serial. This covers the
available boot audit stream, not arbitrary operations after unlock.

| Run | Rate | Queue limit | Lost | Kernel serials | Policy checks |
| --- | ---: | ---: | ---: | --- | ---: |
| Original policy | 2048 | 1024 | 0 | 2–233 | — |
| First revision | 2048 | 1024 | 0 | 2–188 | 84 |
| Second revision | 2048 | 1024 | 0 | 2–160 | 93 |
| Third revision | 2048 | 1024 | 0 | 2–146 | 100 |

All four measured runs had contiguous serials over the indicated intervals,
zero queued or held records at the final sample and zero kernel audit losses.
The third revision produced 144 distinct kernel denial serials versus 231
in the original trace. There were also five denial lines without a kernel
serial in each of these captures. Activity varies between boots.

## Results

The final installed diagnostic boot image SHA-256 is
`c831cc8c227b8fb36d4f102e12929d2a9d5efd81a6e5e6aa4bf223ebeb398c83`.
The companion image with the original kernel and ordinary audit settings
was verified offline only. Its SHA-256 is
`d6f54a1e28b1f0c8ffbb3338b19434b063c02a9ed699c19a38a19969c5ad6228`.
Neither switches to Enforcing.

The device completed boot. SurfaceFlinger, audioserver, cameraserver, agpsd,
thermald and ril-daemon-mtk reported running. ADB returned to shell UID 2000.
The installed policy matched the build. The active policy passed 58 positive
and 42 negative libsepol file access and label checks. The tests do not
exercise each extended ioctl, Binder transaction or hardware use case.
Verified labels include audio calibration, CCCI, thermal PID registration,
the BMI160 event control, eMMC scheduler and cellular MTU.

## Open items before Enforcing

55 groups remain when grouped by source type, target type, object class
and requested permissions. A denial alone does not justify a new allow.

* SensorBase scans dynamic event nodes. One boot mapped event10 to mtk-tpd-kpd.
  Select genuine sensor devices by identity before granting access. Check
  init ownership for bmi_value and remaining sensor aliases.
* Trace audio parser probes for optional external calibration. Avoid granting
  access to personal media. Investigate NVRAM startup copying fstab through
  shell and toybox and WCN firmware directory enumeration.
* Review HWC property writes, xlog calls, WebView zygote IPC, runtime dex
  execution, camera scheduling and linker probes from private platform types.
* No new module loading, DAC override, generic input reads, arbitrary property
  writes or hidden denials. Review the older shared MTK daemon privileges
  and split service domains before release. Test unlock, radio, camera,
  sensors, audio and suspend separately. No Enforcing run was performed.
