LOCAL_PATH := $(call my-dir)
NIKEL_PIE_CAMERA_PATH := $(LOCAL_PATH)
NIKEL_PIE_CAMERA_CANDIDATES := $(LOCAL_PATH)/../candidates
ifeq ($(PLATFORM_SDK_VERSION),28)
include $(CLEAR_VARS)
LOCAL_MODULE := libnikel_hdr
LOCAL_SRC_FILES := NikelHdr.cpp
LOCAL_MULTILIB := both
LOCAL_CPPFLAGS := -std=gnu++14 -Wall -Werror -Wno-invalid-source-encoding
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := android.hardware.camera.provider@2.4-service.nikel
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MULTILIB := 32
LOCAL_INIT_RC := android.hardware.camera.provider@2.4-service.nikel.rc
LOCAL_SRC_FILES := Provider.cpp
LOCAL_SHARED_LIBRARIES := libbinder libhidlbase libhidltransport liblog libutils \
    android.hardware.camera.provider@2.4
LOCAL_CFLAGS := -Wall -Werror
include $(BUILD_EXECUTABLE)

include $(CLEAR_VARS)
LOCAL_MODULE := camera.nikel
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := CameraModule.cpp
LOCAL_C_INCLUDES := $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/common/include
LOCAL_HEADER_LIBRARIES := libhardware_headers
LOCAL_SHARED_LIBRARIES := liblog libdl libcamera_metadata
LOCAL_CPPFLAGS := -std=gnu++14 -Wall -Werror
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libcam.utils.sensorlistener
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := SensorListener.cpp
LOCAL_CPPFLAGS := -std=gnu++14 -include $(NIKEL_PIE_CAMERA_CANDIDATES)/stock-format/ImageFormat.h
LOCAL_CFLAGS := -Wall -Werror -DNIKEL_PIE_CAMERA_NATIVE -DUSING_MTK_ION -DMTK_ION_SUPPORT -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DL1_CACHE_BYTES=32 -DMTKCAM_DISABLE_GRALLOC=0
LOCAL_C_INCLUDES := $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/common/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/utils/SensorListener $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/utils/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/middleware/common/include
LOCAL_C_INCLUDES += $(LOCAL_PATH)/include device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam/common/include
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libsensor libbinder
LOCAL_C_INCLUDES += frameworks/native/libs/nativewindow/include frameworks/native/libs/nativebase/include frameworks/native/libs/arect/include
LOCAL_CFLAGS += -fdiagnostics-parseable-fixits -ferror-limit=0
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_PIE_CAMERA_PATH)
LOCAL_MODULE := libcam_utils
LOCAL_MULTILIB := both
LOCAL_CPPFLAGS := -std=gnu++14 -include $(NIKEL_PIE_CAMERA_CANDIDATES)/stock-format/ImageFormat.h
LOCAL_CFLAGS := -Wall -Werror -DNIKEL_PIE_CAMERA_NATIVE -DUSING_MTK_ION -DMTK_ION_SUPPORT -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DL1_CACHE_BYTES=32 -DMTKCAM_DISABLE_GRALLOC=0
LOCAL_SRC_FILES := ../candidates/batch2/utils/utils/Misc.cpp ../candidates/batch2/utils/utils/Format.cpp ../candidates/batch2/utils/utils/Profile.cpp ../candidates/batch2/utils/utils/Property.cpp ../candidates/batch2/utils/utils/Sync.cpp ../candidates/batch2/utils/utils/DebugScanLine.cpp ../candidates/batch2/utils/utils/Time.cpp ../candidates/batch2/utils/utils/ImageBuffer/BaseImageBuffer.cpp ../candidates/batch2/utils/utils/ImageBuffer/BaseImageBufferHeap.cpp ../candidates/batch2/utils/utils/ImageBuffer/ImageBufferAllocator.cpp ../candidates/batch2/utils/utils/ImageBuffer/GrallocImageBufferHeap.cpp ../candidates/batch2/utils/utils/ImageBuffer/GraphicImageBufferHeap.cpp ../candidates/batch2/utils/utils/ImageBuffer/IonImageBufferHeap.cpp ../candidates/batch2/utils/utils/ImageBuffer/ImageBufferHeap.cpp ../candidates/batch2/utils/utils/ImageBuffer/DummyImageBufferHeap.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/ion-mtk/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/ion-compat system/core/libsync hardware/mediatek/mmutils/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/feature/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/common/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/m4u $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/imem $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/utils/SensorListener $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/utils/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/middleware/common/include device/xiaomi/nikel/mtk/camera/exif/sdk device/xiaomi/nikel/mtk/camera/exif/src/common device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/mtk/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/mtk/camera/hal/sdk/hardware device/xiaomi/nikel/mtk/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/common/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/utils/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/middleware/common/include $(NIKEL_PIE_CAMERA_CANDIDATES)/metadata/conversion $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/common/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/utils/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/middleware/common/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/middleware/v1.4/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/ext/include $(NIKEL_PIE_CAMERA_CANDIDATES)/sdk/alps-mtkcam/ext/include/camera hardware/mediatek/gralloc_extra/include system/core/libsync/include frameworks/av/include frameworks/native/include/media/openmax $(LOCAL_PATH)/include $(LOCAL_PATH)/mmutils/include
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libui libsync libhardware libcamera_metadata libcamera_client libion libion_mtk libmtk_mmutils libgralloc_extra libutilscallstack
LOCAL_C_INCLUDES += frameworks/native/libs/nativewindow/include frameworks/native/libs/nativebase/include frameworks/native/libs/arect/include
LOCAL_CFLAGS += -fdiagnostics-parseable-fixits -ferror-limit=0
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_PIE_CAMERA_PATH)
LOCAL_MODULE := libmtk_mmutils
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := mmutils/gralloc/GrallocHelper.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/mmutils/include $(LOCAL_PATH)/include frameworks/native/libs/nativewindow/include
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libui libgralloc_extra
LOCAL_HEADER_LIBRARIES := libnativebase_headers
LOCAL_CFLAGS := -Wall -Werror
LOCAL_C_INCLUDES += frameworks/native/libs/nativewindow/include frameworks/native/libs/nativebase/include frameworks/native/libs/arect/include
LOCAL_CFLAGS += -fdiagnostics-parseable-fixits -ferror-limit=0
include $(BUILD_SHARED_LIBRARY)
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_PIE_CAMERA_PATH)
LOCAL_MODULE := libgralloc_extra
LOCAL_MULTILIB := both
ifeq ($(NIKEL_SHIFT_HWC2),true)
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
LOCAL_MODULE_SUFFIX := .so
LOCAL_SRC_FILES_32 := ../../mali-r20p0/stage/lib/libgralloc_extra.so
LOCAL_SRC_FILES_64 := ../../mali-r20p0/stage/lib64/libgralloc_extra.so
LOCAL_EXPORT_C_INCLUDE_DIRS := $(LOCAL_PATH)/include
LOCAL_STRIP_MODULE := false
include $(BUILD_PREBUILT)
else
LOCAL_SRC_FILES := gralloc-extra/GraphicBufferExtra.cpp gralloc-extra/GraphicBufferExtra_hal.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include frameworks/native/libs/nativewindow/include
LOCAL_EXPORT_C_INCLUDE_DIRS := $(LOCAL_PATH)/include
LOCAL_SHARED_LIBRARIES := libhardware libcutils libutils liblog
LOCAL_HEADER_LIBRARIES := libnativebase_headers
LOCAL_CFLAGS := -Wall -Werror
LOCAL_C_INCLUDES += frameworks/native/libs/nativewindow/include frameworks/native/libs/nativebase/include frameworks/native/libs/arect/include
LOCAL_CFLAGS += -fdiagnostics-parseable-fixits -ferror-limit=0
include $(BUILD_SHARED_LIBRARY)
endif
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_PIE_CAMERA_PATH)
LOCAL_MODULE := libion_mtk
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := ion-mtk/ion.c
LOCAL_C_INCLUDES := $(LOCAL_PATH)/ion-mtk/include $(LOCAL_PATH)/include system/core/libion/include
LOCAL_SHARED_LIBRARIES := libion liblog
LOCAL_HEADER_LIBRARIES := libnativebase_headers
LOCAL_CFLAGS := -Wall -Werror
LOCAL_C_INCLUDES += frameworks/native/libs/nativewindow/include frameworks/native/libs/nativebase/include frameworks/native/libs/arect/include
LOCAL_CFLAGS += -fdiagnostics-parseable-fixits -ferror-limit=0
include $(BUILD_SHARED_LIBRARY)
endif

ifeq ($(PLATFORM_SDK_VERSION),28)
include $(NIKEL_PIE_CAMERA_PATH)/client.mk
include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_PIE_CAMERA_CANDIDATES)
LOCAL_MODULE := libeffecthal.base
LOCAL_MULTILIB := both
LOCAL_CPPFLAGS := -std=gnu++14 -Wno-error -include $(NIKEL_PIE_CAMERA_CANDIDATES)/stock-format/ImageFormat.h
LOCAL_CFLAGS := -DUSING_MTK_ION -DMTKCAM_BASIC_PACKAGE=1 -DMTKCAM_LOGENABLE_DEFAULT=1 -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DPLATFORM_VERSION_MAJOR=6 -DPLATFORM_SDK_VERSION=23 -DL1_CACHE_BYTES=32 -DMTK_CAMERA_IP_BASE -DEFFECTHAL_CFB_SUPPORT=48
LOCAL_SRC_FILES := batch3/effectbase/feature/core/effectHalBase/1.0/BasicParameters.cpp batch3/effectbase/feature/core/effectHalBase/1.0/EffectHalBase.cpp batch3/effectbase/feature/core/effectHalBase/1.0/EffectHalClient.cpp batch3/effectbase/feature/core/effectHalBase/1.0/EffectHalVersion.cpp batch3/effectbase/feature/core/effectHalBase/1.0/EffectRequest.cpp batch3/effectbase/feature/core/effectHalBase/1.0/IEffectFactory.cpp batch3/effectbase/feature/core/effectHalBase/1.0/IEffectHalClient.cpp batch3/effectbase/feature/core/effectHalBase/1.0/IEffectListener.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/sdk/alps-mtkcam/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/m4u $(LOCAL_PATH)/sdk/imem $(LOCAL_PATH)/sdk/utils/SensorListener $(LOCAL_PATH)/sdk/utils/include $(LOCAL_PATH)/sdk/middleware/common/include device/xiaomi/nikel/mtk/camera/exif/sdk device/xiaomi/nikel/mtk/camera/exif/src/common device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam/drv/src/isp/mt6797/inc device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam/common/include device/xiaomi/nikel/mtk/camera/hal/sdk/mtkcam/utils/include device/xiaomi/nikel/mtk/camera/hal/sdk/custom/mt6797 device/xiaomi/nikel/mtk/camera/hal/sdk/hardware device/xiaomi/nikel/mtk/camera/hal/sdk/uapi hardware/mediatek/m4u hardware/mediatek/ion_mtk/include system/core/libion/include system/core/libion/kernel-headers system/media/camera/include frameworks/native/include $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/metadata/conversion $(LOCAL_PATH)/sdk/alps-hardware $(LOCAL_PATH)/sdk/alps-mtkcam $(LOCAL_PATH)/sdk/alps-mtkcam/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/common/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include $(LOCAL_PATH)/sdk/alps-mtkcam/utils/include/mmp $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/alps-mtkcam/middleware/v1.4/include/metadata $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797 $(LOCAL_PATH)/sdk/alps-mtkcam/drv/include/mt6797/drv $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include $(LOCAL_PATH)/sdk/alps-mtkcam/feature/include/effectHalBase/1.0 $(LOCAL_PATH)/sdk/alps-mtkcam/feature/common $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/include/IPv1.1/Hal3 $(LOCAL_PATH)/sdk/alps-mtkcam/aaa/source/IPv1.1/lsc_mgr $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/aaa $(LOCAL_PATH)/sdk/alps-custom/mt6797/hal/inc/isp_tuning $(LOCAL_PATH)/sdk/alps-custom/mt6797/cgen/cfgfileinc $(LOCAL_PATH)/sdk/alps-custom/common/hal/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera/inc $(LOCAL_PATH)/sdk/alps-custom/common/hal/camera_3a/inc hardware/mediatek/gralloc_extra/include hardware/mediatek/mmutils/include
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libbinder libui libcam_utils libnativewindow libdl libgui
LOCAL_C_INCLUDES += frameworks/native/libs/nativewindow/include frameworks/native/libs/nativebase/include frameworks/native/libs/arect/include
LOCAL_CFLAGS += -DNIKEL_PIE_CAMERA_NATIVE
include $(BUILD_SHARED_LIBRARY)
endif
