#!/bin/bash
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_REMAINING=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
mapfile -t remaining_modules < device/xiaomi/nikel/mtk/camera/candidates/remaining/linked-modules.txt
build_targets=()
for module in "${remaining_modules[@]}"; do
    build_targets+=("${module}.nikel_candidate" "${module}.nikel_candidate_32")
done
make -j"${NIKEL_BUILD_JOBS:-4}" "${build_targets[@]}"
