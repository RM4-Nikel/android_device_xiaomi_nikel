# Camera source candidates, sixth group — 2026-12-10

Prepared libcam3_utils, libcam3_app and libcam3_pipeline from ALPS
middleware/common/v3 for ARM32/ARM64. All six separately named candidates build;
final build passed in 33 seconds. Required direct vendor consumer imports,
strong imports and dependency closure resolve. 24 inventory module names remain
unattempted. These are offline candidates, not approved phone replacements.

## Changes by commit

- e2af927: import 23 source units (7 utils, 6 app, 10 pipeline), notices,
  provenance, opt-in recipes and original stock rollback copies for both ABIs.
- 55ee93d: expose the existing CM13 Gralloc interface and original ALPS AEE header
  after app compilation reported missing includes; no API stub introduced.
- e3fc279: retain the compiler-observed v3 header closure and remove external
  ALPS include paths.
- bb0267b: restore stock DefaultDispatcher beginFlush/endFlush function exports.
- cea84fe: isolate the Nikel callback compatibility view to batch6 headers;
  remove newer early/data callback API and restore direct DefaultDispatcher layout.
- e191a78: resolve canonical include paths in the isolated compatibility header.

## Build checks

Run camera/candidates/build-batch6.sh in the existing CM13 Java8/Python2
build environment. Output stays in out-nikel-exif-candidate with separate
.nikel_candidate.so SONAMEs. Production PRODUCT_PACKAGES is unchanged. All 46
compiler dependency files were checked for absence of external ALPS paths.
The app links the stock AEE implementation through libaed; the original AEE
interface is retained, not replaced with a success stub. Dependencies continue
to resolve to stock cam_utils, cam3_utils, metadata, MMUtils and platform libraries;
other unvalidated source candidates are not implicitly substituted.

## Stock ABI checks

| Module | ARM32 | ARM64 | Remaining gate |
| --- | --- | --- | --- |
| libcam3_utils | Exact exports; 12 hidden table signature differences | Exact exports; 14 hidden table signature differences | Full hidden-method and stream-buffer/fence lifecycle review |
| libcam3_app | Exact exports and inspected tables | Exact exports; 11 hidden table signature differences | Hidden destructors, camera3/Gralloc buffer returns and request/result ordering |
| libcam3_pipeline | All stock function exports; 7 hidden table signature differences | All stock function exports; 27 hidden table signature differences | Full hidden-method, graph/flush/fence review and controlled runtime tests |

Every inspected table size and named slot order now matches stock. All remaining
slot differences are in hidden instruction signatures. They include PC-relative
addresses, but ARM32 stream-buffer signatures also have differing prologues;
no full implementation equivalence is claimed. NULL/UNRESOLVED reader labels
are not independent validation of callable targets. Direct DT_NEEDED consumer
coverage does not cover unknown dlsym callers or all private object layouts.

Pipeline omits 28 stock _xlog_rec objects in each ABI. ELF types were checked:
all are STT_OBJECT logging records, not missing function implementations. None
is required by the direct consumers checked. There are no extra exports in the
final group. The full symbol lists remain in the machine-readable report.

## Pipeline callback compatibility fix

Original ALPS had an extra early callback on IPipelineNodeCallback, a data
callback on IDispatcher and an intermediate DispatcherBase. This changed
virtual table sizes/order relative to Nikel even though required dynamic imports
resolved. Restoring function names alone did not fix the interface.

Batch6 now uses local compatibility copies of IPipelineNode.h and PipelineContext.h.
The newer early/data callback path and state are omitted from this candidate;
DefaultDispatcher derives directly from IDispatcher and owns its flush lock/state.
This restores the stock interface rather than adding a no-op callback. Shared
ALPS SDK headers and existing working HAL SDK remain unchanged by this adaptation.

The final checker confirms exact exported critical table equality, including
hidden short signatures: ARM32 IPipelineNodeCallback 76 bytes, IDispatcher 96,
DefaultDispatcher 96; ARM64 exported DefaultDispatcher 192. ARM64 stock does not
export the other two interface tables, so they are not independently cleared by
this dynamic-table comparison. Before-fix values were 80/108/124 on ARM32 and
248 for ARM64 DefaultDispatcher. Both final ABI artifacts have no table size
mismatch among the tables compared.

Stock and candidate flush disassembly also agree on lock/state offsets:
ARM32 lock +4 and state +44; ARM64 lock +8 and state +64. Methods take the write
lock, store true/false, then unlock. This is bounded evidence for these methods,
not proof that every pipeline structure or asynchronous lifetime is compatible.

## Preservation and reports

All 20 protected vendor baseline files, six rollback originals and every
imported/adapted source hash were verified. B6 tuning, sensor metadata providers,
NVRAM/LSC, 3A and kernel OTP remain selected and unchanged. Working camera
libraries were not replaced. Original source imports retain upstream formatting;
no broad whitespace rewrite was performed.

[Machine-readable results](2026-12-10-camera-batch6-results.json) include artifact
hashes, dependencies, required consumers, exports, inspected tables and summary
counts. Private build logs, before-fix ABI evidence, final flush disassembly,
stock originals and candidates are in workspace
camera-research/2026-12-10-camera-batch6/. No phone access, installation, full ZIP
build, production selection change or push was performed. Review the remaining
hidden methods and lifetimes before testing one candidate at a time on a phone.
