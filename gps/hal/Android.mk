LOCAL_PATH := $(call my-dir)
ifeq ($(NIKEL_BUILD_GPS_CANDIDATE),true)
include $(CLEAR_VARS)
# Deliberately distinct basename: this cannot shadow working gps.mt6797.so.
LOCAL_MODULE := gps.nikel_candidate
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := src/data_coder.c src/mtk_lbs_utility.c \
    src/hal2mnl_interface.c src/nikel_mnl_decode.c src/nikel_gps_adapter.c \
    src/agpsinf.c src/gpshal.c src/gpshal_worker.c src/gpsinf.c
LOCAL_C_INCLUDES := $(LOCAL_PATH)/inc
LOCAL_CFLAGS := -std=gnu99 -Wall -Wextra -Wno-unused-parameter -Wno-unused-function
LOCAL_SHARED_LIBRARIES := liblog libcutils libhardware
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
endif
