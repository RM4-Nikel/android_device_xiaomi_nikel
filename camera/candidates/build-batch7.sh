#!/bin/bash
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_BATCH7=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -k -j"${NIKEL_BUILD_JOBS:-6}" libcam.device1.nikel_candidate libcam.device1.nikel_candidate_32 libcam.device3.nikel_candidate libcam.device3.nikel_candidate_32 libcam_platform.nikel_candidate libcam_platform.nikel_candidate_32
