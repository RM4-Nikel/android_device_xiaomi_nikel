#!/usr/bin/env bash
set -eo pipefail

device_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
android_root=$(cd -- "$device_dir/../../.." && pwd)
source "$android_root/vendor/lineage/build/tools/extract_utils.sh"
setup_vendor nikel xiaomi "$android_root" false true
DEVICE=nikel
write_headers
write_makefiles "$device_dir/proprietary-blobs.txt"
write_footers
