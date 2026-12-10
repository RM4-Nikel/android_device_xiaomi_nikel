# Ordinary Camera HDR toggle check

2026-12-11. Check only; no application, HAL or firmware binaries changed.

The ordinary com.android.camera2 app on main camera 0 initially displayed HDR
off. Its visible HDR button was switched on; UI hierarchy confirmed the Russian
HDR-on accessibility label. App preferences recorded global pref_camera_hdr_key=1
and camera_0 pref_camera_scenemode_key=hdr. A photo was taken with the ordinary
shutter button, without the native diagnostic APK.

Despite that UI state, native PID 14822 logs at 00:12:48 select shot mode 0 normal,
then updateShotInstance 0 / NormalShot. No Morpho HDR invocation was observed for
that capture. The saved 1187486-byte JPEG fully decodes at 2560x1920 and its
transfer SHA-1 matches, but this is not HDR validation.

The UI was then restored to HDR off and its off label checked. The ordinary
control at 00:14:12 also selects mode 0 / NormalShot; its 1145015-byte JPEG fully
decodes at 2560x1920 with matching transfer SHA-1. Mediaserver remains PID 14822.
Only this check's logger was stopped; photos and raw logs stay private locally.

Source inspection finds an existing PhotoModule HDR button callback that writes
scene hdr and calls updateParametersSceneMode/applySettings. Therefore the
observed mismatch is established, but its exact failing boundary is not yet
proven: do not conclude from the UI preference alone that hdr reached the HAL.
Next work is to trace actual outgoing Camera.Parameters and readback through
PhotoModule / portability / ParamsManager. Explicit native HDR tests from the
[previous report](2026-12-11-camera-hdr-sensor.md) remain valid; the ordinary UI
toggle still does not exercise that path in this test.

The two causes were subsequently fixed; see the [successful ordinary-app HDR-on/off check](2026-12-11-camera-ui-hdr-fix.md).
