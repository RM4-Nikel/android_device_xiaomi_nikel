# ALPS standard vibrator HAL; Nikel owns the platform-specific module name.
LOCAL_PATH := $(call my-dir)
ifneq ($(filter true,$(TARGET_USES_VIBRATOR_HAL) $(NIKEL_BUILD_VIBRATOR_FROM_SOURCE) $(NIKEL_BUILD_ALPS_LIBRARIES)),)
include $(CLEAR_VARS)
LOCAL_MODULE := vibrator.$(TARGET_BOARD_PLATFORM)
LOCAL_MODULE_TAGS := optional
LOCAL_MULTILIB := both
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_SRC_FILES := vibrator.c
LOCAL_SHARED_LIBRARIES := liblog
include $(BUILD_SHARED_LIBRARY)
endif
