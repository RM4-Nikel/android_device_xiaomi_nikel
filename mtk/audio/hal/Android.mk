# Both providers use the same tested sources; the candidate stays separately named.
LOCAL_PATH := $(call my-dir)
ifneq ($(filter true,$(NIKEL_BUILD_AUDIO_CANDIDATE) $(NIKEL_BUILD_AUDIO_FROM_SOURCE)),)
NIKEL_AUDIO_PATH := $(LOCAL_PATH)
include $(CLEAR_VARS)
LOCAL_MODULE := libnikel_audio_fft_candidate
LOCAL_SRC_FILES := external/fft/Audio_FFT.c external/fft/Dif_fft.c
LOCAL_C_INCLUDES := $(LOCAL_PATH)/external/fft
LOCAL_MULTILIB := both
include $(BUILD_STATIC_LIBRARY)
ifeq ($(NIKEL_BUILD_AUDIO_CANDIDATE),true)
NIKEL_AUDIO_MODULE := audio.primary.nikel_candidate
include $(NIKEL_AUDIO_PATH)/module.mk
endif
ifeq ($(NIKEL_BUILD_AUDIO_FROM_SOURCE),true)
NIKEL_AUDIO_MODULE := audio.primary.$(TARGET_BOARD_PLATFORM)
include $(NIKEL_AUDIO_PATH)/module.mk
endif
endif
