#!/bin/bash
# Run in this directory against an existing Nikel Pie build.
set -eu
: "${ANDROID_BUILD_TOP:?Set ANDROID_BUILD_TOP to the Pie checkout}"
: "${ANDROID_PRODUCT_OUT:?Set ANDROID_PRODUCT_OUT to the built Nikel product}"
t=$ANDROID_BUILD_TOP/prebuilts/gcc/linux-x86
o=$ANDROID_PRODUCT_OUT
for l in lib lib64; do
    if [ "$l" = lib ]; then
        cc=$t/arm/arm-linux-androideabi-4.9/bin/arm-linux-androideabi-gcc
        ob=obj_arm
        linker=linker
    else
        cc=$t/aarch64/aarch64-linux-android-4.9/bin/aarch64-linux-android-gcc
        ob=obj
        linker=linker64
    fi
    mkdir -p "test/$l"
    flags=(-std=gnu11 -O2 -fPIC -nostdlib -Wl,-z,relro,-z,now,--no-undefined "-L$o/system/$l")
    "$cc" "${flags[@]}" -shared -Wl,-soname,libge_nikel.so ge.c "stage/$l/libgralloc_extra.so" -lc -o "stage/$l/libge_nikel.so"
    cp "rollback/$l/libgem.so" "stage/$l/libgem.so"
    patchelf --add-needed libutilscallstack.so --add-needed libge_nikel.so "stage/$l/libgem.so"
    "$cc" "${flags[@]}" -pie "-Wl,--dynamic-linker,/system/bin/$linker" \
        "$o/$ob/lib/crtbegin_dynamic.o" probe.c -ldl -lc \
        "$o/$ob/lib/crtend_android.o" -o "test/$l/probe"
done
