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

include $(CLEAR_VARS)
LOCAL_MODULE := audio.primary.nikel
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_SRC_FILES := audio_device.cpp
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := libdl
LOCAL_HEADER_LIBRARIES := libhardware_headers
LOCAL_CFLAGS := -Wall -Wextra -Werror
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libnikel_camera_flip
LOCAL_SRC_FILES := camera_flip.cpp
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := libcamera_client libutils
LOCAL_CFLAGS := -Wall -Wextra -Werror
include $(BUILD_SHARED_LIBRARY)
