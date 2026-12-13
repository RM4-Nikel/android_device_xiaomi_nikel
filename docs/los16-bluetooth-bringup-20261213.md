# Bluetooth HCI bring-up on LOS16

Confirmed: controller firmware initializes, HIDL HCI is registered, Android
Bluetooth state is ON for over five minutes, crash counter remains zero. User
search/pairing validation is pending. A2DP/HFP/BLE peripheral tests are not yet
claimed. Graphics remains SF10/app1, framebuffer3, native HWC. No Data wipe.

## Implemented compatibility

- Device 863242f: ARM32 system-namespace HIDL1.0 HCI bridge, matching the existing
  ARM32-only stock libbt-vendor. Real VINTF declaration and non-root bluetooth UID.
- 3271c6d: replace removed net_bt_stack name for /dev/stpbt. Before correction
  kernel node stayed root:root 0600. Updated ueventd now creates bluetooth:bluetooth
  0660. Numeric supplementary GID3008 preserves access to the existing factory
  record without changing its ownership.
- 60f4f22: read/validate first six bytes of the real factory BT_Addr record (ALPS
  ap_nvram_btradio_struct), publish its address using the standard Bluetooth
  property. Reader opens O_RDONLY, never creates calibration or random identity.
  No device MAC is committed. Narrow record label/read permission added.
- hardware/interfaces 6ce59f8 +7eafd41, device ac8c389 +6e30095: optional single
  write H4 transport selected by Nikel bridge. Old kernel STP handles each driver
  write as a frame; writev fallback split H4 type/payload. Full packet write
  matches ALPS H4 behavior. Packet size bounded, short writes remain errors.
- system/bt 54d754a, device d00036d: disable only optional BLE Data Length
  Extension for this legacy firmware. ANR address resolves to controller.cc:231,
  waiting at LE Read Maximum Data Length. ALPS does not issue this newer maximum
  query. Basic BLE remains enabled; no synthetic buffer limits or completions.

Patches 0016/0017 apply to hardware/interfaces; 0018 applies to system/bt.
These per-device switches default off on other devices. Both ABI implementation
and stack builds passed; kernel unchanged. SELinux remains permissive for overall
bring-up; not an enforcing-compatibility claim. Actual vendor-library AVCs beyond
the factory reader still require review before enforcement.

## Device evidence

Before: framework btHci null, abort/restart roughly twice per second. After HIDL
registration: missing factory address abort fixed. Firmware commands initially
corrupted; single-write fix completes firmware in ~0.058s. Subsequent ANR was
located with saved native trace and symbols, then optional DLE capability disabled.
Current: boot_completed=1, vendor.bluetooth-1-0 running, Bluetooth ON, zero crashes
at 5m18s observation. Device /dev/stpbt correct DAC; factory record retains root
and historical group3008, specific nikel_bt_nvram_file label.

Installed hashes:
- HCI service 4f2dd8c2ab61daa9255b2fb8f0dcbe7cc8b930bdfc6f79b2188883a3e9e97d7f
- ARM32 HIDL impl 764ef3baeb49e46bb9a224fa62115308d066e842dffdfa8265dec502360bad05
- ARM32 stack 84ba42936fb7d7c47259fe2718994120727d0ac8db33275991d5a673145bac34
- ARM64 stack 42b2fe8365a34783408c60f5b3be9cbf85b0ab90e05dbb1d05bf61f54cb55bc6
- Boot 1d8a9e96d1d5f15d02cb9f7b81e539e17ff60bbbd941321fe17aef5a460acf9d
  (same kernel dce53b2c..., unchanged DTB/Binder, readback matched).

## Rollback and limits

External workspace phone-firstboot/20261213/rollback/bluetooth-hidl contains the
original VINTF manifest, raw Boot before new permissions, and both original
libbluetooth.so ABI copies. Newly added service/init/HIDL impl were absent before
this stage: remove those exact added files and restore saved manifest/stack/Boot
through TWRP for a full stage rollback. Reset the temporary Bluetooth transport/
quirk properties by reboot after removing service selection. Factory NVRAM is
not restored/erased by this procedure; factory address was published to the normal
persistent Bluetooth property, not fabricated. Preserve pairing data unless the
user explicitly requests otherwise. No other user data needs wiping.

Logs/ANR contain device identifiers and remain outside Git. No complete ZIP was
rebuilt, no repositories pushed. User pairing, audio routes, incoming/outgoing
Bluetooth calls, BLE devices, suspend/reconnect and stability tests remain gates.
