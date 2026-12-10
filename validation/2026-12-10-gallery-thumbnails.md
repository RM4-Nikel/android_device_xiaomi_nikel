# Gallery video-thumbnail shutdown — 2026-12-10

After the second source camera-library pair, the user reported gray Gallery album
tiles and requested an in-place fix, without rollback. No Gallery data/cache or
photos/videos were removed. All eight installed camera candidate files from the
two pairs remain installed, verified against their session SHA-256 manifests.
This timing does not establish a regression in either camera helper library.

## Evidence and fixes

Gallery's two decode workers were blocked in MediaMetadataRetriever.getFrameAtTime
while the remaining image jobs waited for resources. Mediaserver's active
retriever was blocked in MediaCodec.stop; other retriever clients waited for its
global lock. This explains why photos also lacked covers. Gallery did not load
the tested camera helper libraries directly. Private traces/screenshots and media
filenames remain in the local phone-test session, outside this repository.

The CM13 retriever discarded an already dequeued input buffer on input EOF without
queuing EOS. The first fix queues an empty EOS buffer and lets output drain.
An EOS-only phone build returned six thumbnails in 214–325 ms and the user
confirmed Gallery displayed normally. This was the directly demonstrated fix.

The second fix enables the stock MTK thumbnail decoder mode via vendor index
0x7f00000b. Stock Nikel libMtkOmxVdecEx SetParameter at 0x14eba reads its enable
word at offset 12; the patch supplies a 16-byte initialized OMX_PARAM_U32TYPE
with output port and nU32=1. The ALPS scalar payload must not be copied blindly.
TARGET_MTK_THUMBNAIL_MODE gates this independently of the optional AVC software
renderer, which remains disabled; normal HWC video presentation is preserved.

## Build and phone checks

Both libstagefright ABIs built successfully with OUT_DIR=out-nikel-alps,
NIKEL_BUILD_ALPS_LIBRARIES=true and lineage_nikel-userdebug. Actual installed
copies were saved locally and on the phone before replacement. Final files were
SHA-256 verified, root:root/0644 and system_file. The immediate read-only remount
reported busy; after the controlled reboot /system was verified read-only and
SELinux Enforcing. No Boot, tuning, camera metadata or kernel OTP was modified.

After final boot completed, app_process32 and app_process64 each retrieved two
existing camera clips three times: all 12 calls returned 1280x720 or 1920x1080
Bitmaps in 266–921 ms. Logs confirm MTK thumbnail mode was accepted. Mediaserver
PID 352 remained stable during and after these tests. Exact hashes and timings
are in the companion JSON. The initial probe was launched during reboot and
failed setDataSource before media storage was ready; its root app_process crash
log says SYSTEM PROCESS but belongs to ThumbProbe, not system_server. It is not
counted as a passed test. All final tests ran after sys.boot_completed=1.

The user also confirmed after the final reboot that albums/photos display
normally and video opens.

The final full camera workflow, extended playback and leak testing are not
established by these thumbnail checks. The second camera pair remains a trial;
no further pair was installed, no ROM ZIP was built and no GitHub push was made.
