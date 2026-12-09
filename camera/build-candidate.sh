#!/bin/bash
# Run from the CM13 checkout root with the existing Java 8 / Python 2 environment.
# Builds candidates only; does not select a runtime provider or touch a phone.
set -e
export LC_ALL=C
export NIKEL_BUILD_HALSENSOR_CANDIDATE=true
export OUT_DIR=out-nikel-halsensor-candidate
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j"${NIKEL_BUILD_JOBS:-6}" libcam.halsensor.nikel_candidate libcam.halsensor.nikel_candidate_32 nikel_cam_b6meta32_candidate nikel_cam_b6meta64_candidate
