LOCAL_PATH := $(call my-dir)
ifneq ($(filter true,$(NIKEL_BUILD_EXIF_CANDIDATE) $(NIKEL_BUILD_EXIF_RUNTIME_CANDIDATE)),)
include $(CLEAR_VARS)
ifeq ($(NIKEL_BUILD_EXIF_RUNTIME_CANDIDATE),true)
LOCAL_MODULE := libcam.exif
else
LOCAL_MODULE := libcam.exif.nikel_candidate
endif
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_LOGENABLE_DEFAULT=1
LOCAL_SRC_FILES := src/camera/CamExif.cpp src/camera/CamExif.Debug.cpp src/camera/DbgInfoContainer.cpp \
    src/common/exif_hdr.cpp src/common/exif_make.cpp src/common/exif_misc.cpp \
    src/common/exif_ifdinit.cpp src/common/exif_ifdlist.cpp src/common/exif_ifdmisc.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/src/common $(LOCAL_PATH)/sdk \
    $(LOCAL_PATH)/sdk/custom/common $(LOCAL_PATH)/sdk/custom/mt6797 \
    device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam \
    device/xiaomi/nikel/mtk/camera/hal/sdk/custom/mt6797 \
    device/xiaomi/nikel/mtk/camera/hal/sdk/hardware \
    device/xiaomi/nikel/mtk/camera/hal/sdk/uapi
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
endif
