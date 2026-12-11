#!/bin/bash
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_BATCH3=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -k -j"${NIKEL_BUILD_JOBS:-6}" libcam_hwutils.nikel_candidate libcam_hwutils.nikel_candidate_32 libcam.hal3a.v3.dng.nikel_candidate libcam.hal3a.v3.dng.nikel_candidate_32 libeffecthal.base.nikel_candidate libeffecthal.base.nikel_candidate_32 libfeatureio.featurefactory.nikel_candidate libfeatureio.featurefactory.nikel_candidate_32
