LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := android.hardware.biometrics.fingerprint@2.1-service.nikel
LOCAL_MULTILIB := 64
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_SRC_FILES := BiometricsFingerprint.cpp service.cpp
LOCAL_INIT_RC := android.hardware.biometrics.fingerprint@2.1-service.nikel.rc
LOCAL_SHARED_LIBRARIES := libbinder libcutils liblog libhidlbase libhidltransport libhardware libutils android.hardware.biometrics.fingerprint@2.1
LOCAL_CFLAGS := -Wall -Wextra -Werror
include $(BUILD_EXECUTABLE)
