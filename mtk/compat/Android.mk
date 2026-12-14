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

include $(CLEAR_VARS)
LOCAL_MODULE := libnikel_venc
LOCAL_SRC_FILES := venc.cpp
LOCAL_MULTILIB := 32
LOCAL_SHARED_LIBRARIES := libui libutils
# Legacy inline decStrong calls the now-private Pie Fence destructor.
LOCAL_CPPFLAGS := -fno-access-control -Wall -Wextra -Werror
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libstagefrighthw
LOCAL_MULTILIB := 32
LOCAL_SRC_FILES := omx_plugin.cpp
LOCAL_C_INCLUDES := frameworks/native/headers/media_plugin frameworks/native/headers/media_plugin/media/openmax
LOCAL_SHARED_LIBRARIES := libdl liblog libutils
LOCAL_CPPFLAGS := -std=gnu++14 -Wall -Werror
include $(BUILD_SHARED_LIBRARY)
