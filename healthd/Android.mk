LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := libhealthd.nikel
LOCAL_SRC_FILES := healthd_board_nikel.cpp
LOCAL_C_INCLUDES := system/core/healthd system/core/include
LOCAL_CFLAGS := -Wall -Werror
include $(BUILD_STATIC_LIBRARY)
