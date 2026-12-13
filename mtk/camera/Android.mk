LOCAL_PATH := $(call my-dir)
NIKEL_CAMERA_ROOT := $(LOCAL_PATH)
include $(NIKEL_CAMERA_ROOT)/hal/Android.mk
include $(NIKEL_CAMERA_ROOT)/metadata-provider/Android.mk
include $(NIKEL_CAMERA_ROOT)/exif/Android.mk
include $(NIKEL_CAMERA_ROOT)/candidates/Android.mk

include $(NIKEL_CAMERA_ROOT)/pie/Android.mk
