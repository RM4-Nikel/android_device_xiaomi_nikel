# LOS16 Nikel: hardware bring-up before optimization

For the 16 December results, see [A-GPS](los16-agps-20261216.md) and [FM and wired audio](los16-fm-wired-20261216.md). The earlier observations below describe the original build.

Scope: lineage-16.0-test. Preserve the working graphics baseline: SF10/app1,
three framebuffer buffers, native HWC, OpenGL HWUI, partial updates disabled.
No storage erase, CM13/ALPS removal or changes to stable branches. Real hardware
success must be checked beyond service registration. SELinux remains permissive
for bring-up; policy compilation and neverallow checks stay enabled.

## Reference and compatibility boundary

Reference: LineageOS/android_device_xiaomi_mt6785-common, lineage-17.1,
pinned f93a39c4f4a51982be591e326324d70b2dc847ab. Use its subsystem organization,
service/config split, permission XMLs, VINTF declarations and validation approach.
Its native HWC2/Mali-G76, audio effect 5.0 and vendor dependencies cannot simply
replace Nikel HWC1.5/Mali-T880 and Marshmallow-era blobs. Declare only HAL versions
implemented by our built bridge. Do not advertise full/raw camera or Passpoint
merely because the reference tree has those feature XMLs.

## Initial phone audit before this stage

Read-only audit saved outside Git in phone-firstboot/20261213/los16-subsystems-audit.txt.
Android reaches desktop, boot_completed=1, Permissive. Service running does not
mean its underlying hardware works.

| Subsystem | Evidence now | Next compatibility work / validation |
| --- | --- | --- |
| Graphics | Verified HWC/SF10/app1/framebuffer3, user says visually smooth | Preserve; resume optimization after hardware bring-up |
| Bluetooth | Framework hci_thread aborts ~2/sec, btHci null; HCI HAL absent | ARM32 HIDL1 bridge to stock libbt-vendor, power/scan/pair/HFP/A2DP tests |
| Emulated storage | Earlier confirmed no sdcardfs/esdfs kernel support; Pie sdcard backend needs one | Compatible kernel filesystem implementation; mount/read/write without Data wipe |
| Audio | HIDL effect service registered; earlier primary load failed old AudioSystem ABI | Trace exact legacy imports and real behavior; speaker/mic/ring/wired/call tests |
| Wi-Fi | wlan0 property present, Wi-Fi disabled during snapshot | Real HIDL/driver/firmware path, NVRAM preservation, 2.4/5GHz/data tests |
| Radio/SIM | CCCI helpers running, RIL services stopped | libnetutils/legacy RIL ABI and HIDL radio bridge, both SIMs/calls/SMS/data |
| Sensors | sensorservice says No Sensors, devInitCheck -19 | Legacy ALPS HAL to Pie sensors1.0 bridge, events/timestamps/axis tests |
| GNSS | mnld + HIDL service running; agpsd restarting, ICU55 callback import absent | Separate core fix from A-GPS ABI; satellites/fix outdoors/window |
| Camera/media | cameraserver running, zero camera devices | Camera provider/legacy ABI plus storage, both cameras/photo/video/EXIF/codecs |
| Gatekeeper | [New PIN verified in Settings and after reboot](los16-gatekeeper-20261214.md) | Existing credential migration and enforcing policy remain unverified |
| Fingerprint | [Goodix enrollment, rejection, unlock, cancellation and reboot persistence verified](los16-goodix-20261214.md) | Goodix lacks hardware list enumeration. FPC is untested. |
| Thermal/power | power service present, thermal binary cannot import ifc_set_throttle | Port real control, do not stub success; deep sleep/thermals/offline charging |
| Lights/vibrator/IR | HIDL services registered, prior CM13 drivers available | Verify actual outputs and regressions on LOS16 |

## Implementation stages

1. Fix Bluetooth HCI registration and restart loop, preserving stock vendor libs.
2. Restore storage support and foundational thermal/network ABI dependencies.
3. Bring up audio, Wi-Fi and radio with real service-to-driver validation.
4. Sensors/GNSS, camera/media, secure unlock/fingerprint, other peripheral tests.
5. Battery/suspend/thermal checks; SELinux rules from actual logs; production
   enforcement remains a separate acceptance milestone.
6. Optimize measured workloads only after these failures and restart loops are
   resolved. No empty ABI stubs, broad permissive rules or forged capabilities.

Each implementation/fix and report is committed separately. Keep rollback files
outside Git and never publish private keys/calibration/user data. Current stage1
source is device commit 863242f: an ARM32 system-namespace HCI bridge because the
stock libbt-vendor is ARM32-only in system/lib. It declares HIDL1.0 and runs as
bluetooth, not root. It does not request unsupported ambient capabilities in the
init service; future privileged operations must be checked, not silently bypassed.
Subsequent runtime work is documented in
[los16-bluetooth-bringup-20261213.md](los16-bluetooth-bringup-20261213.md): Bluetooth
now reaches ON without the former crash loop. Pairing/audio/BLE tests pending.

## Prepared network ABI candidate

system/core 0e5022b (device 9b868ef, patch0019) implements real CCMNI TX queue
and modem-map ioctls matching the kernel. Both ABI builds passed; previous exports
retained. Optional ARM32 probe passed on phone using only /data/local/tmp:
invalid requests rejected and genuine nonexistent-interface ioctl error propagated.
The system libnetutils has NOT been replaced and RIL has not been enabled by this
step. Active calls/data, thermal throttle ABI and radio HIDL remain separate gates.
No real modem/network interface was changed by the negative-path probe.
