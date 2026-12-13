LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := libnikel_icu55_compat
LOCAL_SRC_FILES := icu55.cpp
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := libicuuc
LOCAL_CFLAGS := -Wall -Wextra -Werror
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libnikel_audio_compat
LOCAL_SRC_FILES := audio_legacy.cpp
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := liblog
LOCAL_CFLAGS := -Wall -Wextra -Werror
include $(BUILD_SHARED_LIBRARY)
