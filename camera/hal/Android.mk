LOCAL_PATH := $(call my-dir)
ifeq ($(NIKEL_BUILD_HALSENSOR_CANDIDATE),true)
NIKEL_HALSENSOR_PATH := $(LOCAL_PATH)
include $(CLEAR_VARS)
LOCAL_MODULE := libcam.halsensor.nikel_candidate
LOCAL_MULTILIB := both
LOCAL_CLANG := false
LOCAL_CPPFLAGS := -std=gnu++11 -Wno-error
LOCAL_CFLAGS := -DMTK_CAMERA_IP_BASE -DMTK_SUB_IMGSENSOR -DMTKCAM_HAVE_AEE_FEATURE=0 -DMTKCAM_HAVE_RR_PRIORITY=0 -DMTKCAM_LOGENABLE_DEFAULT=1 -DL1_CACHE_BYTES=32
LOCAL_SRC_FILES := \
    src/HalSensor.control.cpp \
    src/HalSensor.cpp \
    src/HalSensorList.buildStaticInfo.cpp \
    src/HalSensorList.cpp \
    src/HalSensorList.enumList.cpp \
    src/HalSensorList.getInfo.cpp \
    src/HalSensorList.openList.cpp \
    src/hwsync_drv.Thread.cpp \
    src/hwsync_drv.cpp \
    src/hwsync_drv.init.cpp \
    src/imgsensor_drv.cpp \
    src/seninf_drv.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/src $(LOCAL_PATH)/sdk/mtkcam $(LOCAL_PATH)/sdk/mtkcam/common/include $(LOCAL_PATH)/sdk/mtkcam/middleware/common/include $(LOCAL_PATH)/sdk/mtkcam/middleware/v1.4/include $(LOCAL_PATH)/sdk/mtkcam/drv/include/mt6797 $(LOCAL_PATH)/sdk/mtkcam/drv/include/mt6797/acdk $(LOCAL_PATH)/sdk/mtkcam/drv/include/mt6797/drv $(LOCAL_PATH)/sdk/mtkcam/drv/include/mt6797/imageio $(LOCAL_PATH)/sdk/mtkcam/drv/include/mt6797/Sen $(LOCAL_PATH)/sdk/mtkcam/drv/src/isp/mt6797/inc $(LOCAL_PATH)/sdk/custom/mt6797 $(LOCAL_PATH)/sdk/hardware $(LOCAL_PATH)/sdk/uapi
LOCAL_SHARED_LIBRARIES := liblog libcutils libdl libutils libstdc++
# Link against the exact stock metadata, ISP and tuning ABI, without new providers.
LOCAL_LDFLAGS_arm := -Lvendor/xiaomi/nikel/proprietary/lib
LOCAL_LDFLAGS_arm64 := -Lvendor/xiaomi/nikel/proprietary/lib64
LOCAL_LDFLAGS += -lcameracustom -lcam_utils -lcam.metadata -lcamdrv_isp
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
endif
