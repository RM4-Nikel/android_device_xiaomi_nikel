# Explicit HDR / HHT / MFLL device checks

2026-12-10. Working normal-camera source-stack baseline: camera-next results.
No camera DSO, Boot, recovery, tuning, metadata provider or OTP was changed in
this test. A separate diagnostic APK was built with the existing CM13 tools.
It stores requested/applied parameters and reports success only after a JPEG
callback and file write; that alone does not prove a specific algorithm ran.
Actual factory selection is checked separately in native logs.

| Test | Confirmed path | Result |
| --- | --- | --- |
| Ordinary app HDR toggle | 0 normal, scene auto | User saved/opened JPEG; this does not exercise HAL HDR |
| Explicit HDR | scene hdr readback, shot 0x6 hdr | 90 s client timeout, no JPEG; last recorded transition is forceStopAndCleanPreview / stopPreview |
| Explicit HHT | ZSD on, night-shot on, shot 0x18 ZSD HHT | No JPEG, blocked pausePipeline; reproduced in fresh media process |
| Explicit MFLL | mfb mfll, four capture/blend frames requested, shot 0x14 MfllShot | Native null dereference during MFCNode actor init, no JPEG |

## Evidence and limits

The first verbose rotating log lost the ordinary-app capture because register
logging exceeded the retained window. It was repeated with a focused logger,
which proves that UI HDR still selected normal capture. This successful normal
JPEG must not be presented as HDR validation. The explicit APK accepts only
advertised HDR/ZSD/MFLL capabilities and verifies parameter readback before capture.
HHT's OEM night-shot parameter is the recovered source protocol; selected shot
0x18 is native confirmation of routing, not completed HHT blending.

HDR was tested with ZSD off. Camera service did not crash, but no factory/backend
completion was observed. A later debuggerd sample found idle binder threads, so
the log does not prove an indefinitely blocked stopPreview call; preserve the
90 s timeout and last recorded stage rather than claiming a specific deadlock.

HHT first followed HDR in the same process, then was repeated after media restart
and the MFLL test crash. The clean repeat uses PID 9302, confirming independence.
The capture worker waits for a mutex in RequestThread::pausePipeline while the
request worker waits inside P1 queue during LegacyPipelinePreview::submitSetting.
The repeated statistics errors belong to this failed advanced-mode attempt,
not the preceding successful ordinary-camera test. Algorithms did not produce a
validated merged JPEG.

MFLL used a temporary mediatek.mfll.force=1 solely to avoid an automatic low-ISO
skip. Native logs report capture_num=4, blend_num=4 and doMfb=1, then MfllShot.
The original property was saved and restored with readback after the crash.
Backtrace resolves to NodeActor<MFCNode>::onInit in batch6/sdk/v3/pipeline/PipelineContext.h:199.
Available MFCNode.cpp:563 implements createInstance as return NULL; the actor then
dereferences it. Build/loader success therefore does not provide a working MFC
factory. Do not substitute a success stub or mark source MFLL complete.

## Recovery and next work

The camera libraries remain exactly the previously tested baseline. Stop only the
diagnostic app/logger, restore temporary properties, restart media after the
blocked capture and verify an ordinary JPEG before closing this test. The final
control result is recorded in the [results manifest](2026-12-10-camera-modes-results.json).
Native ARM64 capture was not tested. Raw images, parameter dumps, logs and stacks
remain private under the local advanced-camera phone-test session, outside Git.
No ROM ZIP or GitHub push was performed.

Next implementation work is the preview/request/P1 transition for HDR/HHT and
real MFCNode factory recovery with a null-node failure guard. This report records
failing advanced-mode checks, not successful HDR/HHT/MFLL support.

## Final control and cleanup

The isolated HHT repeat also returns capture_timeout after 90,086 ms, with the
same pause/request/P1 wait. All temporary MFLL properties were restored with
readback. The dedicated diagnostic APK was removed after its results were pulled.
Only this session's logcat processes were stopped by exact command-line match,
and all session log files were saved locally.

After media restart, the unmodified ordinary app saved an 868,030-byte JPEG at
1920x2560. Transfer SHA-1 matched and full Pillow decoding passed; mediaserver
remained PID 9417 before/after capture. /system is read-only and SELinux Enforcing.
The ordinary working baseline is retained. These checks did not install new
camera libraries or fix the advanced-mode failures. Fixes are the next task.
