#!/bin/bash
# Host-only preparation. Does not install or select production camera packages.
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_NEXT=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
mapfile -t modules < <(python3 - <<'PYCODE'
from pathlib import Path
import re
names=set()
for p in Path('device/xiaomi/nikel/mtk/camera/candidates/next/modules').glob('*.mk'):
    names.update(re.findall(r'^LOCAL_MODULE := (lib[\w.]+\.nikel_next)$',p.read_text(),re.M))
print('\n'.join(sorted(names)))
PYCODE
)
if [ "${#modules[@]}" -eq 0 ]; then exit 2; fi
targets=()
for module in "${modules[@]}"; do targets+=("$module" "${module}_32"); done
make -k -j"${NIKEL_BUILD_JOBS:-4}" "${targets[@]}"
