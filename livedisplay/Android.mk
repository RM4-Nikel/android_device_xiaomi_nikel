LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := libjni_livedisplay_nikel
LOCAL_SRC_FILES := ccorr.cpp
LOCAL_SHARED_LIBRARIES := liblog
LOCAL_C_INCLUDES := $(JNI_H_INCLUDE)
LOCAL_CFLAGS := -Wall -Werror
include $(BUILD_SHARED_LIBRARY)
