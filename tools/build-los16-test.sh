#!/usr/bin/env bash
# Run from the Android root with the host Java/Python tools configured.
set -euo pipefail
if [[ ! -f build/soong/soong_ui.bash ]]; then
    echo 'Run this script from the LineageOS source root.' >&2
    exit 2
fi
export TARGET_PRODUCT=lineage_nikel
export TARGET_BUILD_VARIANT=userdebug
export TARGET_BUILD_TYPE=release
export LINEAGE_BUILD=nikel
export OUT_DIR=${OUT_DIR:-out-nikel-pie}
exec build/soong/soong_ui.bash --make-mode "$@" bacon
