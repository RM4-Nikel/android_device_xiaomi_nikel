# Explicit capture mode diagnostic

Build with the prepared CM13 tree and Java 8 (no SDK/dependency installation):

```sh
python3 camera/tests/modes/build.py /path/to/cm13 /tmp/nikel-capture-probe
```

The separate org.nikel.cameramodes APK never replaces the normal Camera app.
An activity intent selects mode hdr/hht/mfll and camera ID. It takes one JPEG
automatically after five seconds of preview and reports parameter rejection,
camera errors, JPEG write failure, pause or a 90-second timeout. Output JSON/JPEG
is under its app-specific external files directory. Keep parameter dumps and
images outside Git. Default test picture size is 2560x1920 when advertised.

HDR sets advertised scene hdr; HHT sets advertised ZSD on plus recovered OEM
night-shot on; MFLL sets advertised mfb mfll with ZSD off. Readback is checked.
A successful callback is not algorithm proof: inspect the native shot factory,
backend and frame-count logs. MFLL may legitimately auto-skip without a temporary
force property; save and restore any diagnostic property outside this APK.
The APK never changes global properties or installs HALs.

The first physical checks exposed genuine failures; see
[the device report](../../../validation/2026-12-10-camera-modes.md).
After testing, preserve results before removing this diagnostic APK. An unresponsive
advanced capture may require restarting media; verify an ordinary JPEG afterward.

Mode hdr-zsd explicitly tests HDR with ZSD on and checks both readbacks. Mode hdr
continues to test ZSD off; do not substitute the former for the latter result.
