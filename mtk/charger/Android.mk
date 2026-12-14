LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := libhealthd.nikel
LOCAL_SRC_FILES := healthd_board.cpp
LOCAL_HEADER_LIBRARIES := libhealthd_headers
LOCAL_CFLAGS := -Wall -Werror
include $(BUILD_STATIC_LIBRARY)
