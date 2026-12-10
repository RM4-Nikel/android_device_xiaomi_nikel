#!/bin/bash
set -e
export OUT_DIR=out-nikel-exif-candidate
export NIKEL_BUILD_CAMERA_BATCH5=true
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -k -j"${NIKEL_BUILD_JOBS:-6}" libfeature_eis.nikel_candidate libfeature_eis.nikel_candidate_32 libfeature_cfb.nikel_candidate libfeature_cfb.nikel_candidate_32 libfeature_vfb.nikel_candidate libfeature_vfb.nikel_candidate_32
