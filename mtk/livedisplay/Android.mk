LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := vendor.lineage.livedisplay@2.0-service.nikel
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_INIT_RC := $(LOCAL_MODULE).rc
LOCAL_SRC_FILES := ccorr.cpp
LOCAL_SHARED_LIBRARIES := libbase liblog libutils libhidlbase libhidltransport vendor.lineage.livedisplay@2.0
LOCAL_CFLAGS := -Wall -Werror
include $(BUILD_EXECUTABLE)
