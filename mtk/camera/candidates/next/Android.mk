# Additional source candidates: host-only, no product package switch.
ifeq ($(NIKEL_BUILD_CAMERA_NEXT),true)
NIKEL_CAMERA_CANDIDATE_PATH := device/xiaomi/nikel/mtk/camera/candidates
NIKEL_NEXT_PATH := $(call my-dir)
include $(sort $(wildcard $(NIKEL_NEXT_PATH)/modules/*.mk))
endif
