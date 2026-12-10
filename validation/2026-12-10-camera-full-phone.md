# Full ALPS camera candidate trial — 2026-12-10

47 source library names (94 ARM32/ARM64 files) installed as a coherent experimental group. Existing phone-tested halsensor, EXIF, cpuctrl and MMP baselines were retained. Installation is not a production package switch or a ZIP release.

## Current result

Full available source group now passes the user test in normal Camera: both cameras, switching, photo save/open/zoom, video recording and Gallery playback with sound. After `1fa7682`, the fresh log snapshot had no camera errors, fatal/linker errors or Bad PipelineNodeMap; mediaserver remained PID 353. After ADB returned, all five repeated opens passed. Mediaserver stayed PID 353; the final log set has no fatal/linker/Bad PipelineNodeMap or recurring statistics queue/IRQ failures, and the post-correction tombstone list is unchanged. Camera32 mapped 43 of the 47 installed source names; remaining optional code has loader coverage only. This validates normal Camera use, not every OEM/algorithm path or a 64-bit Camera session.

Fixes: `4e6ea44` common stock image formats, `f9b5792` stock metadata tag, `80f7835` pipeline configuration, `a603b02` QBufInfo, `1fa7682` short 3A callback.

## Build and preflight

- Full candidate build passed for both ABIs. Stock numeric image format IDs now apply throughout shared/static candidate units; standalone Morpho wrappers do not consume ImageFormat.
- Source dependency-closure checks found no missing strong imports. 94 separate-process native loader checks passed against the proposed source directory.
- Metadata default client tag set matches all 252 stock records (name/type/Android mapping) in both ABIs after restoring `currentfocusvalue` (0x80030000, MUINT64). This does not establish all platform-private metadata layouts.
- Existing Morpho wrapper and frame-copy ASan/UBSan host tests passed with mocked algorithms. These are not real HDR/HHT capture validation.
- Actual phone backups cover 120 system files on the host; camera rollback copies were also staged on the phone. SHA-256 verified all 94 installed files after boot. Android boot completed, SELinux Enforcing, /system read-only; both Gallery libstagefright fixes retained.

## Initial trial failure (before fixes)

User observed black preview on opening Camera and an error on switching cameras. Initial snapshot showed no new tombstones, but preview/close is not working. Logs contain camera release timeout, AAO/AFO/FLKO queue errors and ISP IRQ timeouts; do not mark this group phone-validated.

A concrete public argument mismatch was found: camadapter uses stock 24-byte `LegacyPipelineBuilder::ConfigParams`, while source legacypipeline still consumed the ALPS 32-byte version. Its binning flag read beyond the caller argument. Commit `80f7835` aligns the receiving header to six stock words with compile-time size/offset assertions; source-only dual-PD/EIS-mode words cannot be read from this contract. Both ABIs rebuilt successfully, and corrected legacypipeline/camshot passed four loader checks and were installed. Further phone retest is required.

## Runtime follow-up

After `80f7835`, user confirmed camera switching works, but preview remains black, capture does not complete and video mode cannot start. The ConfigParams mismatch was real but not the only failure.

Disassembly confirms a second public ABI mismatch in `QBufInfo`: stock `StatisticPipe::enque` reads the output vector at offset 4 (ARM32) / 8 (ARM64), while the ALPS candidate reads it at 16 in both ABIs because of an added `mShutterTimeNs` word/alignment. Commit `a603b02` aligns both candidate headers to cookie + vector (16/32 bytes) with compile-time assertions. Source-only exposure timeout hints cannot be transported through this stock argument; exposure controls remain in job/3A metadata. Long exposures need separate validation. Both ABIs rebuilt successfully; five affected libraries (10 files) passed loader checks and were installed together. Full installed hashes were verified after reboot. The later callback correction and normal Camera tests below complete this retest.

A new tombstone produced during diagnosis identifies `grep`, SIGPIPE after a bounded shell pipeline, rather than Camera/mediaserver. Preserve this distinction when comparing tombstone lists.

## 3A callback follow-up

After the QBufInfo fix, opening Camera reaches a real 3A callback but mediaserver crashes in `IMetadata::IEntry::Implementor` copy, called by the source P1 callback copying `CapParam_T`. Tombstone traces identify `3ATHREAD`, rather than a linker failure. Stock `Hal3AFlowCtrl::on3AProcFinish` passes its short capture-type payload at `this+20` (ARM32) / `this+24` (ARM64); ALPS additionally expects exposure and nested IMetadata. The source P1 callback now reads only the supplied 32-bit capture type into a fresh source-owned parameter; exposure hint is zero and early-result metadata stays empty instead of reading beyond stock memory. Normal result/control metadata and B6 provider remain stock contracts. Host ASan/UBSan passed with exactly four allocated bytes and an unaligned payload. Commit `1fa7682` built both ABIs, passed loader checks and was installed. The user confirmed both cameras preview/photo/video and saved-file playback with sound in Gallery after this correction. Extended capture exposure hints, early metadata and OEM capture modes need separate validation.

All 24 preserved stock ABI files were rechecked on the phone with built-in SHA-1 against the saved originals; they are unchanged. Raw backup SHA-256 hashes remain available locally. An earlier apparent hash mismatch was an incomplete large USB read, not a changed protected file.

## Preserved boundaries and limits

Stock: libcam.client.facebeauty, libcam.cpuperf, libcam.hal3a.v3, libcam.hal3a.v3.dng, libcam.hal3a.v3.lsctbl, libcam.hal3a.v3.nvram, libcam.metadataprovider, libcam.paramsmgr, libcam.watermark, libcamalgo, libcameracustom, libmtkcam.featurepipe.streaming. All 24 preserved ABI files matched the original stock hashes before installation. DNG remains held at the B6 NVRAM/LSC layout boundary. Camera HAL entrypoints, kernel OTP, Boot/recovery and user data are unchanged.

Private MFLL helper tables remain absent from source camadapter/legacypipeline; normal import checks do not prove OEM mode equivalence. Source-owned processor implementations differ from stock. HWSync's existing source difference does not validate stereo. ARM64 loader success does not validate a native 64-bit Camera session. ImageIO pipe and driver are installed together; successful loading does not prove ioctl/register/buffer behavior.

Raw phone logs and backups stay outside Git under `phone-tests/all-camera-20261210T180139Z`. Do not publish logs or camera images containing user data. See [hash manifest](2026-12-10-camera-full-phone-results.json).

## Retained shutdown diagnostics

The live reopen filter flagged 31 WARN-level `released w/o using -> ERROR buffer`, all status 0x8:0x8. The complete phone logs also retain 13 DisplayClient `enqueue_buffer ... Broken pipe` errors and four AAO/AFO zero-size results during forced close. These signatures exist in the prior group7/group8 baseline. At the AAO/AFO timestamps, the adjacent trace says `NormalPipe::stop`, `StatisticPipe ... already stopped`, `VF_EN=0` and DMA abort. They are recorded as shutdown/cancel behavior, not suppressed and not presented as continuous active-preview failure. The initial full-group empty-queue/IRQ timeout storm and the later 3ATHREAD crash are distinct resolved failures in this normal-use trial.

No GitHub push, ZIP build or production candidate package switch was performed in this trial. Original phone rollback and per-correction snapshots remain local and on the phone.
