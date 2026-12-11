#!/bin/bash
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_BATCH6=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -k -j"${NIKEL_BUILD_JOBS:-6}" libcam3_utils.nikel_candidate libcam3_utils.nikel_candidate_32 libcam3_app.nikel_candidate libcam3_app.nikel_candidate_32 libcam3_pipeline.nikel_candidate libcam3_pipeline.nikel_candidate_32
