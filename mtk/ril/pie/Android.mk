LOCAL_PATH := $(call my-dir)
NIKEL_RIL_PIE_PATH := $(LOCAL_PATH)
ifeq ($(PLATFORM_SDK_VERSION),28)
include $(CLEAR_VARS)
LOCAL_MODULE := nikel-rild-prop-md1
LOCAL_MODULE_CLASS := STATIC_LIBRARIES
LOCAL_MODULE_SUFFIX := .a
LOCAL_UNINSTALLABLE_MODULE := true
LOCAL_MULTILIB := 64
LOCAL_SRC_FILES := ../../../../../../vendor/xiaomi/nikel/proprietary/ril/rild-prop-md1.a
include $(BUILD_PREBUILT)

include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_RIL_PIE_PATH)
LOCAL_MODULE := nikel-librilmtk
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
LOCAL_MODULE_SUFFIX := .so
LOCAL_MODULE_STEM := librilmtk.so
LOCAL_UNINSTALLABLE_MODULE := true
LOCAL_MULTILIB := 64
LOCAL_SRC_FILES := ../../../../../../vendor/xiaomi/nikel/proprietary/lib64/librilmtk.so
include $(BUILD_PREBUILT)

include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_RIL_PIE_PATH)
LOCAL_MODULE := nikel-mtk-ril
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
LOCAL_MODULE_SUFFIX := .so
LOCAL_MODULE_STEM := mtk-ril.so
LOCAL_UNINSTALLABLE_MODULE := true
LOCAL_MULTILIB := 64
LOCAL_SRC_FILES := ../../../../../../vendor/xiaomi/nikel/proprietary/lib64/mtk-ril.so
include $(BUILD_PREBUILT)

include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_RIL_PIE_PATH)
LOCAL_MODULE := libnikel_ril_hidl
LOCAL_MULTILIB := 64
LOCAL_SRC_FILES := libril/ril.cpp libril/ril_event.cpp libril/RilSapSocket.cpp libril/ril_service.cpp libril/sap_service.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include $(LOCAL_PATH)/include/telephony $(LOCAL_PATH)/libril hardware/ril/include external/nanopb-c
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libhardware_legacy libbinder nikel-librilmtk nikel-mtk-ril librilutils libnetutils libhidlbase libhidltransport libhwbinder android.hardware.radio@1.0 android.hardware.radio.deprecated@1.0
LOCAL_STATIC_LIBRARIES := libprotobuf-c-nano-enable_malloc
LOCAL_CFLAGS := -DANDROID_SIM_COUNT_2 -DANDROID_MULTI_SIM -DMTK_HARDWARE -Wno-unused-parameter
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_PATH := $(NIKEL_RIL_PIE_PATH)
LOCAL_MODULE := nikel-rild
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MULTILIB := 64
LOCAL_SRC_FILES := rild/rild.c
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include $(LOCAL_PATH)/include/telephony hardware/ril/include
LOCAL_SHARED_LIBRARIES := libcutils libdl liblog libnikel_ril_hidl
LOCAL_STATIC_LIBRARIES := nikel-rild-prop-md1
LOCAL_WHOLE_STATIC_LIBRARIES := librilutils_static
LOCAL_CFLAGS := -DRIL_SHLIB -DANDROID_MULTI_SIM -DANDROID_SIM_COUNT_2 -DMTK_HARDWARE -Wno-unused-parameter
include $(BUILD_EXECUTABLE)
endif
