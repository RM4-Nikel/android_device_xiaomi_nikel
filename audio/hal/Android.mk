# Isolated build candidate. Never included in PRODUCT_PACKAGES.
LOCAL_PATH := $(call my-dir)
ifeq ($(NIKEL_BUILD_AUDIO_CANDIDATE),true)
NIKEL_AUDIO_PATH := $(LOCAL_PATH)
include $(CLEAR_VARS)
LOCAL_MODULE := libnikel_audio_fft_candidate
LOCAL_SRC_FILES := external/fft/Audio_FFT.c external/fft/Dif_fft.c
LOCAL_C_INCLUDES := $(LOCAL_PATH)/external/fft
LOCAL_MULTILIB := both
include $(BUILD_STATIC_LIBRARY)
LOCAL_PATH := $(NIKEL_AUDIO_PATH)
include $(CLEAR_VARS)
LOCAL_MODULE := audio.primary.nikel_candidate
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MULTILIB := both
LOCAL_ARM_MODE := arm
LOCAL_CLANG := false
LOCAL_CFLAGS := -DMTK_AUDIO_BLOUD_CUSTOMPARAMETER_V5 -DMTK_AUDIO_TUNING_TOOL_V2_PHASE=2 -DLPDK_AUDIO_USE -DUPLINK_LOW_LATENCY -DDOWNLINK_LOW_LATENCY -DMTK_INCALL_MODE_REFACTORY_SUPPORT -DSW_BTCVSD_ENABLE -DMTK_SUPPORT_AUDIO_DEVICE_API3 -DMTK_SUPPORT_BTCVSD_ALSA -DPLAYBACK_USE_24BITS_ONLY -DRECORD_INPUT_24BITS -DMTK_FM_SUPPORT_WFD_OUTPUT -DMTK_SPH_MAGICLARITY_SHAPEFIR_SUPPORT -DMTK_BASIC_PACKAGE -DMTK_HD_AUDIO_ARCHITECTURE -DMTK_AUDIO_HIERARCHICAL_PARAM_SUPPORT -DMTK_AUDIO_GAIN_TABLE -DMTK_NEW_VOL_CONTROL -D__MTK_ENABLE_MD1__ -DMTK_C2K_SUPPORT -DMTK_ECCCI_C2K -DMTK_AURISYS_PHONE_CALL_SUPPORT -DMTK_WB_SPEECH_SUPPORT -DWITH_A2DP -DMTK_AUDIO_HD_REC_SUPPORT -DFM_DIGITAL_IN_SUPPORT -DMTK_TTY_SUPPORT
LOCAL_CPPFLAGS := -Wno-error
LOCAL_SRC_FILES := \
    hardware/audio/common/aud_drv/audio_hw_hal.cpp \
    hardware/audio/common/aud_drv/AudioMTKFilter.cpp \
    hardware/audio/common/aud_drv/AudioMTKHeadsetMessager.cpp \
    hardware/audio/common/aud_drv/AudioUtility.cpp \
    hardware/audio/common/aud_drv/AudioFtmBase.cpp \
    hardware/audio/common/aud_drv/WCNChipController.cpp \
    hardware/audio/common/speech_driver/SpeechDriverFactory.cpp \
    hardware/audio/common/speech_driver/SpeechDriverDummy.cpp \
    hardware/audio/common/speech_driver/SpeechEnhancementController.cpp \
    hardware/audio/common/speech_driver/SpeechBGSPlayer.cpp \
    hardware/audio/common/speech_driver/SpeechPcm2way.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAFMController.cpp \
    hardware/audio/common/V3/aud_drv/AudioSpeechEnhanceInfo.cpp \
    hardware/audio/common/V3/aud_drv/AudioVUnlockDL.cpp \
    hardware/audio/common/V3/aud_drv/AudioSpeechEnhLayer.cpp \
    hardware/audio/common/V3/aud_drv/AudioPreProcess.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSADriverUtility.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSASampleRateController.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAHardware.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSADataProcessor.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAPlaybackHandlerBase.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAPlaybackHandlerNormal.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAPlaybackHandlerFast.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAPlaybackHandlerVoice.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAPlaybackHandlerFMTransmitter.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAPlaybackHandlerBTSCO.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAPlaybackHandlerBTCVSD.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAPlaybackHandlerHDMI.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureHandlerBase.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureHandlerNormal.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureHandlerVoice.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureHandlerFMRadio.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureHandlerANC.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureHandlerBT.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureHandlerAEC.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataClient.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureHandlerVOW.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderBase.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderNormal.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderVoice.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderVoiceUL.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderVoiceDL.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderVoiceMix.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderFMRadio.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderANC.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderBTSCO.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderBTCVSD.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderEchoRef.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderEchoRefBTSCO.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderEchoRefExt.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderTDM.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACodecDeviceBase.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACodecDeviceOutReceiverPMIC.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACodecDeviceOutEarphonePMIC.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACodecDeviceOutSpeakerPMIC.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACodecDeviceOutSpeakerEarphonePMIC.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACodecDeviceOutExtSpeakerAmp.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSADeviceConfigManager.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACodecDeviceOutReceiverSpeakerSwitch.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAParamTuner.cpp \
    hardware/audio/common/V3/aud_drv/LoopbackManager.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSALoopbackController.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSADeviceParser.cpp \
    hardware/audio/common/V3/aud_drv/AudioBTCVSDControl.cpp \
    hardware/audio/common/V3/aud_drv/AudioVolumeFactory.cpp \
    hardware/audio/common/V3/aud_drv/SpeechDataProcessingHandler.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAANCController.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureDataProviderModemDai.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSACaptureHandlerModemDai.cpp \
    hardware/audio/common/V3/speech_driver/SpeechDriverLAD.cpp \
    hardware/audio/common/V3/speech_driver/SpeechMessengerECCCI.cpp \
    hardware/audio/common/V3/speech_driver/SpeechVMRecorder.cpp \
    hardware/audio/common/V3/speech_driver/SpeechANCController.cpp \
    hardware/audio/common/V3/speech_driver/AudioALSASpeechLoopbackController.cpp \
    hardware/audio/common/V3/speech_driver/AudioALSASpeechStreamController.cpp \
    hardware/audio/mt6797/aud_drv/AudioALSACaptureHandlerTDM.cpp \
    hardware/audio/mt6797/aud_drv/AudioALSAHardwareResourceManager.cpp \
    hardware/audio/mt6797/aud_drv/AudioALSAStreamIn.cpp \
    hardware/audio/mt6797/aud_drv/AudioALSAStreamManager.cpp \
    hardware/audio/mt6797/aud_drv/AudioALSAStreamOut.cpp \
    hardware/audio/mt6797/aud_drv/AudioALSACaptureDataProviderVOW.cpp \
    hardware/audio/mt6797/aud_drv/AudioALSAVoiceWakeUpController.cpp \
    hardware/audio/mt6797/aud_drv/AudioALSAVolumeController.cpp \
    hardware/audio/mt6797/aud_drv/AudioFtm.cpp \
    hardware/audio/mt6797/speech_driver/AudioALSASpeechPhoneCallController.cpp \
    hardware/audio/common/aud_drv/AudioVIBSPKControl.cpp \
    hardware/audio/common/V3/aud_drv/AudioALSAGainController.cpp \
    hardware/audio/common/V3/aud_drv/AudioGainTableParamParser.cpp \
    hardware/audio/common/V3/speech_driver/SpeechParamParser.cpp \
    hardware/audio/common/V3/speech_driver/SpeechMessengerEVDO.cpp \
    hardware/audio/common/V3/aud_drv/AudioMessengerIPI.cpp \
    hardware/audio/common/V3/speech_driver/SpeechDriverOpenDSP.cpp
LOCAL_C_INCLUDES := \
    $(LOCAL_PATH)/hardware/audio/common/include \
    $(LOCAL_PATH)/hardware/audio/mt6797/include \
    $(LOCAL_PATH)/hardware/audio/common/V3/include \
    $(LOCAL_PATH)/external/nvram/libnvram \
    $(LOCAL_PATH)/external/AudioCompensationFilter \
    $(LOCAL_PATH)/external/AudioComponentEngine \
    $(LOCAL_PATH)/external/cvsd_plc_codec \
    $(LOCAL_PATH)/external/msbc_codec \
    $(LOCAL_PATH)/external/audiodcremoveflt \
    $(LOCAL_PATH)/external/audiocustparam \
    $(LOCAL_PATH)/external/AudioSpeechEnhancement/V3/inc \
    $(LOCAL_PATH)/external/AudioParamParser \
    $(LOCAL_PATH)/external/AudioParamParser/include \
    $(LOCAL_PATH)/external/AudioParamParser/include/libxml \
    $(LOCAL_PATH)/external/aurisys \
    $(LOCAL_PATH)/external/blisrc/blisrc32 \
    $(LOCAL_PATH)/external/blisrc/blisrc16 \
    $(LOCAL_PATH)/external/limiter \
    $(LOCAL_PATH)/external/shifter \
    $(LOCAL_PATH)/external/bessound_HD \
    $(LOCAL_PATH)/hardware/connectivity/bluetooth/driver/pure/inc \
    $(LOCAL_PATH)/custom/common/cgen/inc \
    $(LOCAL_PATH)/custom/common/cgen/cfgdefault \
    $(LOCAL_PATH)/custom/common/cgen/cfgfileinc \
    $(LOCAL_PATH)/custom/nb6797_6c_m/cgen/inc \
    $(LOCAL_PATH)/custom/nb6797_6c_m/cgen/cfgdefault \
    $(LOCAL_PATH)/custom/nb6797_6c_m/cgen/cfgfileinc \
    $(LOCAL_PATH)/custom/nb6797_6c_m/hal/audioflinger/audio
LOCAL_C_INCLUDES += $(LOCAL_PATH)/hardware/include/c2k $(LOCAL_PATH)/custom/common/cgen $(LOCAL_PATH)/custom/nb6797_6c_m/cgen $(LOCAL_PATH)/uapi $(LOCAL_PATH)/hardware/ccci/include hardware/libhardware/include hardware/libhardware_legacy/include frameworks/av/include external/tinyxml external/tinyalsa/include external/tinycompress/include $(call include-path-for,audio-utils) $(call include-path-for,audio-effects)
LOCAL_SHARED_LIBRARIES := liblog libmedia libcutils libutils libbinder libhardware_legacy libhardware libdl libpowermanager libaudioutils libtinyalsa libtinycompress libtinyxml
LOCAL_STATIC_LIBRARIES := libmedia_helper libnikel_audio_fft_candidate
# Link-only stock processing dependencies. Keep product/runtime selection unchanged.
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64
LOCAL_LDFLAGS += -laudio_param_parser -lc2kutils -lblisrc -lnvram -lspeech_enh_lib -laudiocustparam -laudiosetting -laudiocompensationfilter -lcvsd_mtk -lmsbc_mtk -laudiocomponentengine -laudiodcrflt -lcustom_nvram -lbluetooth_mtk_pure
include $(BUILD_SHARED_LIBRARY)
endif
