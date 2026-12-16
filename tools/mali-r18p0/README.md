# Nikel Pie: isolated Midgard compatibility tests

Diagnostic files only. No product makefile selects these files. The Sony candidate
failed on native buffers and must stay out of production builds.

## Reproduction

Run `bash build.sh` in this directory with ANDROID_BUILD_TOP and ANDROID_PRODUCT_OUT
set for an already built arm64 Nikel Pie tree. The host cross-compiler is GCC 4.9.
The linker can warn about the indirect ld-android.so dependency of libdl. Both
executables loaded on Nikel. Use a separate empty temporary directory per ABI on
the device. No root or persistent changes are needed. Invoke the appropriate
probe with an absolute library path, then repeat with the extra argument
`gralloc`. Set LD_LIBRARY_PATH only for the candidate probe process to its own
ABI directory containing libgpu_nkl.so. Do not export it system-wide.

The default run uses a 128x128 pbuffer. The second run allocates an RGBA8888
AHardwareBuffer, imports an EGLImage, binds a texture and framebuffer, then checks
32 alternating red/green frames. Require the success string and status zero.
Even a pass does not test an entire display pipeline.

## Candidate

Source: [Sony MT6757 vendor, e42fc4f5](https://github.com/JBWKZ2099/android_vendor_sony_mt6757-common/tree/e42fc4f536f3d1cff2059e370f106e9d3b79f1b5/proprietary/vendor).
Use the two original lib[64]/egl/libGLES_mali.so files as inputs to
`python3 adapt.py INPUT OUTPUT` separately. The hash-guarded script changes a
single DT_NEEDED string without moving any ELF regions. The adapter keeps
Nikel libgpu_aux as a dependency and supplies GpuAuxIsUIPQFormat via the MTK
gralloc format query. It cannot translate a private gralloc handle layout.

## Device result, 2026-12-16

Nikel running the r18p0-00cet0 kernel:
- Sony r18p0 reports GLES 3.2 and passed both pbuffer tests. In a system test
  SurfaceFlinger loaded, but Settings and SystemUI aborted with GL_OUT_OF_MEMORY.
  The driver explicitly reported a gralloc private structure mismatch.
- Restored both r7p0 files from verified backups and removed the adapters.
  Android booted successfully with the original libraries. No data wipe.
- Nikel native handle: version 12, 2 fds, 35 integers. The Sony driver reached
  EGLImage creation, then exited with status 138 before framebuffer readiness
  on both ABIs. The exact instruction responsible was not established.
- Working baseline r7p0 ARM64 passed both tests. ARM32 aborted in the pbuffer
  test and failed after framebuffer setup in the native test (status 133).
  This issue predates the Sony installation for the pbuffer case.
- Both inspected SHIFT6m OTAs (2.0.L.20230421 and 1.9.G.20231220) had
  r20p0-01rel0 in their ARM64 vendor library. No r18p0 MT6797 pair was
  established in this search.
