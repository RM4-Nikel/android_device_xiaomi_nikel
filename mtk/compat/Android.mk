LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := libnikel_icu55_compat
LOCAL_SRC_FILES := icu55.cpp
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := libicuuc
LOCAL_CFLAGS := -Wall -Wextra -Werror
include $(BUILD_SHARED_LIBRARY)
