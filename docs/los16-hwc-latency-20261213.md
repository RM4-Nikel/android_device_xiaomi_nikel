# HWC 1.5 latency investigation, 2026-12-13

Status: unresolved. Current candidate changes SF phase from 1 ms to 6 ms;
post-boot frame measurements pending because USB disconnected. Three framebuffer
buffers remain enabled. No data wipe or kernel change.

## Baseline and rollback

With three buffers and native HWC Device layers: median 34 ms / p90 48 ms,
34 missed Vsync in a short swipe sample. User confirms no stripes but lag.
Client composition: median 15 ms / p90 18 ms, no missed Vsync; no stripes.
These compare composition paths, not a complete hardware validation.

Workspace phone-firstboot/20261213/rollback contains both installed
libhwc2on1adapter-before-latency-{arm,arm64}.so and full
boot-before-hwc-backpressure.raw.img. It also contains configstore-before-phase6,
the working three-framebuffer service before the phase experiment. Original
configstore-before-fb3 is the older two-buffer service; do not confuse them.

## Call timing (diagnostic only)

hardware/interfaces c0084b3 adds opt-in debug.hwc.profile_calls=true. Device
daf4410 tracks patch 0015. Both ABI builds passed and retained prior exports;
installed root:root 0644 with vendor_file label and matching candidate hashes.
Profiling is false by default and switched off after capture. Fence order,
ownership and buffer queue depth are unchanged.

134 recorded calls each (initial startup plus post-boot launcher sample):
- prepare median 200.5 us, p90 241 us, max 358 us.
- set median 193 us, p90 239 us, max 880 us.

The HAL calls themselves do not explain the 34 ms UI latency. This does not yet
prove which asynchronous worker, fence or queue causes the wait. DeferredFence
semantics were inspected but not removed: HWC1/HWC2 fence meanings differ.

## Negative tests, restored

Device a9608f6 tested debug.sf.disable_backpressure=1. Acquire/release fence
synchronization stayed enabled. Same kernel and DTB; Boot verified/read back.
Runtime sample: median 34 ms / p90 53 ms, 31 missed Vsync, active Device layers.
No improvement. Source reverted by 8c64f0a. Prior full raw Boot restored and
verified by byte-for-byte full-partition readback. No backpressure property
remains in current Boot.

Stock HWC disassembly confirms debug.hwc.trigger_by_vsync is read in constructor
and dump(), default 1. Temporary runtime 0 plus dump reload: median 34 ms,
p90 53 ms, no improvement. Returned to effective stock default 1 plus dump.
This is not a source patch or an accepted fix.

## Independent SF phase candidate

Device 3b68e54 sets only SF_VSYNC_EVENT_PHASE_OFFSET_NS := 6000000 in BoardConfig.
Application phase stays 1 ms, framebuffer buffers stay 3, layer triple buffering
stays disabled. Rebuilt/installed configstore only, no new kernel/Boot for this
candidate. Prior three-buffer configstore saved, root:shell 0755 and
hal_configstore_default_exec labels verified. Candidate SHA256:
c1b4057b8f7f5db38028b7e5882e9d7f9a406dcf23038eb85414509516c6a2d7

Runtime dump confirms app phase 1000000 ns, SF phase 6000000 ns, three framebuffer
buffers. USB disconnected before the post-boot launcher sample. No performance
or visual success is claimed. Hardware overlays must stay enabled for the next
test. Both earlier optional fence diagnostics remain disabled by default.

To revert the current candidate in TWRP, restore configstore-before-phase6 at
/system/vendor/bin/hw/android.hardware.configstore@1.1-service, root:shell 0755,
hal_configstore_default_exec label, then reboot. Revert source 3b68e54 as well.
Three framebuffer buffers remain present in that rollback service. Data is not
cleared. None of these experiments has been pushed or included in a new full ZIP.
