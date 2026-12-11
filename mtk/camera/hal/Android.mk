LOCAL_PATH := $(call my-dir)
NIKEL_HALSENSOR_PATH := $(LOCAL_PATH)
ifeq ($(NIKEL_BUILD_HALSENSOR_CANDIDATE),true)
NIKEL_HALSENSOR_MODULE := libcam.halsensor.nikel_candidate
include $(NIKEL_HALSENSOR_PATH)/module.mk
endif
# Explicit manual-test build only: no product selection or automatic deployment.
ifeq ($(NIKEL_BUILD_HALSENSOR_RUNTIME_CANDIDATE),true)
NIKEL_HALSENSOR_MODULE := libcam.halsensor
include $(NIKEL_HALSENSOR_PATH)/module.mk
endif
