LOCAL_PATH := $(call my-dir)
NIKEL_CAMERA_CANDIDATE_PATH := $(LOCAL_PATH)
ifeq ($(NIKEL_BUILD_CAMERA_BATCH1),true)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libcamdrv_imem.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32
LOCAL_SRC_FILES := imem/imem_drv.cpp imem/hwutils.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/common/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/utils/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion
LOCAL_SHARED_LIBRARIES := liblog libcutils libstdc++ libion
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lm4u -lion_mtk
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lm4u -lion_mtk
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libcam.exif.v3.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32
LOCAL_SRC_FILES := exif-v3/StdExif.cpp exif-v3/DbgInfoContainer.cpp ../exif/src/common/exif_make.cpp ../exif/src/common/exif_hdr.cpp ../exif/src/common/exif_ifdmisc.cpp ../exif/src/common/exif_misc.cpp ../exif/src/common/exif_ifdinit.cpp ../exif/src/common/exif_ifdlist.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/common/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/utils/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libcam.utils.sensorlistener.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32
LOCAL_SRC_FILES := sensorlistener/SensorListener.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/common/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/utils/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libgui libbinder
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libcam.metadata.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32
LOCAL_SRC_FILES := metadata/metadata/Metadata.cpp metadata/metadata/MetadataTagSet.cpp metadata/conversion/MetadataConverter.cpp metadata/conversion/TypeConvert.androidMetadata.cpp metadata/conversion/TypeConvert.mtkMetadata.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/common/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/utils/include /home/ma3axata/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libcamera_metadata
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lcam_utils
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lcam_utils
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
endif
