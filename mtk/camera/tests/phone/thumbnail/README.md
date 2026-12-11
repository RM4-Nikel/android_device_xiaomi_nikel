# Video thumbnail shutdown probe

Compile ThumbProbe.java against Android 23 stubs, dex the resulting class and
run the jar with CLASSPATH and app_process. Supply local video paths as arguments.
The probe repeats getFrameAtTime(-1) three times per clip and releases every
retriever and Bitmap. It prints dimensions and elapsed time, not video contents.
Wait for sys.boot_completed=1 and mounted media before running.
Use a host timeout: an unfinished call is a failure, not a successful test.

On Nikel, apply frameworks-av-thumbnail-eos.patch and
frameworks-av-mtk-thumbnail-mode.patch to frameworks/av, after the existing MTK
video patches. BoardConfig enables TARGET_MTK_THUMBNAIL_MODE. Build libstagefright
and libstagefright_32; preserve actual phone copies before replacing either ABI.
Do not clear Gallery data or remove source media to make this probe pass.
