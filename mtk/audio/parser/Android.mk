LOCAL_PATH := $(call my-dir)
ifeq ($(NIKEL_AUDIO_PRIVATE_TUNING),true)
ifeq ($(NIKEL_BUILD_ALPS_LIBRARIES),true)
ifeq ($(findstring NIKEL_AUDIO_PRIVATE_TUNING,$(shell cat hardware/mediatek/audio_param_parser/Android.mk)),)
$(error Apply device/xiaomi/nikel/patches/hardware-mediatek-audio-parser-provider.patch to hardware/mediatek first)
endif
endif
NIKEL_AUDIO_PARSER_GEN := $(call intermediates-dir-for,ETC,nikel_audio_parser_private)
NIKEL_AUDIO_PARSER_TOOL := $(LOCAL_PATH)/patch-paths.py

$(NIKEL_AUDIO_PARSER_GEN)/lib/libaudio_param_parser.so: PRIVATE_TOOL := $(NIKEL_AUDIO_PARSER_TOOL)
$(NIKEL_AUDIO_PARSER_GEN)/lib/libaudio_param_parser.so: vendor/xiaomi/nikel/proprietary/lib/libaudio_param_parser.so $(NIKEL_AUDIO_PARSER_TOOL)
	$(hide) python3 $(PRIVATE_TOOL) --arch arm $< $@
$(NIKEL_AUDIO_PARSER_GEN)/lib64/libaudio_param_parser.so: PRIVATE_TOOL := $(NIKEL_AUDIO_PARSER_TOOL)
$(NIKEL_AUDIO_PARSER_GEN)/lib64/libaudio_param_parser.so: vendor/xiaomi/nikel/proprietary/lib64/libaudio_param_parser.so $(NIKEL_AUDIO_PARSER_TOOL)
	$(hide) python3 $(PRIVATE_TOOL) --arch arm64 $< $@

# Explicit install-copy modules avoid colliding with the optional source-built
# libaudio_param_parser linker module. The stock SONAME/ABI are unchanged.
include $(CLEAR_VARS)
LOCAL_MODULE := nikel_audio_parser_private32
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_STEM := libaudio_param_parser.so
LOCAL_MODULE_PATH := $(TARGET_OUT)/lib
LOCAL_PREBUILT_MODULE_FILE := $(NIKEL_AUDIO_PARSER_GEN)/lib/libaudio_param_parser.so
include $(BUILD_PREBUILT)
include $(CLEAR_VARS)
LOCAL_MODULE := nikel_audio_parser_private64
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_STEM := libaudio_param_parser.so
LOCAL_MODULE_PATH := $(TARGET_OUT)/lib64
LOCAL_PREBUILT_MODULE_FILE := $(NIKEL_AUDIO_PARSER_GEN)/lib64/libaudio_param_parser.so
include $(BUILD_PREBUILT)
endif
