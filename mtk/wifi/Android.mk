LOCAL_PATH := $(call my-dir)
include $(call all-makefiles-under,$(LOCAL_PATH))

# Optional negative-path kernel probe, excluded from PRODUCT_PACKAGES.
LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := nikel-ambient-probe
LOCAL_SRC_FILES := ambient_probe.c
LOCAL_CFLAGS := -Wall -Werror
include $(BUILD_EXECUTABLE)
