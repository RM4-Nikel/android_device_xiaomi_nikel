LOCAL_PATH := $(call my-dir)

ifeq ($(TARGET_DEVICE),nikel)
include $(LOCAL_PATH)/mtk/hal-config.mk
include $(call all-makefiles-under,$(LOCAL_PATH))
endif
