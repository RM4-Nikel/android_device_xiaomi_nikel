$(call inherit-product-if-exists, vendor/xiaomi/nikel/nikel-vendor.mk)

# Java heap sizing for Nikel with 3 GiB RAM.
$(call inherit-product, frameworks/native/build/phone-xxhdpi-3072-dalvik-heap.mk)

ifneq ($(filter true,$(NIKEL_BUILD_GRALLOC_EXTRA_FROM_SOURCE) $(NIKEL_BUILD_ALPS_LIBRARIES)),)
PRODUCT_PACKAGES += libgralloc_extra
PRODUCT_COPY_FILES_OVERRIDES += \
    system/lib/libgralloc_extra.so \
    system/lib64/libgralloc_extra.so
endif

# The device-owned IR adapter matches Nikel's stock raw-duration driver.
ifeq ($(NIKEL_BUILD_ALPS_LIBRARIES),true)
NIKEL_BUILD_CONSUMERIR_FROM_SOURCE ?= true
endif
ifeq ($(NIKEL_BUILD_CONSUMERIR_FROM_SOURCE),true)
PRODUCT_PACKAGES += consumerir.mt6797
PRODUCT_COPY_FILES_OVERRIDES += \
    system/lib/hw/consumerir.mt6797.so \
    system/lib64/hw/consumerir.mt6797.so
endif

ifeq ($(NIKEL_BUILD_ALPS_LIBRARIES),true)
NIKEL_ALPS_LIBRARIES := \
    libantradio \
    libaudio_param_parser \
    libaudiosetting \
    libbwc \
    libcam.utils.cpuctrl \
    libcam_mmp \
    libfmcust \
    libion_mtk \
    libm4u \
    libMtkOmxCore \
    libmtk_mmutils \
    libstagefrighthw
NIKEL_ALPS_HAL_MODULES := consumerir.mt6797 memtrack.mt6797

PRODUCT_PACKAGES += $(NIKEL_ALPS_LIBRARIES) $(NIKEL_ALPS_HAL_MODULES) libmtksqlite3_custom librrc
PRODUCT_COPY_FILES_OVERRIDES += $(foreach libdir,lib lib64, \
    $(addsuffix .so,$(addprefix system/$(libdir)/,$(NIKEL_ALPS_LIBRARIES))) \
    $(addsuffix .so,$(addprefix system/$(libdir)/hw/,$(NIKEL_ALPS_HAL_MODULES))))
PRODUCT_COPY_FILES_OVERRIDES += \
    system/lib/libmtksqlite3_custom.so \
    system/lib/librrc.so
endif

include device/xiaomi/nikel/audio-compat.mk

# The source GPS adapter was validated with the stock mnld and at the window.
NIKEL_BUILD_GPS_FROM_SOURCE ?= $(NIKEL_BUILD_ALPS_LIBRARIES)
ifeq ($(NIKEL_BUILD_GPS_FROM_SOURCE),true)
PRODUCT_PACKAGES += gps.mt6797
PRODUCT_COPY_FILES_OVERRIDES += system/lib/hw/gps.mt6797.so system/lib64/hw/gps.mt6797.so
endif

# The source controller passed ordinary Camera tests with stock B6 metadata.
NIKEL_BUILD_HALSENSOR_RUNTIME_CANDIDATE ?= $(NIKEL_BUILD_ALPS_LIBRARIES)
ifeq ($(NIKEL_BUILD_HALSENSOR_RUNTIME_CANDIDATE),true)
PRODUCT_PACKAGES += libcam.halsensor nikel_cam_b6meta32_candidate nikel_cam_b6meta64_candidate
PRODUCT_COPY_FILES_OVERRIDES += system/lib/libcam.halsensor.so system/lib64/libcam.halsensor.so
endif

ifneq ($(wildcard vendor/xiaomi/nikel/nikel-vendor.mk),)
PRODUCT_PACKAGES += libcurl libtinyxml
PRODUCT_PACKAGES += libtinycompress librilutils libtinyalsa
PRODUCT_PACKAGES += \
    libandroid \
    libinput \
    libjpeg \
    libpowermanager \
    libsqlite
PRODUCT_PACKAGES += \
    libgatekeeper \
    libjnigraphics \
    libkeymaster1 \
    libkeymaster_messages \
    libkeystore_binder \
    libsoftkeymaster \
    libsoftkeymasterdevice
endif

# Display and boot animation.
PRODUCT_AAPT_CONFIG := normal
PRODUCT_AAPT_PREF_CONFIG := xxhdpi
TARGET_SCREEN_HEIGHT := 1920
TARGET_SCREEN_WIDTH := 1080
DEVICE_PACKAGE_OVERLAYS += device/xiaomi/nikel/overlay

# Feature declarations shared by the Nikel stock ROM and CM13.
NIKEL_FEATURE_XML := \
    android.hardware.bluetooth.xml \
    android.hardware.bluetooth_le.xml \
    android.hardware.camera.xml \
    android.hardware.camera.flash-autofocus.xml \
    android.hardware.camera.front.xml \
    android.hardware.consumerir.xml \
    android.hardware.fingerprint.xml \
    android.hardware.location.gps.xml \
    android.hardware.sensor.accelerometer.xml \
    android.hardware.sensor.compass.xml \
    android.hardware.sensor.gyroscope.xml \
    android.hardware.sensor.light.xml \
    android.hardware.sensor.proximity.xml \
    android.hardware.telephony.gsm.xml \
    android.hardware.touchscreen.multitouch.jazzhand.xml \
    android.hardware.usb.accessory.xml \
    android.hardware.usb.host.xml \
    android.hardware.wifi.xml \
    android.hardware.wifi.direct.xml \
    handheld_core_hardware.xml

PRODUCT_COPY_FILES += $(foreach file,$(NIKEL_FEATURE_XML),\
    frameworks/native/data/etc/$(file):system/etc/permissions/$(file))

# MTK keypad and wired headset buttons.
PRODUCT_COPY_FILES += \
    device/xiaomi/nikel/keylayout/mtk-kpd.kl:system/usr/keylayout/mtk-kpd.kl \
    device/xiaomi/nikel/keylayout/ACCDET.kl:system/usr/keylayout/ACCDET.kl

# MediaTek audio policy and device routing.
PRODUCT_COPY_FILES += \
    device/xiaomi/nikel/audio/audio_policy.conf:system/etc/audio_policy.conf \
    device/xiaomi/nikel/audio/audio_device.xml:system/etc/audio_device.xml

# Stagefright codec lists and the MediaTek OMX registry.
NIKEL_MEDIA_CONFIGS := \
    media_codecs.xml \
    media_codecs_performance.xml \
    media_codecs_mediatek_audio.xml \
    media_codecs_mediatek_video.xml \
    media_codecs_google_audio.xml \
    media_codecs_google_video_le.xml \
    mtk_omx_core.cfg

PRODUCT_COPY_FILES += $(foreach file,$(NIKEL_MEDIA_CONFIGS),\
    device/xiaomi/nikel/configs/$(file):system/etc/$(file))

# Wi-Fi supplicant configs for the MediaTek connectivity driver.
PRODUCT_PACKAGES += hostapd wpa_supplicant
PRODUCT_PACKAGES += FMRadio
PRODUCT_COPY_FILES += \
    device/xiaomi/nikel/wifi/wpa_supplicant.conf:system/etc/wifi/wpa_supplicant.conf \
    device/xiaomi/nikel/wifi/wpa_supplicant_overlay.conf:system/etc/wifi/wpa_supplicant_overlay.conf \
    device/xiaomi/nikel/wifi/p2p_supplicant_overlay.conf:system/etc/wifi/p2p_supplicant_overlay.conf

# SUPL profiles consumed by the MediaTek A-GPS stack.
PRODUCT_COPY_FILES += \
    device/xiaomi/nikel/gps/agps_profiles_conf2.xml:system/etc/agps_profiles_conf2.xml

# Recording profiles for the camera HAL IDs 0 and 1.
PRODUCT_COPY_FILES += \
    device/xiaomi/nikel/configs/media_profiles.xml:system/etc/media_profiles.xml

# Stock MediaTek thermal policy.
PRODUCT_COPY_FILES += \
    device/xiaomi/nikel/configs/thermal.conf:system/etc/.tp/thermal.conf

# Android 6 init and ueventd load these files by ro.hardware.
PRODUCT_COPY_FILES += \
    device/xiaomi/nikel/rootdir/fstab.mt6797:root/fstab.mt6797 \
    device/xiaomi/nikel/rootdir/init.mt6797.rc:root/init.mt6797.rc \
    device/xiaomi/nikel/rootdir/init.mt6797.usb.rc:root/init.mt6797.usb.rc \
    device/xiaomi/nikel/rootdir/init.mt6797.services.rc:root/init.mt6797.services.rc \
    device/xiaomi/nikel/rootdir/init.mt6797.modem.rc:root/init.mt6797.modem.rc \
    device/xiaomi/nikel/rootdir/init.mt6797.fingerprint.rc:root/init.mt6797.fingerprint.rc \
    device/xiaomi/nikel/rootdir/ueventd.mt6797.rc:root/ueventd.mt6797.rc

PRODUCT_PACKAGES += libjni_livedisplay_nikel

PRODUCT_COPY_FILES += device/xiaomi/nikel/rootdir/init.mt6797.sensors.rc:root/init.mt6797.sensors.rc

# Multimedia audio over the CM13 Bluetooth A2DP stack.
PRODUCT_PACKAGES += audio.a2dp.default

PRODUCT_COPY_FILES += device/xiaomi/nikel/rootdir/init.mt6797.charger.rc:root/init.mt6797.charger.rc

# Ramdisk entrypoints use explicit enforcing init domains (the healthd model).
PRODUCT_COPY_FILES += \
    vendor/xiaomi/nikel/proprietary/bin/kpoc_charger:root/sbin/kpoc_charger \
    vendor/xiaomi/nikel/proprietary/bin/fuelgauged:root/sbin/fuelgauged

# ALPS lights can be tested independently of the other source replacements.
ifneq ($(filter true,$(NIKEL_BUILD_LIGHTS_FROM_SOURCE) $(NIKEL_BUILD_ALPS_LIBRARIES)),)
PRODUCT_PACKAGES += lights.mt6797
PRODUCT_COPY_FILES_OVERRIDES += \
    system/lib/hw/lights.mt6797.so \
    system/lib64/hw/lights.mt6797.so
endif

# ALPS vibrator HAL required by the board-selected VibratorService dispatch.
# Product selection precedes BoardConfig parsing; include this unconditionally.
PRODUCT_PACKAGES += vibrator.mt6797

# Experimental generic MTK sensors; opt in separately from other ALPS modules.
ifeq ($(NIKEL_BUILD_SENSORS_FROM_SOURCE),true)
PRODUCT_PACKAGES += sensors.mt6797
PRODUCT_COPY_FILES_OVERRIDES += system/lib64/hw/sensors.mt6797.so
endif

# Opt-in ALPS power adapter; keep the working AOSP fallback packaged.
PRODUCT_COPY_FILES += device/xiaomi/nikel/rootdir/init.mt6797.power.rc:root/init.mt6797.power.rc
ifeq ($(NIKEL_BUILD_POWER_FROM_SOURCE),true)
PRODUCT_PACKAGES += power.mt6797
PRODUCT_DEFAULT_PROPERTY_OVERRIDES += ro.nikel.power_hal=1
endif

# Controlled EXIF phone test; default products retain the stock serializer.
ifeq ($(NIKEL_BUILD_EXIF_RUNTIME_CANDIDATE),true)
PRODUCT_PACKAGES += libcam.exif
PRODUCT_COPY_FILES_OVERRIDES += system/lib/libcam.exif.so system/lib64/libcam.exif.so
endif
