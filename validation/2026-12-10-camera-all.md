# All camera library candidates — 2026-12-10

## Coverage and result

The common build now covers **47 candidate modules / 94 ARM+ARM64 shared objects**. This includes 46 inventory modules plus the standalone Morpho helper. Across the complete 59-name inventory, 48 names have source artifacts (including two already-working source utility baselines), and 11 names remain stock. This is preparation of every available candidate, **not a claim that the entire camera has been converted to source or validated on a phone**.

Final build succeeded: source ImageIO provider staging in 41 seconds, all candidate targets in 57 seconds, exit code 0. The 47-module build also includes the previously phone-checked halsensor and EXIF candidates. Canonical-name copies, unchanged raw candidates and original-stock rollback files are kept separately in the local research workspace. No phone access, library installation, ZIP build or GitHub push occurred.

The trial manifest covers all 118 stock ABI inventory files and the 20-file protected baseline (including camera.mt6797 HAL entry). It holds 96 source-variant inventory ABI files: 92 newly built candidates plus four existing source utility baseline files. The two standalone Morpho helper artifacts are additional and are not needed alongside the camadapter's integrated wrappers.

## Source corrections in this pass

- Added one isolated build covering all batch flags, Morpho, halsensor and EXIF. Build targets use candidate SONAMEs and do not change product package selection.
- Camshot now uses the stock pipeline header contract and nonvirtual IDispatcher inheritance. Its dispatcher no longer imports the newer DispatcherBase/onEarlyCallback contract; inspected table sizes and named slots match stock.
- LegacyPipeline uses RequestBuilder's ordinary frame-result callback instead of absent PipelineContext::setDataCallback. ResultProcessor no longer inherits the newer early-data interface. Precapture AF is fed from ordinary partial/completed metadata. Hardware AF timing still needs testing.
- ResourceContainer now implements stock clearBufferProviders under its resource mutex. Source-only StreamingProcessor sendCommand/dump convenience APIs are nonvirtual bridges, preserving stock virtual slot order.
- Removed the newer BaseNode early-metadata virtual slot absent from stock. Previously differing hardware-node table sizes now match; this does not clear all private processor behavior.
- Lomo uses a scoped customization declaration without the missing RGB2WMatrix virtual slot. No generic B6 customization tables or replacement libcameracustom were introduced.
- ImageIO pipe is linked against an explicitly staged source driver provider for updateFrameTime. Staging changes only a copy's SONAME. The final canonical provider hash exactly matches the paired link input. The pipe must not be tried alone against the stock driver.

Initial combined attempts exposed the four old link boundaries. One pass's make succeeded but its shell wrapper misread its continuation because the script was edited while running; final passes use an immutable script snapshot. The final build completed cleanly after all changes.

## ABI checks and remaining boundaries

Every prepared inventory source artifact resolves the inspected stock consumers' strong imports and its recursive dependencies in the intended context. ImageIO pipe is checked with its exact source provider; all other libraries are checked against the working/stock dependency context. No unresolved strong imports or missing dependencies remain in this inspected set.

Canonical copies preserve exports, imports, dependencies and the complete parsed virtual-table fingerprints relative to their raw candidates. Twenty-four differing named targets are proven trivial leaf-return aliases by exact ISA-aware ARM/Thumb/AArch64 return sequences; calls, branches and ambiguous hidden Thumb addresses are not normalized. Generic table checks do not prove private structure, kernel ioctl, register, fence or buffer-lifetime compatibility.

Remaining explicit holds:

- camadapter: missing stock MFLL/template helper tables remain for review despite recovered Morpho methods and passing host tests.
- legacy pipeline: an absent stock MfllNode actor table and ARM private buffer helper differences remain. Ordinary callback and principal virtual layout corrections are not full MFLL approval.
- halsensor: the already-working source port still has a differing private HWSyncDrvImp table. Its device-tested single-camera behavior does not establish complete stereo/HWSync ABI equivalence.
- hardware nodes: ARM private processor helper differences remain, though the eight size mismatches were corrected.
- DNG: source candidate exists, but stock B6 NVRAM/LSC interpretation remains held.
- ImageIO pipe: exact source-driver pair required; driver ioctl/register/buffer behavior remains untested.
- Other source modules still need the private-contract and per-feature runtime checks documented in their earlier reports; static import success alone is not approval.

The 11 stock-only names are libcam.client.facebeauty, libcam.cpuperf, libcam.watermark (no exact matching source recipe found), libcamalgo (ALPS recipe is prebuilt), libcameracustom, libcam.hal3a.v3, libcam.hal3a.v3.lsctbl, libcam.hal3a.v3.nvram, libcam.metadataprovider, libcam.paramsmgr and libmtkcam.featurepipe.streaming. The latter boundaries depend on protected B6 tuning/defaults, generated feature tables or metadata/calibration contracts. Their generic ALPS equivalents are not a valid substitution under the preservation requirement. The stock camera.mt6797 entry also remains preserved; this pass does not claim to port that separate HAL entry.

## Inventory

“private/runtime review” means built and import-checked, not runtime approved. “virtual review”, “NVRAM hold” and “paired driver hold” retain the explicit blockers above. “working baseline” refers to existing source utility artifacts, not a new phone test.

| Library | ARM | ARM64 |
| --- | --- | --- |
| `libcam.camadapter` | virtual review | virtual review |
| `libcam.camshot` | private/runtime review | private/runtime review |
| `libcam.client` | private/runtime review | private/runtime review |
| `libcam.client.facebeauty` | stock | stock |
| `libcam.cpuperf` | stock | stock |
| `libcam.device1` | private/runtime review | private/runtime review |
| `libcam.device3` | private/runtime review | private/runtime review |
| `libcam.exif` | private/runtime review | private/runtime review |
| `libcam.exif.v3` | private/runtime review | private/runtime review |
| `libcam.feature.ot` | private/runtime review | private/runtime review |
| `libcam.feature_utils` | private/runtime review | private/runtime review |
| `libcam.featureio.pipe.panorama` | private/runtime review | private/runtime review |
| `libcam.featureio.pipe.utility` | private/runtime review | private/runtime review |
| `libcam.hal3a.v3` | stock | stock |
| `libcam.hal3a.v3.dng` | NVRAM hold | NVRAM hold |
| `libcam.hal3a.v3.lsctbl` | stock | stock |
| `libcam.hal3a.v3.nvram` | stock | stock |
| `libcam.halsensor` | virtual review | virtual review |
| `libcam.iopipe` | private/runtime review | private/runtime review |
| `libcam.jni.lomohaljni` | private/runtime review | private/runtime review |
| `libcam.legacypipeline` | virtual review | virtual review |
| `libcam.metadata` | private/runtime review | private/runtime review |
| `libcam.metadataprovider` | stock | stock |
| `libcam.paramsmgr` | stock | stock |
| `libcam.utils` | private/runtime review | private/runtime review |
| `libcam.utils.cpuctrl` | working baseline | working baseline |
| `libcam.utils.sensorlistener` | private/runtime review | private/runtime review |
| `libcam.vhdr` | private/runtime review | private/runtime review |
| `libcam.watermark` | stock | stock |
| `libcam1_utils` | private/runtime review | private/runtime review |
| `libcam3_app` | private/runtime review | private/runtime review |
| `libcam3_hwnode` | virtual review | private/runtime review |
| `libcam3_hwpipeline` | private/runtime review | private/runtime review |
| `libcam3_pipeline` | private/runtime review | private/runtime review |
| `libcam3_utils` | private/runtime review | private/runtime review |
| `libcam_hwutils` | private/runtime review | private/runtime review |
| `libcam_mmp` | working baseline | working baseline |
| `libcam_platform` | private/runtime review | private/runtime review |
| `libcam_utils` | private/runtime review | private/runtime review |
| `libcamalgo` | stock | stock |
| `libcamdrv_imem` | private/runtime review | private/runtime review |
| `libcamdrv_isp` | private/runtime review | private/runtime review |
| `libcamdrv_tuning_mgr` | private/runtime review | private/runtime review |
| `libcamdrv_twin` | private/runtime review | private/runtime review |
| `libcameracustom` | stock | stock |
| `libeffecthal.base` | private/runtime review | private/runtime review |
| `libeffecthal.cfb` | private/runtime review | private/runtime review |
| `libeffecthal.jpg` | private/runtime review | private/runtime review |
| `libfeature.face` | private/runtime review | private/runtime review |
| `libfeature_cfb` | private/runtime review | private/runtime review |
| `libfeature_eis` | private/runtime review | private/runtime review |
| `libfeature_vfb` | private/runtime review | private/runtime review |
| `libfeatureio.featurefactory` | private/runtime review | private/runtime review |
| `libhdrproc` | private/runtime review | private/runtime review |
| `libimageio` | private/runtime review | private/runtime review |
| `libimageio_plat_drv` | private/runtime review | private/runtime review |
| `libimageio_plat_pipe` | paired driver hold | paired driver hold |
| `libmtkcam.featurepipe.streaming` | stock | stock |
| `libmtkcamera_client` | private/runtime review | private/runtime review |

## Trial order

Start with independent utilities: libmtkcamera_client, libcamdrv_imem, libcam1_utils, then feature_utils/sensorlistener and EXIF v3 after their pending checks. For each future trial, save the actual current phone library, install only one reviewed module's applicable ABIs, restart the camera service/phone as appropriate, verify which library was loaded, then check both camera previews, focus, saved photos/EXIF, video recording/playback/audio and repeated open/close. Restore the exact prior phone files on failure before moving on.

Next come individual effect/JPEG, OT/face/panorama and streaming features; EIS/calibration and buffer/driver layers need their specific contract checks. Test the ImageIO provider+pipe only as the recorded coupled group. The source camshot/legacy/camadapter/MFLL/metadata/device/pipeline layers and explicit holds require further review before those trials. No entire-stack replacement or installation script is provided.

Original-stock rollback copies are **not** asserted to be the current phone's working source binaries. A phone-side backup is required at each later test. No such backup or installation is attempted here because this phase remains offline.

## Tests and preservation

ASan/UBSan host tests passed for the actual ordinary-frame AF entry/handler, Morpho factory and selection, concurrent/late/duplicate callbacks, failure/retry capture paths and async JPEG handling, with mock providers. These do not execute actual hardware 3A, algorithms, ImageIO, Exif encoding or camera images.

All 118 stock inventory hashes, 20 protected baseline hashes and 1142 source provenance records match. B6 tuning, metadata binaries and kernel OTP code remain unchanged. Source changes and tooling are separately committed; compiled/proprietary artifacts are not committed.

## Reproduce

From the configured CM13 root with the existing Java 8/Python 2 environment:

```sh
bash device/xiaomi/nikel/camera/candidates/build-all.sh
python3 device/xiaomi/nikel/camera/candidates/prepare-camera-trials.py /home/ma3axata/cm13 /tmp/nikel-camera-trials
python3 device/xiaomi/nikel/camera/candidates/tests/test-legacy-frame-af.py
```

The builder stages the coupled ImageIO source provider before linking the complete candidate set. prepare-camera-trials creates only local files and a per-library manifest; it contains no ADB/fastboot/install commands. Full local evidence and artifacts are under camera-research/2026-12-10-camera-all/, final trial-manifest.json under trials-final/. Companion [JSON](2026-12-10-camera-all-results.json) records per-ABI hashes, virtual findings and exact build coverage.
