#!/bin/bash
set -eu
# Build from an external ALPS checkout and an existing Nikel Pie product.
# Usage: ALPS_ROOT=/path/to/alps bash build.sh arm|arm64
here=$(cd "$(dirname "$0")" && pwd)
los=${ANDROID_BUILD_TOP:-$HOME/los16}
a=$(realpath "${ALPS_ROOT:?Set ALPS_ROOT to the MT6797 source root}")
case ${1:-} in arm|arm64) ;; *) echo "Expected arm or arm64" >&2; exit 2;; esac
c=$a/vendor/mediatek/proprietary/hardware/mtkcam
m=$c/feature/common/mfnr
out=${ANDROID_PRODUCT_OUT:-$los/out-nikel-pie/target/product/nikel}
out=$(realpath "$out")
w=$(mktemp -d "${TMPDIR:-/tmp}/nikel-mfll.XXXXXXXX")
echo "Build directory: $w"
patch -s --fuzz=0 -o "$w/MfllCore.cpp" "$m/core/MfllCore.cpp" <"$here/fortify.patch"
patch -s --fuzz=0 -o "$w/MfllImageBuffer.cpp" "$m/modules/1.0/MfllImageBuffer.cpp" <"$here/mfll.patch"
bin=$a/prebuilts/clang/linux-x86/host/3.6/bin
arch=${1:-arm}; l=lib; target=armv7-linux-androideabi; flags="-mthumb -mfpu=neon -mfloat-abi=softfp"
if [ "$arch" = arm64 ]; then l=lib64; target=aarch64-linux-android; flags=; fi
mkdir -p "$w/$arch" "$w/candidate/$l"
cd "$a"
inc=()
for d in "$los/device/xiaomi/nikel/mtk/camera/hal/sdk/uapi" "$c/middleware/v1.4/include" \
    "$c/include/algorithm/mt6797" "$c/aaa/include/IPv1.1" \
    vendor/mediatek/proprietary/custom/mt6797/cgen/cfgfileinc "$c/feature/include/common/mfnr" "$m/core" \
    "$m/modules/1.0" "$c" "$c"/{common,utils}/include "$c/drv/include/mt6797"{,/iopipe,/imageio,/drv} \
    "$c"/{include/mt6797,include/algorithm,hal/include,hal/include/mt6797,aaa/include,aaa/include/mt6797} \
    "$c"/../gralloc_extra/include vendor/mediatek/proprietary/custom/mt6797/hal/inc{,/isp_tuning} \
    vendor/mediatek/proprietary/custom/common/hal/inc vendor/mediatek/proprietary/hardware/include \
    system/core/include hardware/libhardware/include frameworks/native/include frameworks/av/include \
    system/media/camera/include external/libcxx/include external/libcxxabi/include \
    bionic/libc/{arch-$arch/include,include,kernel/uapi/asm-$arch,kernel/uapi,kernel/android/uapi} ; do \
    inc+=("-I$d"); done

for f in "$m"/core/Mfll{Core,Events,FeatureDump,FeatureMrp,Property}.cpp \
    "$m"/modules/1.0/Mfll{ImageBuffer,Mfb,Capturer,Memc,Bss,Strategy,Nvram,ExifInfo,FeaturePerf}.cpp; do
 n=$(basename "$f" .cpp)
 if [ -e "$w/$n.cpp" ]; then f="$w/$n.cpp";fi
"$bin/clang++" -target "$target" $flags -include memory -include cutils/trace.h -std=gnu++14 \
    -Wno-c++11-narrowing -fPIC -fno-exceptions -fno-rtti -Os -fstack-protector-strong -D_FORTIFY_SOURCE=2 \
    -nostdinc++ -nostdlibinc -DANDROID -D__ANDROID_API__=23 -DNDEBUG -DMTKCAM_LOG_LEVEL_DEFAULT=2 -DMT6797 \
    -DL1_CACHE_BYTES=32 -DMFLL_CORE_VERSION_MAJOR=1 -DMFLL_CORE_VERSION_MINOR=5 -DMFLL_MC_THREAD_NUM=10 \
    -DMFLL_USING_IMAGEBUFFER_QUEUE=12 "${inc[@]}" -c "$f" -o "$w/$arch/$n.o" >"$w/$arch/$n.log" 2>&1 || { \
    grep -m2 'error:' "$w/$arch/$n.log"|cut -c1-175; exit 1; }
done
test "$(ls "$w/$arch"/*.o|wc -l)" = 14
obj=obj_arm; g=arm/arm-linux-androideabi-4.9
if [ "$arch" = arm64 ]; then obj=obj; g=aarch64/aarch64-linux-android-4.9; fi
crt="$out/$obj/lib"
libdir="$out/system/$l"
libs="-lutils -lcutils -lstdc++ -lm4u -lmedia -lcamalgo -lcameracustom -lcam_utils -lcam.iopipe -lcam_hwutils -lcam.hal3a.v3 -lcam.metadata -lcam.halsensor -lcam.hal3a.v3.nvram -lc++ -ldl -lc -lm"
"$los"/prebuilts/clang/host/linux-x86/clang-4691093/bin/ld.lld --error-limit=0 -shared -s --build-id \
    -soname libmfllcore.so -z relro -z now -z noexecstack --no-undefined --exclude-libs libgcc.a -o \
    "$w/candidate/$l/libmfllcore.so" "$crt/crtbegin_so.o" "$w/$arch/"*.o -L"$libdir" $libs -llog \
    "$los"/prebuilts/gcc/linux-x86/$g/lib/gcc/*/*/libgcc.a "$crt/crtend_so.o"
sha256sum "$w/candidate/$l/libmfllcore.so"
