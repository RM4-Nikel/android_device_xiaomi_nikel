LOCAL_PATH := $(call my-dir)
ifneq ($(filter true,$(NIKEL_BUILD_CONSUMERIR_CANDIDATE) $(NIKEL_BUILD_CONSUMERIR_FROM_SOURCE)),)
include $(CLEAR_VARS)
ifeq ($(NIKEL_BUILD_CONSUMERIR_FROM_SOURCE),true)
LOCAL_MODULE := consumerir.mt6797
else
LOCAL_MODULE := consumerir.nikel_candidate
endif
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := consumerir.c
LOCAL_CFLAGS := -std=gnu99 -Wall -Wextra -Werror
LOCAL_SHARED_LIBRARIES := liblog
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
endif
