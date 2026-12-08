# Nikel hardware LiveDisplay validation — 2026-12-08

## Cause and implementation

The generic CM13 DisplayColorCalibration falls back to a SurfaceFlinger software
matrix because Nikel has no writable fb0/rgb sysfs node. That disables HWC and
prevents GLES presentation of MTK tiled NV12 decoder output on stock Mali.

Device commit 8a142e6 supplies a BOARD_HARDWARE_CLASS implementation and
libjni_livedisplay_nikel. The CM hardware service uses /dev/mtk_disp_mgr and
DISP_IOCTL_SET_CCORR, without setting a SurfaceFlinger color matrix. The ABI is
40 bytes: uint32 hardware ID 0 followed by a 3x3 uint32 coefficient matrix.
The ioctl is _IOW('x', 24, Ccorr); RGB unity is 1024. Only diagonal RGB gains
are exposed. The layout and scale match ALPS ddp_gamma.h, ddp_drv.h and
pq/v2.0/lib/service/PQService.cpp::configCCorrCoef.

Java clamps coefficients to 8..1024 (including blue=0 at 1000 K), validates
input and updates its cached values only after a successful ioctl. Native code
checks the same range, closes its descriptor on every call and reports failures.
A one-time success message identifies the hardware backend. system_server gets
rw_file_perms on the existing graphics_device label; DAC ownership stays
system:graphics 0660. No root ADB or permissive SELinux is required.

## Phone results

Installed through TWRP without wiping Data. Boot header/kernel/ramdisk validation
passed and written bytes were compared with host files. After the final install,
Android completed boot; no backend failures were logged. Logcat contains:
`Hardware CCORR active, RGB=1024,1024,1024 (unity=1024)`.

The user confirmed a visibly warmer white background at 3000 K. At 4800 K the
initial change was not visually apparent to the user; it was not counted as
visual proof. Framework target RGB and HWC snapshots at 1000/10000/3000 K:

| Temperature | Requested RGB factors | HWC |
| --- | --- | --- |
| 1000 K | 1.0, 0.18172716, 0.0 (blue clamped to 8/1024) | enabled |
| 10000 K | 0.7898873, 0.8649114, 1.0 | enabled |
| 3000 K | 1.0, 0.71976954, 0.42860153 | enabled |

These are framework target factors, not independent register readback.

With final modules and night mode 3000 K, three 8-second 1080p30 clips used
OMX.MTK hardware decoders and an HWC SurfaceView with format 0x7f000001:

| Decoder | Active snapshot frames | Dropped |
| --- | ---: | ---: |
| AVC | 43 | 1 |
| HEVC | 46 | 0 |
| VP9 | 48 | 0 |

SurfaceFlinger PID 334, mediaserver PID 348 and system_server PID 812 stayed
unchanged across all three runs; captures contain no Fatal signal. The user
confirmed moving video, sound and no interface restart. A single AVC frame drop
was observed; these short tests do not establish sustained playback performance.
An earlier backend build also passed HEVC 1080p (40 frames, zero dropped).

## Artifacts and limits

Final installed SHA256:
- Boot: 4b1082dd4a8849d94943bf5f0f8066220d2e98c05ffa543254b49f8a1cb1c92c
- org.cyanogenmod.hardware.jar: 7fff26cb8bc8d5a2f9fe87292820c18f5804c88198b698e1d032a1cb344ccddc
- lib64/libjni_livedisplay_nikel.so: 22b2752e744f3ebd7b7d6629948d1cce35bdf994a0979fb6d218854a89b1b5e5

Private backups, checksums and captures are under
/home/ma3axata/nikel-validation/2026-12-08/livedisplay; video captures are under
../codecs/livedisplay-final-{avc,hevc,vp9}. Raw phone logs are not committed.
The original stay_on_while_plugged_in=0 setting is restored after testing.
Night temperature is restored to the default 4800 K and mode is set to Auto (2).
Source overlay likewise defaults to Auto.

Accessibility color inversion/correction, developer Disable HW overlays,
sunrise/sunset transitions, long-term suspend/resume and competing PQ services
have not been validated. Software color transforms can still disable HWC.
This change covers color temperature and RGB calibration, not new CABC,
contrast or saturation features. A complete flashable ZIP has not been rebuilt
with this change. No commits were pushed.
