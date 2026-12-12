LOCAL_PATH := $(call my-dir)

# CM13's all-makefiles-under only scans one directory level.
include $(call all-makefiles-under,$(LOCAL_PATH))
