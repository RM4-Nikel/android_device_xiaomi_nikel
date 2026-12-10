TARGET_BOARD_PLATFORM := mt6797
# Stock MTK HALs require the xlog entry point in platform liblog.
TARGET_USES_MTK_XLOG := true
TARGET_USES_MTK_AUDIO_COMPAT := true
TARGET_USES_MTK_THERMAL_THROTTLE := true
TARGET_BOOTLOADER_BOARD_NAME := mt6797
TARGET_NO_BOOTLOADER := true

TARGET_ARCH := arm64
TARGET_ARCH_VARIANT := armv8-a
TARGET_CPU_VARIANT := cortex-a53
TARGET_CPU_ABI := arm64-v8a
TARGET_CPU_ABI2 :=

TARGET_2ND_ARCH := arm
TARGET_2ND_ARCH_VARIANT := armv7-a-neon
TARGET_2ND_CPU_VARIANT := cortex-a53
TARGET_2ND_CPU_ABI := armeabi-v7a
TARGET_2ND_CPU_ABI2 := armeabi
TARGET_USES_64_BIT_BINDER := true

# Boot image geometry from the Nikel stock image and scatter file.
BOARD_KERNEL_CMDLINE := bootopt=64S3,32N2,64N2 androidboot.hardware=mt6797
BOARD_KERNEL_BASE := 0x40078000
BOARD_KERNEL_PAGESIZE := 2048
BOARD_MKBOOTIMG_ARGS := --kernel_offset 0x00008000 \
    --ramdisk_offset 0x04f88000 \
    --tags_offset 0x03f88000
# Stock kernel with the reviewed step-counter resume correction.
# Original kernel-stock and source-built kernel remain available for rollback/testing.
TARGET_PREBUILT_KERNEL ?= device/xiaomi/nikel/prebuilt/kernel-stock-step-resume

# Partition sizes from MT6797_Android_scatter.txt.
BOARD_BOOTIMAGE_PARTITION_SIZE := 16777216
BOARD_RECOVERYIMAGE_PARTITION_SIZE := 16777216
BOARD_SYSTEMIMAGE_PARTITION_SIZE := 3221225472
BOARD_CACHEIMAGE_PARTITION_SIZE := 452984832
BOARD_FLASH_BLOCK_SIZE := 131072

BOARD_CACHEIMAGE_FILE_SYSTEM_TYPE := ext4
TARGET_USERIMAGES_USE_EXT4 := true
TARGET_RECOVERY_FSTAB := device/xiaomi/nikel/rootdir/recovery.fstab
BOARD_SEPOLICY_DIRS += device/xiaomi/nikel/sepolicy
BOARD_RIL_CLASS := ../../../device/xiaomi/nikel/ril-cm13

TARGET_SYSTEM_PROP := device/xiaomi/nikel/system.prop

# Bluedroid defaults for Nikel.
BOARD_BLUETOOTH_BDROID_BUILDCFG_INCLUDE_DIR := device/xiaomi/nikel/bluetooth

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

# Optional fallback: the validated default now presents block NV12 through HWC.
TARGET_MTK_AVC_SOFTWARE_RENDERER ?= false

# Keep block NV12 on HWC; stock Mali cannot sample it as a GLES texture.
TARGET_MTK_NV12_HWC_ONLY := true

# Stock decoder thumbnail mode prevents video-cover shutdown stalls.
TARGET_MTK_THUMBNAIL_MODE := true

# Hardware color calibration after overlay composition.
BOARD_HARDWARE_CLASS += device/xiaomi/nikel/cmhw

# Route VibratorService through the ALPS timed-output HAL.
TARGET_USES_VIBRATOR_HAL := true

ifeq ($(NIKEL_BUILD_POWER_FROM_SOURCE),true)
BOARD_SEPOLICY_DIRS += device/xiaomi/nikel/power/sepolicy
endif
