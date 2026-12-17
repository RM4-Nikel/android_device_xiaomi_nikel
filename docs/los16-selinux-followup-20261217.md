# Nikel Pie SELinux follow-up, 17 December 2026

Target lineage_nikel-userdebug. Test in global Permissive mode only.
The baseline is the second image in [the first report](los16-selinux-20261217.md).

* Full 16 MiB partition backup SHA-256 `40a0649bd56ff728b31e759875649cb54164b8033388aac0f58f053fb80d6209`
* Candidate boot image SHA-256 `9ce3730baa5faf69c62bb458b06e415e3ab8164ceb7af502cc07691fb13b1485`

The backup matched the previous partition readback. The new image preserves
the kernel, appended DTB, ramdisk paths, ownership and modes. The only changed
entries are sepolicy, init.mt6797.rc, vendor_file_contexts and
vendor_property_contexts. Android policy tests including neverallow passed.

## Review notes

* The linker resolves the mtk_agpsd shim path in parse_LD_SHIM_LIBS.
  Observed public policy domains receive getattr on mtk_daemon_exec.
  This label also covers other MTK executables. The rule grants neither
  read nor execute. The private sysinit domain is outside vendor policy.
* NVRAM link traversal is separate from access to calibration records.
  The audio HAL has no new permission to enumerate personal media.
* Preserve read-only board queries and limit the HWM query to ioctl 0x9106.
  Event numbers can change. Binding a sensor label to a fixed event number
  could accidentally expose the touchscreen or keypad.
* No new permissive domains or suppressed denials. The debug policy retains
  su, sudaemon, backuptool and sysinit as permissive domains.

## First pass

The TWRP partition readback matched the candidate over the image length.
Android booted in Permissive, /sepolicy matched the build and 34 libsepol
genfs and file access checks passed on the policy read back from the kernel.
The initial boot logcat sample had 111 parsed denial lines in 48 groups.
Audit throttling was active. A later audit counter reported 207 lost events.
The NVRAM symlink, mtkgps.dat, thermal status, M4U and SAP UIM socket
carried the expected labels. The audio parser contains optional paths under
/sdcard/.audio_param and /sdcard/.audio_param_b6a. Check the call site before
changing the storage policy. Those strings alone do not prove the exact caller.

## Follow-up

The init setattr failure referred to sysfs inode 19526. Resolving the USB
mass storage alias on that boot identified the physical lun0/file path.
Reuse sysfs_android_usb there. Label the HWM device-number query separately
from sensor controls, add vendor Binder for GNSS, limit CMDQ ioctls to the
observed composer request and cover headset state reads. As with sysinit,
hal_allocator_default is outside the public vendor policy interface.

The second candidate (SHA-256
`4c19bf6a2b26e8cc2ad6baa750bf1aa56d4fcfacd81184d255988966b284244b`)
passed 42 policy checks on the device. The initial sample had 93 denial
lines in 43 groups. The tester confirmed Wi-Fi, Bluetooth, rotation, Snap
camera switching and the lock-screen test in Permissive. The extended
sample after startup exposed additional camera and NVRAM accesses.
The kernel recorded a write to GPS state from mnld. This supersedes
the earlier read-only expectation for that specific node.

## Third pass

Candidate SHA-256
`9ac72fa0aa065dcec9067c49a08c7e08949e3bb238fd84f18ea1a311f3a09b50`.
Extra checks cover the GPS suspend attribute, CCCI version, DDR type, M4U
and the full three-by-three matrix of HAL reads and writes for three
NVRAM file labels. Each HAL should read only its own record and write none.
The matrix concerns direct file permissions for the three client domains.
It does not test updates by the owner daemon or creation of missing files.

TWRP readback matched the image. Android completed boot in Permissive.
The active policy passed all 66 checks. All three files had their expected
labels. ADB returned to UID 2000. SurfaceFlinger, audioserver, cameraserver,
agpsd, thermald and ril-daemon-mtk were running. The interactive test above
applies to the second candidate. The third received boot and policy checks.

## Remaining work

The third boot logcat sample had 94 parsed denial lines in 42 groups.
53 lines related to external storage probes by the audio HAL. The kernel
reported audit_lost=141 with audit_rate_limit=5. Counts from different
boot samples do not measure completeness. Enforcing has not been tested.

Review FILE_VER access for audio and Bluetooth, the magnetometer daemon
attribute and orientation control, input event routing, GED 0x6700 from
the composer, netd cellular MTU, init attributes and WebView zygote IPC.
Do not automatically grant debug property writes, DAC override, shared
storage enumeration or unrestricted input access. Collect a higher-coverage
boot trace before judging readiness for enforcement.
