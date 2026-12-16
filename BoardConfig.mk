# Path
DEVICE_PATH := device/xiaomi/nikel
include $(DEVICE_PATH)/mtk/hal-config.mk

# Platform
TARGET_BOARD_PLATFORM := mt6797
TARGET_BOARD_PLATFORM_GPU := mali-t880mp4
# Stock MTK HALs require the xlog entry point in platform liblog.
TARGET_USES_MTK_XLOG := true
TARGET_USES_MTK_AUDIO_COMPAT := true
TARGET_USES_MTK_THERMAL_THROTTLE := true
TARGET_BOOTLOADER_BOARD_NAME := mt6797
TARGET_NO_BOOTLOADER := true

# Architecture
TARGET_ARCH := arm64
TARGET_ARCH_VARIANT := armv8-a
TARGET_CPU_VARIANT := cortex-a53
TARGET_CPU_ABI := arm64-v8a
TARGET_CPU_ABI2 :=

TARGET_2ND_ARCH := arm
TARGET_2ND_ARCH_VARIANT := armv8-a
TARGET_2ND_CPU_VARIANT := cortex-a53
TARGET_2ND_CPU_ABI := armeabi-v7a
TARGET_2ND_CPU_ABI2 := armeabi
TARGET_USES_64_BIT_BINDER := true

# Boot image geometry from the Nikel stock image and scatter file.
BOARD_KERNEL_CMDLINE := bootopt=64S3,32N2,64N2 androidboot.hardware=mt6797
# Temporary Pie bring-up: collect AVC denials before enforcing on hardware.
ifneq ($(filter userdebug eng,$(TARGET_BUILD_VARIANT)),)
BOARD_KERNEL_CMDLINE += androidboot.selinux=permissive
endif
BOARD_KERNEL_BASE := 0x40078000
BOARD_KERNEL_PAGESIZE := 2048
BOARD_MKBOOTIMG_ARGS := --kernel_offset 0x00008000 \
    --ramdisk_offset 0x04f88000 \
    --tags_offset 0x03f88000
# Kernel
TARGET_KERNEL_SOURCE := kernel/xiaomi/nikel
TARGET_KERNEL_CONFIG := nikel_defconfig
TARGET_KERNEL_ARCH := arm64
BOARD_KERNEL_IMAGE_NAME := Image.gz-dtb
KERNEL_TOOLCHAIN := $(abspath prebuilts/gcc/linux-x86/aarch64/aarch64-linux-android-4.9/bin)
TARGET_KERNEL_CROSS_COMPILE_PREFIX := aarch64-linux-android-

# Partition sizes from MT6797_Android_scatter.txt.
BOARD_BOOTIMAGE_PARTITION_SIZE := 16777216
BOARD_RECOVERYIMAGE_PARTITION_SIZE := 16777216
BOARD_SYSTEMIMAGE_PARTITION_SIZE := 3221225472
BOARD_CACHEIMAGE_PARTITION_SIZE := 452984832
BOARD_FLASH_BLOCK_SIZE := 131072

BOARD_CACHEIMAGE_FILE_SYSTEM_TYPE := ext4
TARGET_USERIMAGES_USE_EXT4 := true
TARGET_RECOVERY_FSTAB := $(DEVICE_PATH)/rootdir/recovery.fstab
BOARD_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy
BOARD_RIL_CLASS := ../../../$(DEVICE_PATH)/mtk/ril

# Keep build-time preoptimization and the compact jemalloc configuration.
WITH_DEXPREOPT := true
WITH_DEXPREOPT_BOOT_IMG_AND_SYSTEM_SERVER_ONLY := false
MALLOC_SVELTE := true

# Static off-mode charger with the Nikel PMIC indicator.
BOARD_HAL_STATIC_LIBRARIES += libhealthd.nikel
BOARD_CHARGER_ENABLE_SUSPEND := true
BACKLIGHT_PATH := /sys/class/leds/lcd-backlight/brightness

TARGET_SYSTEM_PROP := $(DEVICE_PATH)/system.prop

# Bluedroid defaults for Nikel.
BOARD_HAVE_BLUETOOTH := true
BOARD_BLUETOOTH_BDROID_BUILDCFG_INCLUDE_DIR := $(DEVICE_PATH)/bluetooth

# MT6797 connectivity uses the WMT character device for power and mode.
BOARD_WPA_SUPPLICANT_DRIVER := NL80211
BOARD_HOSTAPD_DRIVER := NL80211
WPA_SUPPLICANT_VERSION := VER_0_8_X
WIFI_DRIVER_STATE_CTRL_PARAM := /dev/wmtWifi
WIFI_DRIVER_STATE_ON := 1
WIFI_DRIVER_STATE_OFF := 0
WIFI_DRIVER_FW_PATH_PARAM := /dev/wmtWifi
WIFI_DRIVER_FW_PATH_STA := STA
WIFI_DRIVER_FW_PATH_AP := AP
WIFI_DRIVER_FW_PATH_P2P := P2P

# MT6797 voltage_now is already in millivolts.
TARGET_BATTERY_VOLTAGE_IN_MILLIVOLTS := true

# Software-renderer fallback.
TARGET_MTK_AVC_SOFTWARE_RENDERER ?= false

# Keep block NV12 on HWC; stock Mali cannot sample it as a GLES texture.
TARGET_MTK_NV12_HWC_ONLY := true

# Stock decoder thumbnail mode prevents video-cover shutdown stalls.
TARGET_MTK_THUMBNAIL_MODE := true

# Route VibratorService through the ALPS timed-output HAL.
TARGET_USES_VIBRATOR_HAL := true

ifeq ($(NIKEL_BUILD_POWER_FROM_SOURCE),true)
BOARD_SEPOLICY_DIRS += $(DEVICE_PATH)/mtk/power/sepolicy
endif

# Device HAL declaration for the initial Pie bring-up.
DEVICE_MANIFEST_FILE := $(DEVICE_PATH)/configs/manifest-hidl.xml

# Pie loads the native v2 device when the complete SHIFT stack is selected.
ifeq ($(NIKEL_SHIFT_HWC2),true)
TARGET_USES_HWC2 := true
endif
NUM_FRAMEBUFFER_SURFACE_BUFFERS := 3

# Keep the measured compositor phase and unshifted presentation timestamp.
PRESENT_TIME_OFFSET_FROM_VSYNC_NS := 0
SF_VSYNC_EVENT_PHASE_OFFSET_NS := 10000000

# MTK nl80211 vendor HAL for Pie Wi-Fi HIDL.
BOARD_WLAN_DEVICE := MediaTek

# Use the existing Lineage linker hook for specific legacy consumers only.
TARGET_LD_SHIM_LIBS +=     /system/bin/mtk_agpsd|libnikel_icu55_compat.so     /system/lib/hw/audio.primary.mt6797.so|libnikel_audio_compat.so     /system/lib64/hw/audio.primary.mt6797.so|libnikel_audio_compat.so

TARGET_LD_SHIM_LIBS += /system/lib/libaudio_param_parser.so|libnikel_icu55_compat.so /system/lib64/libaudio_param_parser.so|libnikel_icu55_compat.so

TARGET_LD_SHIM_LIBS += /system/bin/thermal|libnikel_thermal_compat.so

TARGET_LD_SHIM_LIBS += /system/lib64/mtk-rilproxy.so|libutilscallstack.so
TARGET_LD_SHIM_LIBS += /system/lib/libcam.paramsmgr.so|libnikel_camera_flip.so /system/lib64/libcam.paramsmgr.so|libnikel_camera_flip.so
TARGET_LD_SHIM_LIBS += /system/lib/libcam.camadapter.so|libnikel_camera_flip.so /system/lib64/libcam.camadapter.so|libnikel_camera_flip.so

# CCCI and gsm0710muxd start nikel-rild once the modem is ready.
ENABLE_VENDOR_RIL_SERVICE := true
