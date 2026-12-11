#!/bin/bash
# Run from the CM13 root with the existing Java 8 / Python 2 environment.
set -e
export LC_ALL=C
export NIKEL_BUILD_EXIF_CANDIDATE=true
export OUT_DIR=out-nikel-exif-candidate
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j"${NIKEL_BUILD_JOBS:-6}" libcam.exif.nikel_candidate libcam.exif.nikel_candidate_32
