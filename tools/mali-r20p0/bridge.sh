set -eu
{ sed '/include <linux\/types.h>/d' shift.h
sed -n '/^typedef struct disp_input_config_t {/,/^} disp_session_output_config;/p; /^struct disp_frame_cfg_t {/,/^};/p' "$ANDROID_BUILD_TOP/kernel/xiaomi/nikel/drivers/misc/mediatek/video/include/disp_session.h" | sed 's/disp_/old_/g'
} >abi.h
for l in lib lib64;do
  if [ "$l" = lib ];then arch=arm; triple=arm-linux-androideabi;else arch=aarch64; triple=aarch64-linux-android;fi
  cc=$ANDROID_BUILD_TOP/prebuilts/gcc/linux-x86/$arch/$triple-4.9/bin/$triple-gcc
  "$cc" -std=gnu11 -O2 -fPIC -nostdlib -shared -Wl,-z,relro,-z,now,--no-undefined,-soname,libdisp_nkl.so bridge.c -L"$ANDROID_PRODUCT_OUT/system/$l" -lc -o stage/$l/libdisp_nkl.so
  f=stage/$l/hw/hwcomposer.mt6797.so
  cp raw/$l/hw/hwcomposer.mt6797.so "$f"
  patchelf --add-needed libutilscallstack.so --add-needed libdisp_nkl.so "$f"
  python3 redirect.py "$f"
  python3 ged_hint.py "$f"
  readelf -Ws "$f"|grep ' UND nkctl'
done
