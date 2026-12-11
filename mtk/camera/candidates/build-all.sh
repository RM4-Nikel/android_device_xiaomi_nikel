#!/bin/bash
# Isolated candidates only: no product package switch, installation or flashing.
set -e
export OUT_DIR=out-nikel-exif-candidate
for batch in 1 2 3 4 5 6 7; do export "NIKEL_BUILD_CAMERA_BATCH${batch}=true"; done
export NIKEL_BUILD_HALSENSOR_CANDIDATE=true
export NIKEL_BUILD_EXIF_CANDIDATE=true
export NIKEL_BUILD_CAMERA_REMAINING=true
export NIKEL_BUILD_CAMERA_IMAGEIO_PAIR=true
export NIKEL_BUILD_CAMERA_MORPHO=true
export NIKEL_BUILD_CAMERA_MORPHO_SHOTS=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
mapfile -t candidate_modules < <(python3 - <<'PY'
from pathlib import Path
import re
r=Path('device/xiaomi/nikel/mtk/camera/candidates')
names=set()
for p in [r/'Android.mk',r/'remaining/modules.mk']:
    names.update(re.findall(r'^LOCAL_MODULE := (lib[\w.]+\.nikel_candidate)$',p.read_text(),re.M))
names.update(['libcam.halsensor.nikel_candidate','libcam.exif.nikel_candidate'])
print('\n'.join(sorted(names)))
PY
)
if [ "${#candidate_modules[@]}" -eq 0 ]; then exit 2; fi
build_targets=()
for module in "${candidate_modules[@]}"; do build_targets+=("$module" "${module}_32"); done
make -j"${NIKEL_BUILD_JOBS:-4}" libimageio_plat_drv.nikel_candidate libimageio_plat_drv.nikel_candidate_32
python3 device/xiaomi/nikel/mtk/camera/candidates/stage-imageio-link.py "$PWD"
make -k -j"${NIKEL_BUILD_JOBS:-4}" "${build_targets[@]}"
