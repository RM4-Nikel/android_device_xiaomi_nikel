#!/bin/bash
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_BATCH4=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -k -j"${NIKEL_BUILD_JOBS:-6}" libeffecthal.jpg.nikel_candidate libeffecthal.jpg.nikel_candidate_32 libcam.featureio.pipe.utility.nikel_candidate libcam.featureio.pipe.utility.nikel_candidate_32 libcam.featureio.pipe.panorama.nikel_candidate libcam.featureio.pipe.panorama.nikel_candidate_32 libcam.feature.ot.nikel_candidate libcam.feature.ot.nikel_candidate_32
