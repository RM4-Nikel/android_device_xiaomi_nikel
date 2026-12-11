#!/bin/bash
# Coherent experimental source stack; compilation only, never contacts a phone.
set -e
export NIKEL_BUILD_CAMERA_NEXT=true
export NIKEL_CAMADAPTER_MFLL=1
export NIKEL_CAMERA_SOURCE_3A=true
bash device/xiaomi/nikel/mtk/camera/candidates/build-next.sh
bash device/xiaomi/nikel/mtk/camera/candidates/build-all.sh
