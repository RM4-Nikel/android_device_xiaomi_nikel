LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := libnikel_thermal_compat
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := throttle_client.cpp
LOCAL_SHARED_LIBRARIES := libcutils
LOCAL_CFLAGS := -Wall -Wextra -Werror
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_MODULE := nikel-throttled
LOCAL_SRC_FILES := throttled.cpp
LOCAL_SHARED_LIBRARIES := libcutils liblog
LOCAL_INIT_RC := nikel-throttled.rc
LOCAL_CFLAGS := -Wall -Wextra -Werror
include $(BUILD_EXECUTABLE)
