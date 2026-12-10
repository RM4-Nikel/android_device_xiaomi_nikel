# Camadapter OEM capture and MFLL preparation — 2026-12-10

This follow-up restores the stock takePicture(int) interface, five-argument shot factory, stock HDR selection predicate, and builds real MfllShot/MfllShotEng source against unchanged stock libmfllcore. It also corrects the IShotCallback virtual-slot mismatch. The result remains an isolated candidate: Morpho HDR/HHT source and full runtime compatibility are not available/established.

## OEM capture interface

A camadapter-only ICamAdapter view replaces takePicture() with takePicture(int captureOptions = 0). CamAdapter stores the opaque integer in a source-owned field and passes it through both factory callsites, including the resource-container path. The factory now has the stock five-argument signature. The shared SDK interface remains untouched.

Stock passes that integer to MorphoHdrShot; it is not a disposable argument. Stock isMorphoHdrEnabled reads `persist.camera.mtkhdr` with default `0` and returns atoi(value) <= 0. The recovered predicate preserves those semantics. The source candidate rejects the absent Morpho HDR branch before capture state transitions and before cached-shot reuse, even when the option is zero. When the property explicitly selects the MTK branch (>0), it runs the existing source MTK HDR path. That path has not been tested on this phone. Normal non-HDR modes do not consume the option in the stock factory.

## Real MFLL, not NormalShot substitution

Four original files (MfllShot.cpp/.h and MfllShotEng.cpp/.h) and the missing Semaphore.h dependency were imported with original hashes. The opt-in archive compiles both C++ units for both ABIs. Missing local/camshot include paths were repaired in separate commits. The first completed compile failed to link MfllProperty::isForceMfll; the unchanged stock libmfllcore exports it. Linking that real dependency resolved the failure without a substitute implementation.

`build-camadapter.sh` now defaults NIKEL_CAMADAPTER_MFLL to 1. The remaining-module recipe defaults its variable to 0 unless explicitly enabled by that script/environment; a broad linked-modules build is not implicitly certified as the MFLL checkpoint. Setting MFLL=0 removes the previous NormalShot macro alias and returns an empty shot for a newly requested MFLL instance. No algorithmic success is fabricated.

Source preparation is separate from dependency migration: libmfllcore and all other linked stock DSOs remain proprietary and unchanged. ZSD-MFB and built-in/automatic MFB flags remain at their existing values (0); successful source linkage does not enable or validate every automatic MFNR policy.

## Shot callback layout

The newer ALPS IShotCallback inserts onCB_3rdPartyMetaData immediately after DNG metadata. In stock that slot is already onCB_RawImage. Before correction the candidate's secondary table therefore shifted RawImage/compressed-image callbacks by one pointer and moved subsequent tables. There are no uses of the new callback in the inspected adapter source closure. A camadapter-only Shot/IShot.h view removes this post-stock slot; the shared source header stays unchanged. This is an ABI correction, not replacement of B6 metadata.

The view is first in the include path of camadapter and its source archives. Its dependency, along with the OEM ICamAdapter and 24-byte LegacyPipelineBuilder views, is explicitly recorded in the affected recipes.

## ARM ShotParam structure

A second real ABI mismatch was found through MFLL's adjusted-this thunks: stock ARM bases begin at 148/152, while source began at 152/156. Stock ImpShot::setShotParam validates 76 bytes; ALPS validates 80. Stock copies the filename from offset 28, whereas ALPS used offset 32 after an extra, unused iPostviewThumbFmt field. Removing that post-stock field/constructor argument in the isolated view restores the stock structure. ARM64 already aligned the filename to offset 32 and validates 104 bytes (stock cmp x2,#0x68); its padding masked the extra field. Compile-time assertions now enforce 76/104 bytes and filename offset 28/32. JpegParam was independently checked on ARM: both stock and source validate 44 bytes. No B6 calibration structure was changed.

## Tests and limits

Extracted-source ASan/UBSan tests cover the stock property predicate, guards in the actual capture entry/factory prefixes, HDR/ZSD HDR/normal modes, zero/positive/negative options, preservation of cached shots on rejection and the already-active capture path. They do not simulate the complete state machine or hardware pipeline. Existing actual-source 3A lifetime and OT-packet tests also pass. Leak detection is disabled because LeakSanitizer is unavailable under the execution tracer.

Run in the configured CM13 environment:

```
bash device/xiaomi/nikel/camera/candidates/build-camadapter.sh
ASAN_OPTIONS=detect_leaks=0 python3 device/xiaomi/nikel/camera/candidates/tests/test-camadapter-capture.py
ASAN_OPTIONS=detect_leaks=0 python3 device/xiaomi/nikel/camera/candidates/tests/test-camadapter-3a-lifetime.py
ASAN_OPTIONS=detect_leaks=0 python3 device/xiaomi/nikel/camera/candidates/tests/test-camadapter-ot.py
```

## Remaining implementation boundary

Exact MorphoHdrShot/MorphoHhtShot source definitions were not found in the inspected ALPS proprietary tree or imported camera sources. A public web search for the exact source filenames/classes did not return usable results; this is not proof that no source exists anywhere. Stock embeds these classes and HDR_Function/PhotoSolid_Function wrappers in camadapter and depends on libmorpho_easy_hdr.so / libmorpho_image_stab4.so. Keeping those algorithm DSOs is insufficient to recover the missing wrapper classes, their object/buffer contracts and capture pipelines. No guessed structures, successful stubs or unverified blob delegation were introduced.

Stock ZsdVendorShot also exposes a two-argument updateCaptureParams and a two-argument applyRawBufferSettings, while the available source uses different signatures/flow. These remain explicit gaps; no compatibility overload that discards arguments was added. Other remaining exports include templates and logging data, which cannot be treated as hardware feature validation.

All production camera files, B6 tuning, metadata and kernel OTP remain unchanged. No device access, installation, ROM/ZIP build or push occurred. The production stock camadapter remains the rollback/default; do not install this candidate as a complete replacement based on static checks alone.

## Final table checkpoint

After removing the post-stock ShotParam field, MfllShot and MfllShotEng table sizes and resolved slot labels/signatures match stock in both ABIs. CamAdapter matches on ARM64. The ARM table has one different resolved name at slot 27: stock onHandleCancelVideoSnapshot versus a compiler-folded FeatureFlowControl::dump alias; both complete functions are exactly four bytes `00 20 70 47` (return zero). Equal table fingerprints validate slot arrangement, not each method body or full runtime behavior.

Final build completed successfully in 56 seconds. All 104 camadapter compiler dependency files (52 per ABI) are local; each ABI has 10 references to the isolated ICamAdapter view, 34 to IShot and 15 to the 24-byte builder view. None use the original ICamAdapter/IShot views. All 118 inventoried stock files, 20 protected baseline files and 1130 source provenance records match SHA-256.

## Final dependency/export checkpoint

Required consumer imports, unresolved strong imports and missing dependencies are zero for both ABIs. Missing stock exports decreased from 278 ARM / 231 ARM64 at the previous lifecycle checkpoint to 139 in each ABI. The remainder is grouped in the machine-readable report. All inspected stock MFLL-named exports are now present, but matching symbols and tables do not validate MFLL image quality or capture stability. Android-namespaced tables were checked separately because the general ABI script excludes them.
