# Next ALPS camera library: source audit, 2026-12-09

Recommendation: prepare an isolated, opt-in `libcam.exif` candidate next. This is
an audit, not a completed port: no new library was compiled, selected in the
product, pushed or installed during this investigation.

## Compared stock libraries

ELF scan of both vendor ABIs (direct DT_NEEDED consumers in vendor lib/lib64):

| Library | ARM32 / ARM64 exports | Consumers per ABI | Assessment |
| --- | --- | --- | --- |
| libcam.exif | 134 / 131 | 4 | Small source boundary; next candidate |
| libcam.metadata | 276 / 267 | 21 | Shared C++ metadata ABI; retain stock now |
| libcamdrv_imem | 37 / 35 | 9 | ISP buffers, ION/M4U and kernel ABI; defer |
| libcam_utils | 307 / 263 | 34 | Broad image/buffer/framework dependencies; defer |

These are vendor-only direct dependencies, not a complete runtime call graph.
Dynamic lookups, virtual calls and framework consumers may add requirements.
The existing source `libcam_mmp` and `libcam.utils.cpuctrl` are already part of the
ALPS library selection, so rebuilding them is not the next new camera port.

## EXIF source and stock contract

ALPS path: `vendor/mediatek/proprietary/hardware/mtkcam/common/exif/`.
The original recipes contain all nine source units: `camera/CamExif.cpp`,
`CamExif.Debug.cpp`, `DbgInfoContainer.cpp`, and six common units `exif_hdr`,
`exif_make`, `exif_misc`, `exif_ifdinit`, `exif_ifdlist`, `exif_ifdmisc`.
The common units form static `libcam.exif.common`; the three camera units form
shared `libcam.exif`. Build adaptation needs explicit ARM32/ARM64 selection and
CM13/platform-6 flags, debug EXIF headers and existing camera type headers.

Stock DT_NEEDED: liblog, libutils, libcutils, libc++, libdl, libc, libm.
No stock tuning, metadata-provider, 3A or ISP library appears in that dependency
list. The inspected EXIF sources serialize capture/3A information; no sensor
OTP application or device ioctl path was found in these nine units.

Direct vendor consumers in each ABI: libcam.camshot, libcam.client,
libcam.camadapter and hw/mmsdk.mt6797. Their undefined symbols intersect this
library's exports at `IDbgInfoContainer::createInstance()` and
`IDbgInfoContainer::destroyInstance()`. This does NOT establish complete ABI
compatibility: returned objects are used through virtual methods.

Required checks before replacement:

- Preserve `IDbgInfoContainer` destructor/queryMemory/setToExif/copyTo slot order.
  Stock ARM64 table sizes: IDbgInfoContainer and DbgInfoContainer 56 bytes,
  IBaseCamExif 48 bytes, CamExif 120 bytes. Size alone does not prove layout.
- Compare every required export and import after compiling both candidate ABIs;
  audit virtual tables, object/struct layouts and debug EXIF block sizes/IDs.
- Retain the MT6797 debug EXIF definitions expected by the stock 3A producer.
  Generic `camera_custom_exif.h` defines focal length 35/10, disables custom
  make/model/software and custom exposure program. Do not blindly substitute
  these defaults for Nikel's observed values; compare stock outputs first.
- Test JPEG APP1/APPn bounds, thumbnail, orientation, timestamps, exposure/ISO,
  focal length and debug blocks with host fixtures before any phone test.
- Keep separate `libcam.exif.v3` unchanged. No evidence here establishes that
  the v3 implementation is interchangeable with this library.

## Preservation and next implementation boundary

Keep stock libcameracustom, libcam.metadata, libcam.metadataprovider, private
libcam.b6meta, 3A, NVRAM and B6 tuning. Leave kernel OTP and current working
libcam.halsensor unchanged. EXIF serialization must consume already-computed
capture values and must not introduce a second WB/shading calibration.

Original lib/lib64 libcam.exif and libcam.exif.v3 were copied to a private
rollback directory and matched exactly against installed ZIP e49de68b7e's
target-files. No vendor file, product setting, Boot or phone file was changed.

Next step is a separately named `libcam.exif.nikel_candidate` host build with
minimal header closure, retaining stock runtime selection until ABI and JPEG
checks pass. The audit does not claim that either candidate ABI already builds.

Private evidence: workspace `camera-research/2026-12-09-next-camera-library/`:
`elf-audit.json`, nine-unit `source-manifest.json`, `rollback-manifest.json` and
original rollback binaries. Binaries are not committed.
