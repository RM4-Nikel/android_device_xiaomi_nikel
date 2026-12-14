# PIN enrollment and verification on Nikel

Tested on 14 December 2026 with LineageOS 16 userdebug, unencrypted userdata
and permissive SELinux. The test used an updated Boot and service files on
the phone. It did not validate a new full OTA or enforcing policy.

## What changed

Settings previously accepted a new PIN but rejected it at confirmation.
The diagnostic run showed a successful enrollment followed by a failing
Gatekeeper verification. Starting the Trustonic services alone did not fix it.

- `153ff3c`, `806cd0a` and `99b4539` separate the writable registry from the
  APK scan path and start MobiCore before Keymaster on mounted, unencrypted
  userdata. See [Trustonic init](../rootdir/init.mt6797.trustonic.rc).
- `4b6edce` and `53c8b29` allow the Pie Gatekeeper and Keymaster HAL domains
  to connect to the Trustonic daemon.
- `026e2e8` and `2f4035d` provide a private directory for the relative record
  paths used by the legacy library. The [service](../mtk/tee/GatekeeperService.cpp)
  checks ownership and mode 0700 before changing its working directory.
  The framework gatekeeperd process keeps its own working directory.

## Results

| Check | Observation |
| --- | --- |
| Existing credential after the service change | Verification still failed. Recovery of old records is unverified. |
| Fresh setup and new PIN | Enrollment returned to Settings. Initial verification and unwrap succeeded. The first refresh reported no response. |
| Manual confirmation in Settings | Verification, unwrap, refresh and final challenge succeeded. Settings opened the lock method chooser. |
| Reboot during Goodix tests | The owner unlocked with the PIN and could then use the enrolled finger. |

The clean setup was a diagnostic baseline. These results do not establish a
requirement to wipe data. The test used temporary status logging, disabled
after verification. The service SHA-256 was
`b38b84633674c79626bcc0b75f065723e1d1c63aafc735773ab42da6d9f39ed3`.
