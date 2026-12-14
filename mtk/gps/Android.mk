LOCAL_PATH := $(call my-dir)

ifeq ($(PLATFORM_SDK_VERSION),28)
include $(CLEAR_VARS)
LOCAL_MODULE := nikel_mnl_pie
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_STEM := libmnl.so
LOCAL_MODULE_PATH := $(TARGET_OUT)/lib
LOCAL_PREBUILT_MODULE_FILE := $(call intermediates-dir-for,ETC,nikel_mnl_pie)/fixed/libmnl.so
$(LOCAL_PREBUILT_MODULE_FILE): $(LOCAL_PATH)/fix-mnl.py vendor/xiaomi/nikel/proprietary/lib/libmnl.so
	$(hide) python3 $^ $@
include $(BUILD_PREBUILT)
endif

include $(LOCAL_PATH)/hal/Android.mk
