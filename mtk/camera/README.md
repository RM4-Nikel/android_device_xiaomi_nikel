# MediaTek camera

MT6797 camera modules for Nikel, ARM32 and ARM64.

- `hal/`: sensor controller and stock B6 metadata bridge.
- `exif/`: EXIF serializer.
- `candidates/`: camera pipeline and algorithm modules, SDK headers and build recipes.
- `tests/`: host and phone test tools.

Build scripts run from the Android source root. Module flags and recipes are
in the corresponding `Android.mk` and `modules/*.mk` files. Stock B6 tuning,
metadata and NVRAM remain required; sensor OTP is owned by the kernel.
