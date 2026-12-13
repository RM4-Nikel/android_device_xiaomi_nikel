LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := android.hardware.bluetooth@1.0-impl.nikel
LOCAL_MODULE_STEM := android.hardware.bluetooth@1.0-impl.so
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := 32
LOCAL_SRC_FILES := bluetooth_hci.cc bluetooth_address.cc vendor_interface.cc
LOCAL_SHARED_LIBRARIES := android.hardware.bluetooth@1.0 libbase libcutils libhardware libhidlbase libhidltransport liblog libutils
LOCAL_STATIC_LIBRARIES := android.hardware.bluetooth-async.nikel android.hardware.bluetooth-hci.nikel
LOCAL_CFLAGS := -Wall -Werror
include $(BUILD_SHARED_LIBRARY)
