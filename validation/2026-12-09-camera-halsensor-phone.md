# ALPS sensor controller: phone validation, 2026-12-09

The canonical `libcam.halsensor.so` candidate and private B6 metadata provider
were installed in both ABIs through TWRP. All four hashes were checked in TWRP
and read back from Android. Stock rollback libraries and the original Boot were
saved privately; Data was not wiped. No Boot, kernel OTP or B6 tuning changes
were made for this test. No full ZIP was rebuilt. The source and reports are published separately from binaries.

## Results

- Android boot completed, SELinux remained Enforcing, two cameras enumerated.
- Probe: rear JPEG 4160x3120, front JPEG 2560x1920; both 1080p H.264/AAC videos
  decoded on the host. These tests do not prove a sustained 30 fps.
- Rear autofocus was explicitly requested and returned success. The user subsequently confirmed normal rear autofocus and sharpness in the
  ordinary Camera; the front camera advertises fixed focus.
- Probe preview artifacts persisted after using the preferred front preview
  size 1920x1088. An identical stock-controller A/B reproduced the same defect.
- The user confirmed normal front recording preview, including tilt, saving and
  playback in the ordinary Camera application with stock, then restored ALPS.
  The user also confirmed rear focus/clarity and withdrew the later concern about
  front darkness/softness: both cameras work as before. A proposed matched-light
  photo comparison was cancelled before captures or a HAL switch.
- Post-test logs contained no `Fatal signal`, `FATAL EXCEPTION`, `dlopen failed`
  or unresolved-symbol errors. MTK decoder activity was present. Repeated
  `FreeBuffer` teardown errors remain; they did not accompany an observed crash.
  Other platform/SELinux messages also remain; this is not an error-free log.

## Scope and follow-up

The phone remains on the ALPS controller. Stock B6 metadata is still supplied by
an isolated proprietary provider; this is not a fully source-built camera stack.
The existing default product selection and latest full ZIP are unchanged.
Both cameras are accepted as working for the tested photo/video use. This does
not establish all modes, lighting conditions or full private ABI equivalence.
The opt-in 3DNR-off probe was diagnostic only; no system denoise setting or HAL
algorithm was changed, and no denoise fix is claimed.

Private evidence is under workspace `camera-research/2026-12-09-halsensor-phone/`:
`normal-camera-alps-readback.json`, `normal-camera-validation.json`, normal-camera
logs/state, probe results and stock A/B checkpoint. Images, videos, raw logs,
original binaries and Boot backups are not committed.
