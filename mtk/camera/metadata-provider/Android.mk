LOCAL_PATH := $(call my-dir)
ifneq ($(filter true,$(NIKEL_BUILD_HALSENSOR_CANDIDATE) $(NIKEL_BUILD_HALSENSOR_RUNTIME_CANDIDATE)),)
NIKEL_CAM_META_GEN := $(call intermediates-dir-for,ETC,nikel_cam_b6meta_candidate)
NIKEL_CAM_META_TOOL := $(LOCAL_PATH)/prepare.py
$(NIKEL_CAM_META_GEN)/lib/libcam.b6meta.so: PRIVATE_TOOL := $(NIKEL_CAM_META_TOOL)
$(NIKEL_CAM_META_GEN)/lib/libcam.b6meta.so: vendor/xiaomi/nikel/proprietary/lib/libcam.halsensor.so $(NIKEL_CAM_META_TOOL)
	$(hide) python3 $(PRIVATE_TOOL) --abi lib $< $@
$(NIKEL_CAM_META_GEN)/lib64/libcam.b6meta.so: PRIVATE_TOOL := $(NIKEL_CAM_META_TOOL)
$(NIKEL_CAM_META_GEN)/lib64/libcam.b6meta.so: vendor/xiaomi/nikel/proprietary/lib64/libcam.halsensor.so $(NIKEL_CAM_META_TOOL)
	$(hide) python3 $(PRIVATE_TOOL) --abi lib64 $< $@
include $(CLEAR_VARS)
LOCAL_MODULE := nikel_cam_b6meta32_candidate
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_STEM := libcam.b6meta.so
LOCAL_MODULE_PATH := $(TARGET_OUT)/lib
LOCAL_PREBUILT_MODULE_FILE := $(NIKEL_CAM_META_GEN)/lib/libcam.b6meta.so
include $(BUILD_PREBUILT)
include $(CLEAR_VARS)
LOCAL_MODULE := nikel_cam_b6meta64_candidate
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_STEM := libcam.b6meta.so
LOCAL_MODULE_PATH := $(TARGET_OUT)/lib64
LOCAL_PREBUILT_MODULE_FILE := $(NIKEL_CAM_META_GEN)/lib64/libcam.b6meta.so
include $(BUILD_PREBUILT)
endif
