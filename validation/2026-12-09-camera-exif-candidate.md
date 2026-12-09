# ALPS libcam.exif candidate — 2026-12-09

Built the isolated `libcam.exif.nikel_candidate` for ARM32 and ARM64 in
`out-nikel-exif-candidate`, using existing GCC 4.9 / Java 8 / Python 2 build tools.
No phone access, installation, product selection, ZIP build or push occurred.

## Changes by commit

- `ceef91c`: imported nine ALPS source units, local EXIF headers and MT6797 debug definitions.
- `5e9ab72`: separately named opt-in dual-ABI module; source file permissions normalized.
- `3ae1ead`: made existing MTK pixel-format definitions visible to EXIF includes.
- `141394a`: supplied unchanged relative MT6797 debug ID header required by AAA/ISP.
- `6cbb706`: reproducible build, ELF comparison and host APP1 fixtures.

No algorithm or tuning changes were necessary. All imported files still match
the recorded ALPS SHA256 values; source copyright notices are preserved.

## Artifacts

| ABI | Bytes | SHA256 |
| --- | ---: | --- |
| ARM32 | 54952 | `48e50d41c48f1c5be8ffd04d1b1cd949ecf3cd161e6933fb8296c785064cb951` |
| ARM64 | 71536 | `d9772ad4a69a3f307d63773a85f6c04d8b74db62a7e61f2c7377fe8879bf3c92` |

The final successful make took 35 seconds after two separate header fixes.
`Install:` in the build log means host output-directory staging only.

## Static compatibility

- Dynamic export sets exactly equal stock: 134 ARM32, 131 ARM64; no missing or extra exports.
- Direct DT_NEEDED names equal stock: liblog, libutils, libcutils, libc++, libdl, libc, libm.
- No missing dependency libraries or unresolved strong candidate imports against
  the existing working ROM dependency closure.
- All four direct vendor consumers per ABI retain their imported symbols:
  libcam.camshot, libcam.client, libcam.camadapter and hw/mmsdk.mt6797.
- Six tables match sizes and ordered slots in each ABI: IDbgInfoContainer,
  DbgInfoContainer, IBaseCamExif, CamExif, IBaseExif and ExifUtils. Stock packed
  ARM64 relocations were decoded; hidden inline getter instructions also match.
- Stock ARM64 custom EXIF data/function inspection matches the candidate:
  focal length 35/10, custom exposure disabled/0, custom make/model/software
  override returns -1. The generic header was not assumed correct without this check.

These checks do not establish every object/struct layout, dynamic-lookup path,
debug-block compatibility or actual Android execution. ARM binaries were not run.

## Common serializer fixture tests

The unchanged six common source units were compiled for the host with ASan,
logging/property stubs and valid capture inputs. GPS off/on APP1 outputs are
1280 bytes; guard bytes beyond output remain intact. Pillow independently
reads orientation 6, dimensions 2560x1920, ISO 200, exposure 1/60, f/2.0,
focal length 3.5, make/model and GPS references. No ASan failure occurred in
these fixtures. Fixed-width EXIF strings include trailing NUL padding, which
the verifier normalizes. This does not compare stock execution or all malformed
input/buffer-size cases; real camera/debug EXIF behavior remains a phone test.

## Preservation

All 20 original vendor baseline libraries remain byte-identical, including B6
custom tuning, metadata and stock sensor controller. Existing working ALPS
halsensor and private B6 provider selection are unchanged. No OTP, WB/shading
algorithm, kernel, 3A, NVRAM or sensor metadata factory was changed.
Original lib/lib64 libcam.exif and libcam.exif.v3 are backed up privately.
The new candidate is not selected by the product and is not in any full ZIP.

Private evidence: workspace `camera-research/2026-12-09-exif-candidate/` contains
artifacts, rollback, build logs, compatibility.json, custom-values.json,
preservation.json and host-fixtures.json. Public static details are in the
adjacent candidate results JSON. Next step is an explicitly authorized controlled
phone test, preserving the original EXIF libraries for rollback.
