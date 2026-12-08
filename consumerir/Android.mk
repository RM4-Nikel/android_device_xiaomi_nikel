LOCAL_PATH := $(call my-dir)
ifeq ($(NIKEL_BUILD_CONSUMERIR_CANDIDATE),true)
include $(CLEAR_VARS)
LOCAL_MODULE := consumerir.nikel_candidate
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := consumerir.c
LOCAL_CFLAGS := -std=gnu99 -Wall -Wextra -Werror
LOCAL_SHARED_LIBRARIES := liblog
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
endif
