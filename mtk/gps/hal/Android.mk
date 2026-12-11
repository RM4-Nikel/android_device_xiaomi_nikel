LOCAL_PATH := $(call my-dir)
NIKEL_GPS_PATH := $(LOCAL_PATH)
ifeq ($(NIKEL_BUILD_GPS_CANDIDATE),true)
NIKEL_GPS_MODULE := gps.nikel_candidate
include $(NIKEL_GPS_PATH)/module.mk
endif
ifeq ($(NIKEL_BUILD_GPS_FROM_SOURCE),true)
NIKEL_GPS_MODULE := gps.$(TARGET_BOARD_PLATFORM)
include $(NIKEL_GPS_PATH)/module.mk
endif
