LOCAL_PATH := $(call my-dir)
ifeq ($(PLATFORM_SDK_VERSION),28)
include $(CLEAR_VARS)
LOCAL_MODULE := nikel_nvram_pie
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_MODULE_STEM := nvram_daemon
LOCAL_MODULE_PATH := $(TARGET_OUT_EXECUTABLES)
LOCAL_MULTILIB := 32
LOCAL_STRIP_MODULE := false
LOCAL_PREBUILT_MODULE_FILE := $(call intermediates-dir-for,EXECUTABLES,nikel_nvram_pie)/fixed/nvram_daemon
$(LOCAL_PREBUILT_MODULE_FILE): $(LOCAL_PATH)/fstab-init.py vendor/xiaomi/nikel/proprietary/bin/nvram_daemon
	$(hide) python3 $^ $@
include $(BUILD_PREBUILT)
endif
