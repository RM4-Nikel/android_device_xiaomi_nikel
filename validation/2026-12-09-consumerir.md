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
