LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := android.hardware.bluetooth@1.0-service.nikel
LOCAL_MODULE_RELATIVE_PATH := hw
# Legacy libbt-vendor exists only for ARM32 in system/lib. Keep this non-Treble
# bridge in the system namespace so its unchanged stock dependencies resolve.
LOCAL_MULTILIB := 32
LOCAL_SRC_FILES := service.cpp
LOCAL_INIT_RC := android.hardware.bluetooth@1.0-service.nikel.rc
LOCAL_SHARED_LIBRARIES := liblog libcutils libdl libbase libutils libhardware \
    libhidlbase libhidltransport android.hardware.bluetooth@1.0
LOCAL_REQUIRED_MODULES := android.hardware.bluetooth@1.0-impl.nikel
LOCAL_CFLAGS := -Wall -Werror
include $(BUILD_EXECUTABLE)

include $(call all-makefiles-under,$(LOCAL_PATH))
