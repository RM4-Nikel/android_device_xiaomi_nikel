# Optional contract archive. The linked shared candidate is defined in remaining/modules.mk.
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_REMAINING_PATH)
LOCAL_ADDITIONAL_DEPENDENCIES := $(LOCAL_PATH)/remaining/modules.mk $(LOCAL_PATH)/remaining/compat/camadapter/LegacyPipeline/LegacyPipelineBuilder.h $(LOCAL_PATH)/remaining/compat/camadapter/v1/ICamAdapter.h $(LOCAL_PATH)/remaining/compat/camadapter/Shot/IShot.h
LOCAL_MODULE := nikel.morpho.shots.contract
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_C_INCLUDES_arm := $(LOCAL_PATH)/remaining/uapi/arm
LOCAL_C_INCLUDES_arm64 := $(LOCAL_PATH)/remaining/uapi/arm64
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error -include $(NIKEL_CAMERA_CANDIDATE_PATH)/stock-format/ImageFormat.h
LOCAL_CFLAGS := -DMTK_CAMERA_IP_BASE -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_BASIC_PACKAGE=0 -DMTKCAM_HAVE_MFB_SUPPORT=$(NIKEL_CAMADAPTER_MFLL) -DMTKCAM_HAVE_ZSDMFB_SUPPORT=0 -DMTKCAM_HAVE_MFB_BUILDIN_SUPPORT=0 -DMTK_CAM_HAVE_ZSDHDR_SUPPORT=0 -DMTKCAM_HAVE_CAMERAMOUNT=0 -DMTKCAM_HAVE_RR_PRIORITY=0   -DL1_CACHE_BYTES=32 -DMTKCAM_LOG_LEVEL_DEFAULT=3
LOCAL_SRC_FILES := morpho/shots/MorphoHdrShot.cpp morpho/shots/MorphoHhtShot.cpp
include $(LOCAL_PATH)/morpho/shots/includes.mk
LOCAL_C_INCLUDES := $(NIKEL_MORPHO_SHOT_INCLUDES)
LOCAL_WHOLE_STATIC_LIBRARIES :=
LOCAL_STATIC_LIBRARIES :=
LOCAL_MODULE_TAGS := optional
include $(BUILD_STATIC_LIBRARY)

