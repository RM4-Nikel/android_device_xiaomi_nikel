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
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion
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
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion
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
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion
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
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libcamera_metadata
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lcam_utils
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lcam_utils
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
endif

ifeq ($(NIKEL_BUILD_CAMERA_BATCH2),true)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libmtkcamera_client.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTK_ION_SUPPORT -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32 -DMTKCAM_DISABLE_GRALLOC=0
LOCAL_SRC_FILES := batch2/client/ext/MtkCamera.cpp batch2/client/ext/MtkCameraParameters.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/ion-compat system/core/libsync hardware/mediatek/mmutils/include $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/alps-mtkcam/ext/include $(LOCAL_PATH)/sdk/alps-mtkcam/ext/include/camera hardware/mediatek/gralloc_extra/include system/core/libsync/include frameworks/av/include frameworks/native/include/media/openmax
LOCAL_SHARED_LIBRARIES := libcutils libutils liblog libbinder libhardware libui libgui libcamera_metadata libcamera_client
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libcam_utils.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTK_ION_SUPPORT -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32 -DMTKCAM_DISABLE_GRALLOC=0
LOCAL_SRC_FILES := batch2/utils/utils/Misc.cpp batch2/utils/utils/Format.cpp batch2/utils/utils/Profile.cpp batch2/utils/utils/Property.cpp batch2/utils/utils/Sync.cpp batch2/utils/utils/DebugScanLine.cpp batch2/utils/utils/Time.cpp batch2/utils/utils/ImageBuffer/BaseImageBuffer.cpp batch2/utils/utils/ImageBuffer/BaseImageBufferHeap.cpp batch2/utils/utils/ImageBuffer/ImageBufferAllocator.cpp batch2/utils/utils/ImageBuffer/GrallocImageBufferHeap.cpp batch2/utils/utils/ImageBuffer/GraphicImageBufferHeap.cpp batch2/utils/utils/ImageBuffer/IonImageBufferHeap.cpp batch2/utils/utils/ImageBuffer/ImageBufferHeap.cpp batch2/utils/utils/ImageBuffer/DummyImageBufferHeap.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/ion-compat system/core/libsync hardware/mediatek/mmutils/include $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/alps-mtkcam/ext/include $(LOCAL_PATH)/sdk/alps-mtkcam/ext/include/camera hardware/mediatek/gralloc_extra/include system/core/libsync/include frameworks/av/include frameworks/native/include/media/openmax
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libui libsync libstdc++ libhardware libcamera_metadata libcamera_client libion
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lgralloc_extra -lmtkcamera_client -lmtk_mmutils -lion_mtk
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lgralloc_extra -lmtkcamera_client -lmtk_mmutils -lion_mtk
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libcam1_utils.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTK_ION_SUPPORT -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32 -DMTKCAM_DISABLE_GRALLOC=0
LOCAL_SRC_FILES := batch2/cam1utils/middleware/common/v1/common/camutils/ImgBufQueue.cpp batch2/cam1utils/middleware/common/v1/common/camutils/CamFormatTransform.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/ion-compat system/core/libsync hardware/mediatek/mmutils/include $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/alps-mtkcam/ext/include $(LOCAL_PATH)/sdk/alps-mtkcam/ext/include/camera hardware/mediatek/gralloc_extra/include system/core/libsync/include frameworks/av/include frameworks/native/include/media/openmax
LOCAL_SHARED_LIBRARIES := liblog libutils libcamera_client
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lmtkcamera_client -lcam_utils
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lmtkcamera_client -lcam_utils
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libcam.feature_utils.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTK_ION_SUPPORT -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32 -DMTKCAM_DISABLE_GRALLOC=0
LOCAL_SRC_FILES := batch2/featureutils/feature/common/utils/BufAllocUtil.cpp batch2/featureutils/feature/common/utils/MetaConvert.cpp batch2/featureutils/feature/common/utils/ImageBufferUtils.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/ion-compat system/core/libsync hardware/mediatek/mmutils/include $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/alps-mtkcam/ext/include $(LOCAL_PATH)/sdk/alps-mtkcam/ext/include/camera hardware/mediatek/gralloc_extra/include system/core/libsync/include frameworks/av/include frameworks/native/include/media/openmax
LOCAL_SHARED_LIBRARIES := libcutils libstdc++ libutils
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lcam_utils -lcam.metadata
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lcam_utils -lcam.metadata
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
endif

ifeq ($(NIKEL_BUILD_CAMERA_BATCH3),true)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libcam_hwutils.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32 -DMTK_CAMERA_IP_BASE -DEFFECTHAL_CFB_SUPPORT=48
LOCAL_SRC_FILES := batch3/hwutils/middleware/v1.4/hwutils/HwMisc.cpp batch3/hwutils/middleware/v1.4/hwutils/CamManager.cpp batch3/hwutils/middleware/v1.4/hwutils/CameraProfile.cpp batch3/hwutils/middleware/v1.4/hwutils/HwInfoHelper.cpp batch3/hwutils/middleware/v1.4/hwutils/HwTransform.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/alps-mtkcam/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion $(LOCAL_PATH)/sdk/alps-hardware $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/common/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include/mmp $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797/drv $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include/effectHalBase/1.0 $(LOCAL_PATH)/sdk/alps-mtkcam/feature/common $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1/Hal3 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/source/IPv1.1/lsc_mgr $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/aaa $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/isp_tuning $(LOCAL_PATH)/sdk/alps-custom/mt6797/cgen/cfgfileinc $(LOCAL_PATH)/sdk/alps-custom/common/hal/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera_3a/inc hardware/mediatek/gralloc_extra/include hardware/mediatek/mmutils/include
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lcam_mmp -lcam.halsensor
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lcam_mmp -lcam.halsensor
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libcam.hal3a.v3.dng.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32 -DMTK_CAMERA_IP_BASE -DEFFECTHAL_CFB_SUPPORT=48
LOCAL_SRC_FILES := batch3/dng/aaa/source/IPv1.1/dngInfo/dngInfoImp.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/alps-mtkcam/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion $(LOCAL_PATH)/sdk/alps-hardware $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/common/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include/mmp $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797/drv $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include/effectHalBase/1.0 $(LOCAL_PATH)/sdk/alps-mtkcam/feature/common $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1/Hal3 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/source/IPv1.1/lsc_mgr $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/aaa $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/isp_tuning $(LOCAL_PATH)/sdk/alps-custom/mt6797/cgen/cfgfileinc $(LOCAL_PATH)/sdk/alps-custom/common/hal/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera_3a/inc hardware/mediatek/gralloc_extra/include hardware/mediatek/mmutils/include
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lcam.hal3a.v3.nvram -lcam.hal3a.v3.lsctbl -lcam.metadata
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lcam.hal3a.v3.nvram -lcam.hal3a.v3.lsctbl -lcam.metadata
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libeffecthal.base.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32 -DMTK_CAMERA_IP_BASE -DEFFECTHAL_CFB_SUPPORT=48
LOCAL_SRC_FILES := batch3/effectbase/feature/core/effectHalBase/1.0/BasicParameters.cpp batch3/effectbase/feature/core/effectHalBase/1.0/EffectHalBase.cpp batch3/effectbase/feature/core/effectHalBase/1.0/EffectHalClient.cpp batch3/effectbase/feature/core/effectHalBase/1.0/EffectHalVersion.cpp batch3/effectbase/feature/core/effectHalBase/1.0/EffectRequest.cpp batch3/effectbase/feature/core/effectHalBase/1.0/IEffectFactory.cpp batch3/effectbase/feature/core/effectHalBase/1.0/IEffectHalClient.cpp batch3/effectbase/feature/core/effectHalBase/1.0/IEffectListener.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/alps-mtkcam/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion $(LOCAL_PATH)/sdk/alps-hardware $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/common/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include/mmp $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797/drv $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include/effectHalBase/1.0 $(LOCAL_PATH)/sdk/alps-mtkcam/feature/common $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1/Hal3 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/source/IPv1.1/lsc_mgr $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/aaa $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/isp_tuning $(LOCAL_PATH)/sdk/alps-custom/mt6797/cgen/cfgfileinc $(LOCAL_PATH)/sdk/alps-custom/common/hal/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera_3a/inc hardware/mediatek/gralloc_extra/include hardware/mediatek/mmutils/include
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libbinder libui libstdc++ libdl libgui
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lcam_utils
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lcam_utils
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_CAMERA_CANDIDATE_PATH)
LOCAL_MODULE := libfeatureio.featurefactory.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32 -DMTK_CAMERA_IP_BASE -DEFFECTHAL_CFB_SUPPORT=48
LOCAL_SRC_FILES := batch3/factory/feature/core/effectFactory/EffectFactory.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/alps-mtkcam/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/camera/exif/sdk device/xiaomi/nikel/camera/exif/src/common device/xiaomi/nikel/camera/hal/sdk/mtkcam device/xiaomi/nikel/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/camera/hal/sdk/hardware device/xiaomi/nikel/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion $(LOCAL_PATH)/sdk/alps-hardware $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/common/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include/mmp $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797/drv $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include/effectHalBase/1.0 $(LOCAL_PATH)/sdk/alps-mtkcam/feature/common $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1/Hal3 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/source/IPv1.1/lsc_mgr $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/aaa $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/isp_tuning $(LOCAL_PATH)/sdk/alps-custom/mt6797/cgen/cfgfileinc $(LOCAL_PATH)/sdk/alps-custom/common/hal/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera_3a/inc hardware/mediatek/gralloc_extra/include hardware/mediatek/mmutils/include
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libbinder libgui
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib -lcam.metadata -lcam.metadataprovider -leffecthal.jpg -leffecthal.cfb -leffecthal.base
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64 -lcam.metadata -lcam.metadataprovider -leffecthal.jpg -leffecthal.cfb -leffecthal.base
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
endif
