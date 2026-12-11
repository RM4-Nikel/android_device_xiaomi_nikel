#!/bin/bash
# Run from the CM13 checkout root. Only builds separately named HAL candidates.
set -e
export LC_ALL=C
export NIKEL_BUILD_AUDIO_CANDIDATE=true
export OUT_DIR=out-nikel-audio-candidate
source build/envsetup.sh
lunch lineage_nikel-userdebug
make -j"${NIKEL_BUILD_JOBS:-6}" audio.primary.nikel_candidate audio.primary.nikel_candidate_32
