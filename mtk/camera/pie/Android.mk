LOCAL_PATH := $(call my-dir)
NIKEL_PIE_CAMERA_PATH := $(LOCAL_PATH)
NIKEL_PIE_CAMERA_CANDIDATES := $(LOCAL_PATH)/../candidates
ifeq ($(PLATFORM_SDK_VERSION),28)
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
LOCAL_SRC_FILES := gralloc-extra/GraphicBufferExtra.cpp gralloc-extra/GraphicBufferExtra_hal.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include frameworks/native/libs/nativewindow/include
LOCAL_EXPORT_C_INCLUDE_DIRS := $(LOCAL_PATH)/include
LOCAL_SHARED_LIBRARIES := libhardware libcutils libutils liblog
LOCAL_HEADER_LIBRARIES := libnativebase_headers
LOCAL_CFLAGS := -Wall -Werror
LOCAL_C_INCLUDES += frameworks/native/libs/nativewindow/include frameworks/native/libs/nativebase/include frameworks/native/libs/arect/include
LOCAL_CFLAGS += -fdiagnostics-parseable-fixits -ferror-limit=0
include $(BUILD_SHARED_LIBRARY)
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
endif
