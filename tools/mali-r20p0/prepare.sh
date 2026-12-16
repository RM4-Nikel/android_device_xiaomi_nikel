#!/bin/bash
set -euo pipefail
: "${ANDROID_PRODUCT_OUT:?}"
for l in lib lib64; do
  mkdir -p stage/$l/{hw,egl} test/$l
  while read -r f; do
    src=raw/$l/$f
    dst=stage/$l/$f
    test -s "$src"
    cp "$src" "$dst"
    case "$f" in
      egl/*|hw/hwcomposer*) patchelf --add-needed libutilscallstack.so "$dst";;
      vendor.*) patchelf --remove-needed android.hidl.base@1.0.so "$dst";;
    esac
  done < <(cat list extra)
  python3 - "$ANDROID_PRODUCT_OUT/system/$l/libhardware.so" test/$l/libhardware.so "$l" <<'PY'
import sys,pathlib
data=pathlib.Path(sys.argv[1]).read_bytes()
for root in ('system','vendor','odm'):
    orig=f'/{root}/{sys.argv[3]}/hw'.encode()
    assert orig in data
    data=data.replace(orig,b'./hw'.ljust(len(orig),b'\0'))
pathlib.Path(sys.argv[2]).write_bytes(data)
PY
done
