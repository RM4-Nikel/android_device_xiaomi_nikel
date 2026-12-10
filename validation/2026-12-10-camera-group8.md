# Camera group 8: app, pipeline and device3 — 2026-12-10

The requested larger trial contains libcam3_app, libcam3_pipeline and
libcam.device3, built for ARM/ARM64 and installed as six files. Commit adcc767
opts all three into the scoped stock Nikel numeric-format view. Compiler
dependencies confirm that view in all 40 units: app 6, pipeline 10 and device3 4
per ABI. All 20 protected vendor baseline hashes match. B6 tuning, provider
metadata, calibration/NVRAM, OTP, Boot and recovery remain unchanged.

## Initial preflight and observed issue

Required vendor consumer imports and strong dependency imports resolve. Table
sizes and named virtual slot order match. The inspected critical callback tables
initially match exactly: ARM32 IPipelineNodeCallback 76 bytes, IDispatcher 96,
DefaultDispatcher 96; ARM64 DefaultDispatcher 192. Other interface tables not
exported by stock ARM64 are not independently proven. Pipeline lacks only 28
unused stock _xlog_rec STT_OBJECT logging records per ABI; no required function
was replaced by a stub. Factory/default library names match stock. All three
candidates passed RTLD_NOW dlopen/dlclose in both ABIs before installation.

The user confirmed ordinary photo/video operation, and initial three reopens
passed without a mediaserver restart. However the fresh log exposed one late
callback case (two error lines): DefaultDispatcher requested a weak node map
for an already completed frame; its completion timestamp was nonzero and the
map had expired during close/flush. Both getPipelineNodeMap and dispatcher
reported Bad PipelineNodeMap. This message was not found in the saved stock
pipeline windows. The evidence is retained rather than declaring the first
trial fully clean.

## Dispatch lifecycle correction

Commit adca6d6 introduces a private owned-frame identity registry. It does not
own frames, nodes or contexts. A strong frame argument pins the registered owner
while the registry lock is released. The concrete resolver snapshots completion
and weak-map promotion under the existing frame RW lock. Completed frames are
not dispatched further; active missing maps still follow the existing error
path. Foreign frame implementations retain the original virtual getter path.
A Ready snapshot pins its routing map like the original getter. No callback
slot or concrete-frame data member is added; the hidden destructor overrides
the existing destructor slot and removes the registry identity. The registry is
initialized by the loader, avoiding legacy lazy-static initialization assumptions.

The shared SDK callback interfaces and protected B6 data were not altered.
Host regression tests reuse the production core and pass ASan/UBSan: completed
expired maps are not promoted, active missing maps remain Invalid, Ready pins
map lifetime, completion does not retain contexts, and registry lookup/add/remove
is exercised concurrently. This is not complete proof of every Android lock,
frame ownership race or hardware fence path.

Pipeline rebuilt for both ABIs and passed full required-import checking again.
Table sizes/named slots remain unchanged. ARM32 critical tables remain exact;
ARM64 DefaultDispatcher remains 192 bytes with unchanged named order, while two
hidden short instruction labels differ after code/link changes. Full hidden
function equivalence is not claimed. Both corrected pipelines passed fresh
process dlopen/dlclose. App/device3 hashes did not change for the dispatch fix.

## Phone result after correction

Actual pre-group files were saved on host and phone, hash-verified, with a full
restore-group.sh. The initial source pipeline copies/evidence were separately
saved before the correction. All six installed file hashes match after reboot
and after tests, with root:root/0644/system_file. System is read-only, SELinux
Enforcing. Gallery fixes, earlier working camera groups and the numeric-format
correction were preserved. The user again confirmed both cameras, photo saving,
Gallery opening and video recording/playback with sound.

Five subsequent ordinary-camera open/close cycles passed. Mediaserver stayed
PID 355, no new tombstone or fatal/missing-symbol match appeared, and no
Bad PipelineNodeMap occurred in the corrected boot/user/five-cycle windows.
The saved corrected phone log has 74 cancellation-class WARN messages; the
fresh five-cycle log has 63. These release-without-USED/status-0x8 warnings also
occur in the stock baseline. A missing optional stream-0x1 warning also occurred
in saved stock pipeline logs. Neither message nor cancellation behavior was
silenced. No other candidate-tag error matched in the corrected windows. Phone
logging was stopped and files retained locally after collection.

## Scope

All three libraries are mapped in the 32-bit mediaserver. Camera dumps still
report device version 0x100 for both sensors: this is the ordinary HAL1 workflow,
not independent proof of complete HAL3 device3/app sessions. Mapping a DSO does
not prove every method was executed. ARM64 coverage is loader/unloader only.
Full HAL3 configure/request/flush, hardware-format breadth, long-run leaks/races
and all hidden/private layouts remain future validation. The guard addresses
the observed completed-frame callback case; it does not suppress live-frame
errors or claim to solve every lifecycle race.

The group remains installed with exact rollback copies. Private logs, user media
filenames and phone identifiers are not copied into this repository. No ZIP,
production product-selection change or GitHub push was performed.
