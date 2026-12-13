# Three framebuffer buffers: isolated device test

Status: installed and tested with hardware overlays disabled. User confirms
transition stripes/tearing disappeared and smoothness is normal in this mode.
With hardware overlays enabled, user confirms no transition stripes but latency
returns. The native HWC device-layer performance and all graphics/video paths
must not be marked fixed.

Source commit `78b153d` changes only BoardConfig.mk:
`NUM_FRAMEBUFFER_SURFACE_BUFFERS := 3`. Layer triple buffering remains disabled.
Both optional fence diagnostics are false by default and are not enabled in Boot.
No VSYNC phase, EGL renderer, kernel, panel or GPU driver changes are included.

On Pie, hardware/interfaces/configstore/1.1/default/surfaceflinger.mk passes this
value to the configstore service. SurfaceFlinger reads maxFrameBufferAcquiredBuffers;
FramebufferSurface uses that value minus one for its consumer. This is separate
from the layer-queue ro.sf.disable_triple_buffer experiment previously reverted.

Built android.hardware.configstore@1.1-service successfully. Ninja compile flags
contain -DNUM_FRAMEBUFFER_SURFACE_BUFFERS=3. ELF NEEDED dependencies match the
previous service. Installed only this service through TWRP; no Data/Cache wipe,
no Boot replacement. Full installed-file readback matches the candidate.
Ownership root:shell, permissions 0755, hal_configstore_default_exec SELinux label.

Candidate SHA256:
53eb9fa55e9fb465961635d29f305a64ca468342f78d273f62ec9dc8a193c317
Previous service SHA256:
89de617e14d2e8ec1bc381f270802c37e1bf65202bc66cbec5c5ed7262622143

After USB reconnection, Android reports boot_completed=1. SurfaceFlinger reports
NUM_FRAMEBUFFER_SURFACE_BUFFERS=3, DISABLE_TRIPLE_BUFFERING and hardware composer
disabled (all visible layers client composed). HWUI uses opengl; partial updates
are false. Both optional fence diagnostics are explicitly false.

Repeated short launcher swipe sample: 141 frames, 58 janky (41.13%), median
15 ms, p90 18 ms, p95 20 ms, p99 24 ms, zero missed Vsync. Previous two-buffer
client-composition sample median 16 ms, p90 19 ms. This small numerical difference
alone is not a robust benchmark result. The visual outcome is independently
confirmed by the user after Settings/Home/Recents transitions: stripes gone,
normal smoothness. No SurfaceFlinger crash or fence-wait error was found in the
collected 1500-line log fragment; unrelated HAL failures remain outside this test.

Installed configstore SHA256 matches the candidate; root:shell 0755 and original
hal_configstore_default_exec label verified in Android. Boot was not replaced.
The user-controlled Disable HW overlays switch remains enabled for this test;
it resets at reboot. The subsequent overlays-enabled validation is recorded below.
No full ZIP was rebuilt or flashed as part of this test.

Backups in the external workspace, phone-firstboot/20261213/rollback:
- configstore-before-fb3: original installed service for this test.
- boot-before-framebuffer3.raw.img: full 16 MiB Boot partition, preserved unchanged.
  SHA256 ddd575604f962984b02ab5745a14fad365375b68114b0ad2bf32c80baa59d30c

To revert this experiment, restore the saved configstore at
/system/vendor/bin/hw/android.hardware.configstore@1.1-service via TWRP,
root:shell 0755, hal_configstore_default_exec label, then reboot. No Data wipe
is needed. Revert the separate source commit to make subsequent builds match.

The MT6785 reference uses three framebuffer buffers, but has different Mali and
native HWC2. It is configuration evidence, not proof of compatibility or a fix:
https://github.com/LineageOS/android_device_xiaomi_mt6785-common/blob/f93a39c4f4a51982be591e326324d70b2dc847ab/BoardConfigCommon.mk

## Hardware overlays enabled: comparison

User switched Disable HW overlays off. SurfaceFlinger confirms three framebuffer
buffers and three visible Device-composed layers; layer triple buffering stays
disabled. Both fence diagnostics false, boot_completed=1. No system files were
changed for this comparison.

Same short launcher swipe sequence: 106 frames, 98 janky (92.45%), median 34 ms,
p90 48 ms, p95 53 ms, p99 65 ms, 34 missed Vsync. Three-buffer overlays-off
reference: median 15 ms, p90 18 ms, zero missed Vsync. No SurfaceFlinger crash or
fence-wait error found in collected log fragment. These samples identify a
substantial composition-path difference, not the precise defective function.

User confirms no stripes/tearing but noticeable lag returns. Thus the current
three-buffer setting passes this transition visual check in both composition
modes, while native HWC layer performance remains unresolved. Overlay state is
left enabled after this test; original service and unchanged Boot backups remain
available. Full video/camera validation and a rebuilt complete ZIP are pending.
