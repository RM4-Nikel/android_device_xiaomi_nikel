#!/bin/bash
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_REMAINING=true
export NIKEL_CAMADAPTER_MFLL="${NIKEL_CAMADAPTER_MFLL:-1}"
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j"${NIKEL_BUILD_JOBS:-4}" libcam.camadapter.nikel_candidate libcam.camadapter.nikel_candidate_32
