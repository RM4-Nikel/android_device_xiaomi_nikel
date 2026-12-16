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

include $(CLEAR_VARS)
LOCAL_MODULE := nikel_agps_pie
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_MODULE_STEM := mtk_agpsd
LOCAL_MODULE_PATH := $(TARGET_OUT_EXECUTABLES)
LOCAL_MULTILIB := 32
LOCAL_STRIP_MODULE := false
LOCAL_PREBUILT_MODULE_FILE := $(call intermediates-dir-for,EXECUTABLES,nikel_agps_pie)/fixed/mtk_agpsd
$(LOCAL_PREBUILT_MODULE_FILE): $(LOCAL_PATH)/fix-agps.py vendor/xiaomi/nikel/proprietary/bin/mtk_agpsd
	$(hide) python3 $^ $@
include $(BUILD_PREBUILT)
endif

include $(LOCAL_PATH)/hal/Android.mk
