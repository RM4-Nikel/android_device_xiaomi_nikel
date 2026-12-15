# Nikel · Jelly and Mali on Android 9

Device branch `lineage-16.0-test`, userdebug, WebView 138.0.7204.63, Jelly 9 (28).

## Reproduction

Open a loopback-only, non-cached test page with an animated 1024×960 2D canvas in Jelly. Scroll, go Home, request HIDDEN trim, open the same URL again and switch to Display settings and back. Repeat with BACKGROUND, MODERATE and COMPLETE trims. Check for the original process and moving pixels before and after. No deliberate system-wide memory exhaustion is required.

The original build aborted twice during the test (05:54:22 and 05:56:31, device clock). The Mali kernel log showed GPU page faults and JOB_READ_FAULT. The driver reported execution failure and 0x505. In HWUI the fatal check on glFinish surfaced the error during CanvasContext::trimMemory. The driver fault precedes cache cleanup. The specific invalid GPU access inside the proprietary stack remains unresolved.

## Experiments

- Switching the WebView layer to software avoided an abort in six cycles but the heavy canvas had a 150 ms median frame time. The final motion check failed. Discarded.
- ARM32 still lost the WebView GPU context.
- Disabling only GPU rasterization still produced page faults. Disabling only accelerated 2D canvas still produced SIGABRT.
- With both switches a first complete six-cycle run kept the same PID and moving canvas. A later USB disconnect interrupted a separate run, excluded from completed counts.

## Scope and rollback

Keep the original app, HWUI, HWC, kernel and error checks. The two switches affect all new WebView processes on this debug device. CPU usage and frame time can increase. This is a compatibility workaround for the observed workload, not a general fix for Mali memory management.

For userdebug and eng the device build installs the flags under /system/etc and a post-fs-data init rule. A pre-existing developer override takes precedence. Production user builds are excluded. The current phone uses the same flags directly in /data/local/tmp/webview-command-line, originally absent. This manual file can be removed after checking its contents against the supplied config. Restart affected apps to retest. On a build with the init rule, revert the device change before removing the matching symlink for a permanent rollback.

The original Jelly APK and both original HWUI libraries are saved locally. The app was reinstalled with the original APK as an ARM64 update during testing. No HWUI library or boot partition was flashed. No app data reset was used.

## Final validation of 4837598

Two consecutive runs after reconnecting USB completed all 12 Display settings round trips and two Home/reopen cycles in PID 7721. All four motion samples passed. Continuous filtered logcat showed no GPU page fault, lost shared context, GL error, fatal signal or Jelly ANR. The process survived a final Home transition. Aggregate gfxinfo for this process reported 2,740 frames, median 20 ms, p90 26 ms and 69.27% janky frames on the animation workload. Smooth 60 fps is not established.

Jelly and the two debug config targets built successfully. The final APK matches the original SHA-256 `1306472b75b1b51b648bf0db1cafbae52b44fcd0b2fb88eb9bb59479003e2d7b`. The flags on the phone matched the build output byte for byte. No complete ROM was flashed, so boot-time creation of the symlink is untested.
