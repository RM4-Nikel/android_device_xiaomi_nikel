# LineageOS 16 platform patches

Apply with git am from the indicated platform checkout before building Nikel.
These patches are independent of the archived CM13 patch queue.

- build/make: `0001-build-copy-overrides.patch` registers and imports
  PRODUCT_COPY_FILES_OVERRIDES, then filters copied prebuilts by destination.
  This prevents stock copies from replacing selected source HAL modules.

- Apply `0002-build-copy-overrides-readonly.patch` after 0001: filters through a
  working list, respecting Pie readonly product variables and logging overrides.

- system/core: `0003-core-mtk-xlog.patch` restores the bounded legacy MTK
  xlog ABI through the existing liblog writer; includes a host formatting test.

- packages/apps/FMRadio: `0004-fmradio-clang-unused.patch` removes dead locals
  and marks parameters unused only where the configured implementation ignores them.
  Compiler warning/error policy is unchanged.

- packages/apps/FMRadio: `0005-fmradio-jni-arguments.patch` completes unused
  JNI argument cleanup and removes the inactive signal handler.

- packages/apps/FMRadio: `0006-fmradio-dead-scan-flag.patch` removes an
  unreferenced static flag diagnosed after JNI arguments were fixed.
