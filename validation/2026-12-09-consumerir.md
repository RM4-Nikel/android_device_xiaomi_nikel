# ALPS consumer IR validation — 2026-12-09

## Initial state and rollback

The phone exposes consumer_ir and hasIrEmitter=true. A temporary ordinary APK,
requesting only normal TRANSMIT_IR permission, queried the public API successfully:
30000, 33000, 36000, 38000, 40000 and 56000 Hz (six point ranges).
No root ADB or new device permissions were enabled. /dev/irtx remains system:system
0660 from existing ueventd rules; a direct shell read is denied, as expected.
The phone already has Mi Remote installed.

Both currently installed HALs were preserved privately:
/home/ma3axata/nikel-validation/2026-12-09/consumerir/.
ARM32 lib-consumerir.before.so: 18440 bytes, SHA256
f209e46a1f84b49990f2b2a330a4e1f1d6f48b31ca8335eca61a57ad652b3fc0.
ARM64 lib64-consumerir.before.so: 10544 bytes, SHA256
820c39ae7793676cdebdf582db8f348024433a631f18fc41117ddd756736f0a4.
These are pre-change installed providers, not a claim of a TV-validated rollback.

## Source and driver review

The selected ALPS import is hardware/mediatek/consumerir/consumerir.c, currently
outside the versioned device repository. The original source checksum is retained
in consumerir/ALPS-SHA256SUMS and the original file is saved in the private folder.
The MT6797 kernel reference uses IRTX_IOC_SET_CARRIER_FREQ (_IOW R/0/u32), then
write of a packed bitmap: one bit per microsecond, starting mark, alternating
marks/spaces. Writes return a byte count; the HAL API instead requires zero on
success and a negative error on failure. No kernel change is needed from this
review alone.

Source defects found: check_prop_match compares the supplied expected string
with the literal enable value instead of the actual property, so any nonempty
LG-test property can substitute an unrelated TV-power pattern. ioctl failure
can return success. Successful writes return bytes rather than HAL success=0.
The bitmap uses signed 1<<31, unchecked malloc, signed total-length arithmetic
and no independent argument validation. The built-in LG test leaks its bitmap.
The observed test properties were empty; no hidden TV power command was enabled.

The TV is Skyworth 32E3 Opera TV. Physical carrier/emission and TV response are
pending. A successful public transmit() return alone cannot prove reception.

## Confirmed runtime blocker

The first public-API transmission returned without an application exception,
but ConsumerIrHal logged open(/dev/irtx) errno=13 and ConsumerIrService logged -1.
The user reported no TV reaction. Kernel audit showed system_server read/write
access denied to /dev/irtx with generic device label, permissive=0. This confirms
that an API return alone was insufficient and the test did not reach hardware.
The existing DAC rule already specifies system:system 0660. A dedicated
nikel_ir_device label and only system_server chr_file getattr/open/read/write/
ioctl access are added; no generic device permission or shell device grant.
Matching rebuilt Boot/sepolicy/file_contexts must be installed for this change.

## Stock driver contract differs from generic ALPS

After the label fix the request reached the HAL but ConsumerIrService reported
-EIO. Offline stock-kernel disassembly establishes that its dev_char_write loops
through input u32 words, sums them as durations and generates PWM internally.
The stock MIUI ARM64 HAL normal transmit path at 0xe64–0xe70 passes the original
pattern pointer and pattern_len*4 to write. Generic ALPS bitmap packing therefore
feeds wrong units to this driver. Neither a TV code sweep nor a permissive policy
would correct that wire mismatch. The Nikel adapter now forwards validated pulse
durations directly, with no bitmap or transmission-time heap allocation.
The earlier generic packing test proves only the generic ALPS encoding and is
superseded by tests for the actual Nikel raw-duration contract.

## Final build and installed result

Commits: 77a205e (audit/backup), 7fc82a4 (HAL validation/error handling),
32d0fd7 (host tests), 62ec312 (device label/scoped policy), c45dc37 (actual stock
raw-duration contract), a658fb9 (ordinary ALPS product selection).

The source candidate is device-owned in consumerir/ and retains the original
Apache notice. Built ARM32/ARM64 ELF/HMI and strong dynamic symbols passed against
the working libc/libm/libdl/libc++/liblog closure. Final candidate build passed
in 38 seconds; ordinary consumerir.mt6797 and _32 targets passed in 40 seconds,
with both compile lines referencing device/xiaomi/nikel/consumerir/consumerir.c.

Host ASan/UBSan tests pass for the real raw-u32 duration contract (including
32/33-us marks), limits through 2 seconds, null/negative/overflow input,
allocation failure on open, open/ioctl/write/partial-write errors, single-write
semantics and complete cleanup. The unsafe LG/property-controlled replacement
path is removed. Success returns 0, real errors propagate negatively.

| Installed candidate ABI | Bytes | SHA256 |
| --- | --- | --- |
| lib | 14044 | 63b16a7fd08916273ad22a94834ae1fdf808e19c246852970fd2920534dcba75 |
| lib64 | 10240 | 89d96bab69a5130c5af792290b7d9cb5b693c63d0e289eaa93d646a500b5adc0 |

The matching Boot built in 42 seconds and passed verify-boot.py with the existing
step-resume kernel/DTB. SHA256
a223ce8e6de768b696543a37f0905fdbbf2551a0665a5ed257cd125993417787,
9854976 bytes. Ramdisk checks confirmed new IR file context/policy and retained
ro.nikel.power_hal=1 / ro.secure=1. Fresh pre-change Boot partition backup matches
the known working step-resume/power image. Initial install wrote both libraries
and this Boot with byte-verified readback. The subsequent raw-duration correction
replaced only the two HALs; the IR policy Boot was independently checked unchanged.
System GPS/audio/etc libraries, Data and factory/calibration partitions were not
replaced or wiped. Final global SELinux is Enforcing and power HAL flag remains 1.

## TV validation

A single 38 kHz NEC/MSB Skyworth VOL+ command (0x707028D7, 67 slices, 65720 us)
was used throughout. The public profile comes from
[the Skyworth 24E510 project](https://iot-kmutnb.github.io/blogs/mini-projects/esp32_ir_remote/);
model compatibility was not assumed: the user physically confirmed it on
Skyworth 32E3 Opera TV after the actual driver-format correction. One VOL-
(0x7070A857) then decreased volume back; the user confirmed both changes.

After the final correction, ConsumerIrService has no Error transmitting record
in the captured current-boot IR log, and the captured kernel log has no /dev/irtx
AVC. This plus TV response validates the full app -> framework -> HAL -> driver
-> physical IR -> TV path at the requested 38 kHz. API frequency enumeration
still returns the original six point ranges. Other carriers, range/signal power,
long/repeat protocol frames and other brands remain untested.

The temporary APK was uninstalled after the tests. No debug property or new app
permission override was left behind; the pre-existing Mi Remote app was untouched.
The source HAL and IR-policy Boot remain installed. Exact pulled working copies
and the matching Boot are saved privately under consumerir/working/ with hashes.
All pre-change backups remain alongside them. No GitHub push or full ZIP was made.

## Reproduction and package selection

Apply the recorded provider-selection patch once to the existing ALPS import:

```sh
git -C hardware/mediatek apply ../../device/xiaomi/nikel/patches/hardware-mediatek-consumerir-provider.patch
```

This skips only the old generic imported IR recipe when the device-owned source
is selected. NIKEL_BUILD_ALPS_LIBRARIES=true now defaults
NIKEL_BUILD_CONSUMERIR_FROM_SOURCE=true; standalone source selection is also
available. It builds consumerir.mt6797 for both ABIs and overrides the stock copy
paths. The general non-ALPS product selection still keeps its stock fallback.
To build the ordinary provider in the existing Java 8/Python 2 environment:

```sh
export NIKEL_BUILD_CONSUMERIR_FROM_SOURCE=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j6 consumerir.mt6797 consumerir.mt6797_32
```

The independent NIKEL_BUILD_CONSUMERIR_CANDIDATE=true target remains available
when source replacement is not enabled; its distinct consumerir.nikel_candidate
basename was used for the physically tested checkpoint. Ordinary provider builds
use the same C implementation but their ELF module-name metadata differs.
The matching Boot/policy must accompany either installation. Future full ZIPs
must also retain the existing working ALPS/power flags documented elsewhere.

Rollback of this task: in TWRP restore both lib-consumerir.before.so and
lib64-consumerir.before.so to system/lib{,64}/hw/consumerir.mt6797.so, with
root:root 0644 system_file context, and restore boot-before.raw.img to Boot to
return to the exact pre-task policy. Do not wipe Data. The pre-task provider was
not physically TV-validated; it is retained for restoring the previous ROM state.

Private artifacts, working checkpoint and logs:
/home/ma3axata/nikel-validation/2026-12-09/consumerir/.
