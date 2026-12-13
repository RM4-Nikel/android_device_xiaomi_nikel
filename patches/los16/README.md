# LineageOS 16 platform patches

Apply with git am from the indicated platform checkout before building Nikel.
These patches are independent of the archived CM13 patch queue.

- build/make: `0001-build-copy-overrides.patch` registers and imports
  PRODUCT_COPY_FILES_OVERRIDES, then filters copied prebuilts by destination.
  This prevents stock copies from replacing selected source HAL modules.

- Apply `0002-build-copy-overrides-readonly.patch` after 0001: filters through a
  working list, respecting Pie readonly product variables and logging overrides.

- system/core: `0003-core-mtk-xlog.patch` restores the bounded legacy MTK
  xlog ABI through the existing liblog writer; includes a host formatting test.

- packages/apps/FMRadio: `0004-fmradio-clang-unused.patch` removes dead locals
  and marks parameters unused only where the configured implementation ignores them.
  Compiler warning/error policy is unchanged.

- packages/apps/FMRadio: `0005-fmradio-jni-arguments.patch` completes unused
  JNI argument cleanup and removes the inactive signal handler.

- packages/apps/FMRadio: `0006-fmradio-dead-scan-flag.patch` removes an
  unreferenced static flag diagnosed after JNI arguments were fixed.

- external/tinycompress: `0007-tinycompress-multilib-uapi.patch` uses Bionic
  per-ABI UAPI instead of exporting the whole ARM64 kernel header root into ARM32.
  For Nikel, eight compressed-audio struct sizes and sixteen ioctl numbers
  match the exported kernel sound headers in ARM32 and ARM64 compile probes.

- frameworks/native: `0008-native-mtk-egl-query-abi.patch` exports the legacy
  MTK C++ implementation-query name and forwards to Pie EGL with identical
  display validation and error semantics. Fixes the libgem load failure observed
  in first-boot pmsg; no fake extension/vendor strings are returned.

- bionic: `0009-bionic-mtk-libm-symbol-versions.patch` retains three ARM32
  Mali EABI conversion imports at LIBC_PRIVATE while preserving their actual
  compiler-rt implementations and current LIBC_DEPRECATED exports. Includes
  an optional ARM32 test of both symbol versions and expected numeric results.

- bionic: apply `0010-bionic-mtk-libm-arm-map.patch` after 0009. Pie uses
  checked-in architecture maps; this is the generated ARM linker map for the
  added legacy version node. Other architecture maps remain unchanged.

- bionic: apply `0011-bionic-mtk-libm-symver-node.patch` after 0010. Explicit
  .symver aliases select LIBC_PRIVATE without duplicate symbol assignments in
  the linker script; strict linker warning checks remain enabled.

- bionic: `0012-bionic-mtk-pthread-tid-version.patch` preserves the codec
  __pthread_gettid@LIBC binding through pthread_gettid_np and retains the current
  LIBC_PRIVATE version. Extends the ARM32 test to main and worker thread IDs.

### 0013: acquire-fence diagnostic (experimental)

`0013-native-acquire-fence-diagnostic.patch` adds an opt-in runtime switch
`debug.sf.cpu_acquire_fence=true` to BufferLayerConsumer. It uses the existing
kernel fence wait instead of EGL server-side wait. Default behavior is unchanged;
no fence is skipped and no timeout is shortened. This tests legacy Mali window
transition tearing while client composition is active. Runtime validation pending.

### 0014: client-frame completion diagnostic (experimental)

`0014-native-client-frame-completion-diagnostic.patch` adds opt-in runtime
`debug.sf.finish_client_frame=true`. After client composition, RenderEngine
finishes its GPU work before target handoff. The ordinary synchronization stays
in place. Default is false; this can cost latency and is not a production fix.
Patch 0013 did not eliminate visually confirmed transition tearing; leave its
`debug.sf.cpu_acquire_fence` false when testing 0014 independently.

### 0015: HWC1 call timing diagnostic

Apply `0015-hwc1-call-timing-diagnostic.patch` to hardware/interfaces.
`debug.hwc.profile_calls=true` logs monotonic prepare/set durations in microseconds.
Default logging is off. Fence ownership, ordering and queue depth are unchanged.
This measures potential HAL blocking; it is not a latency fix.

### 0016: packet-atomic H4 writes for MTK STP

Apply to hardware/interfaces. Nikel HCI bridge selects bluetooth.h4.single_write
before loading the HAL. It sends type+payload in one driver write, matching ALPS
H4 and the STP character driver. Default writev path remains for other devices.
Oversized packets fail; short writes remain errors, never forged completions.

### 0017: explicit H4 property dependency

Apply to hardware/interfaces after 0016. Declares libcutils on the static HCI
module that now directly uses property_get_bool, including its other consumers.

### 0018: optional BLE DLE compatibility

Apply to system/bt. Nikel bridge selects bluetooth.legacy_no_dle_max for firmware
that stalls at LE Read Maximum Data Length (ANR resolved against controller.cc).
Clear only the optional DLE feature before capability-dependent requests; never
fabricate a command completion or buffer limit. Other devices default unchanged.
Runtime validation pending; this does not disable basic BLE.

### 0019: real legacy CCMNI control ABI

Apply to system/core. Adds ifc_set_txq_state and ifc_ccmni_md_cfg using the
existing Nikel CCMNI kernel ioctls, with local CLOEXEC sockets and real errors.
Modem indices constrained to kernel MAX_MD_NUM=5. Optional ARM32 negative-path
probe never operates on a real modem interface. This is not a working-radio claim
and does not implement the obsolete netd setthrottle protocol.
