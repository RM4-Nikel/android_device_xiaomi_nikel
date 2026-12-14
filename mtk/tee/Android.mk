LOCAL_PATH := $(call my-dir)
ifeq ($(PLATFORM_SDK_VERSION),28)
include $(CLEAR_VARS)
LOCAL_MODULE := nikel_trustonic_pie
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_MODULE_STEM := mcDriverDaemon
LOCAL_MODULE_PATH := $(TARGET_OUT_EXECUTABLES)
LOCAL_MULTILIB := 64
LOCAL_STRIP_MODULE := false
LOCAL_PREBUILT_MODULE_FILE := $(call intermediates-dir-for,EXECUTABLES,nikel_trustonic_pie)/fixed/mcDriverDaemon
$(LOCAL_PREBUILT_MODULE_FILE): $(LOCAL_PATH)/relocate-registry.py vendor/xiaomi/nikel/proprietary/bin/mcDriverDaemon
	$(hide) python3 $^ $@
include $(BUILD_PREBUILT)
endif

ifeq ($(PLATFORM_SDK_VERSION),28)
include $(CLEAR_VARS)
LOCAL_MODULE := android.hardware.gatekeeper@1.0-service.nikel
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MULTILIB := 64
LOCAL_INIT_RC := android.hardware.gatekeeper@1.0-service.nikel.rc
LOCAL_SRC_FILES := GatekeeperService.cpp
LOCAL_SHARED_LIBRARIES := android.hardware.gatekeeper@1.0 libhardware libhidlbase libhidltransport libutils liblog
LOCAL_CFLAGS := -Wall -Werror
include $(BUILD_EXECUTABLE)
endif
