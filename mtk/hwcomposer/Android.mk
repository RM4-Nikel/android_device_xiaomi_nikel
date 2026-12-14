LOCAL_PATH := $(call my-dir)
ifeq ($(PLATFORM_SDK_VERSION),28)
include $(CLEAR_VARS)
LOCAL_MODULE := hwcomposer.nikel
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := Composer.cpp
LOCAL_HEADER_LIBRARIES := libhardware_headers libnativebase_headers
LOCAL_C_INCLUDES := frameworks/native/libs/nativewindow/include frameworks/native/libs/nativebase/include frameworks/native/libs/arect/include
LOCAL_SHARED_LIBRARIES := liblog libdl libgralloc_extra
LOCAL_CPPFLAGS := -std=gnu++14 -Wall -Werror
include $(BUILD_SHARED_LIBRARY)
endif
