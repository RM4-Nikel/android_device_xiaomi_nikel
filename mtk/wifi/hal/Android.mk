LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := libwifi-hal-mt66xx
LOCAL_PROPRIETARY_MODULE := true
LOCAL_SRC_FILES := wifi_hal.cpp rtt.cpp common.cpp cpp_bindings.cpp \
    gscan.cpp link_layer_stats.cpp wifi_offload.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH) external/libnl/include \
    hardware/libhardware_legacy/include/hardware_legacy \
    external/wpa_supplicant_8/src/drivers
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libnl
LOCAL_CFLAGS := -Wall -Werror -Wno-unused-parameter -Wno-int-to-pointer-cast
include $(BUILD_STATIC_LIBRARY)
