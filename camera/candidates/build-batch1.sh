#!/bin/bash
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_BATCH1=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -k -j"${NIKEL_BUILD_JOBS:-6}" libcamdrv_imem.nikel_candidate libcamdrv_imem.nikel_candidate_32 libcam.exif.v3.nikel_candidate libcam.exif.v3.nikel_candidate_32 libcam.utils.sensorlistener.nikel_candidate libcam.utils.sensorlistener.nikel_candidate_32 libcam.metadata.nikel_candidate libcam.metadata.nikel_candidate_32
