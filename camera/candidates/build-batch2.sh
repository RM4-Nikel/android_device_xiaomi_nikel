#!/bin/bash
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_BATCH2=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -k -j"${NIKEL_BUILD_JOBS:-6}" libmtkcamera_client.nikel_candidate libmtkcamera_client.nikel_candidate_32 libcam_utils.nikel_candidate libcam_utils.nikel_candidate_32 libcam1_utils.nikel_candidate libcam1_utils.nikel_candidate_32 libcam.feature_utils.nikel_candidate libcam.feature_utils.nikel_candidate_32
