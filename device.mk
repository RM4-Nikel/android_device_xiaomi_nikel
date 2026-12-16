# Path
DEVICE_PATH := device/xiaomi/nikel

# Vendor
# Vendor copies are included after the local HAL selection below. Their
# replacement destinations are consumed here, without a platform build extension.

# Conservative Pie heap baseline for the 3 GiB Nikel; preserve memory headroom.
$(call inherit-product, frameworks/native/build/phone-xhdpi-2048-dalvik-heap.mk)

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

# Stock Mali/gralloc load libion dynamically; include it in user builds.
PRODUCT_PACKAGES += libion

# Display and boot animation.
PRODUCT_AAPT_CONFIG := normal
PRODUCT_AAPT_PREF_CONFIG := xxhdpi
TARGET_SCREEN_HEIGHT := 1920
TARGET_SCREEN_WIDTH := 1080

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
    $(DEVICE_PATH)/keylayout/mtk-kpd.kl:system/usr/keylayout/mtk-kpd.kl \
    $(DEVICE_PATH)/keylayout/ACCDET.kl:system/usr/keylayout/ACCDET.kl

# MediaTek audio policy and device routing.
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/mtk/audio/audio_policy.conf:system/etc/audio_policy.conf \
    $(DEVICE_PATH)/mtk/audio/audio_device.xml:system/etc/audio_device.xml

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
    $(DEVICE_PATH)/configs/$(file):system/etc/$(file))

# Wi-Fi supplicant configs for the MediaTek connectivity driver.
PRODUCT_PACKAGES += hostapd wpa_supplicant
PRODUCT_PACKAGES += FMRadio
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/wifi/wpa_supplicant.conf:system/etc/wifi/wpa_supplicant.conf \
    $(DEVICE_PATH)/wifi/wpa_supplicant_overlay.conf:system/etc/wifi/wpa_supplicant_overlay.conf \
    $(DEVICE_PATH)/wifi/p2p_supplicant_overlay.conf:system/etc/wifi/p2p_supplicant_overlay.conf

# GlobalSign Root CA for the SUPL chain used by the legacy MTK client.
PRODUCT_COPY_FILES += \
    system/ca-certificates/files/b0f3e76e.0:system/etc/security/cacerts_supl/b0f3e76e.0

# SUPL profiles consumed by the MediaTek A-GPS stack.
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/mtk/gps/agps_profiles_conf2.xml:system/etc/agps_profiles_conf2.xml

# Snap overrides Camera2 and uses HAL1 for both Nikel sensors.
PRODUCT_PACKAGES += Snap

# Recording profiles for the camera HAL IDs 0 and 1.
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/configs/media_profiles.xml:system/etc/media_profiles.xml

# Stock MediaTek thermal policy.
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/configs/thermal.conf:system/etc/.tp/thermal.conf

# Android 6 init and ueventd load these files by ro.hardware.
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/rootdir/fstab.mt6797:root/fstab.mt6797 \
    $(DEVICE_PATH)/rootdir/init.mt6797.rc:root/init.mt6797.rc \
    $(DEVICE_PATH)/rootdir/init.mt6797.usb.rc:root/init.mt6797.usb.rc \
    $(DEVICE_PATH)/rootdir/init.mt6797.services.rc:root/init.mt6797.services.rc \
    $(DEVICE_PATH)/rootdir/init.mt6797.modem.rc:root/init.mt6797.modem.rc \
    $(DEVICE_PATH)/rootdir/init.mt6797.trustonic.rc:root/init.mt6797.trustonic.rc \
    $(DEVICE_PATH)/rootdir/init.mt6797.fingerprint.rc:root/init.mt6797.fingerprint.rc \
    $(DEVICE_PATH)/rootdir/ueventd.mt6797.rc:root/ueventd.mt6797.rc

PRODUCT_PACKAGES += vendor.lineage.livedisplay@2.0-service.nikel

PRODUCT_COPY_FILES += $(DEVICE_PATH)/rootdir/init.mt6797.sensors.rc:root/init.mt6797.sensors.rc

# Multimedia audio over the CM13 Bluetooth A2DP stack.
PRODUCT_PACKAGES += audio.a2dp.default

PRODUCT_COPY_FILES += $(DEVICE_PATH)/rootdir/init.mt6797.charger.rc:root/init.mt6797.charger.rc

# Static Pie charging UI and the MTK battery gauge.
PRODUCT_PACKAGES += charger charger_res_images
PRODUCT_COPY_FILES += \
    vendor/xiaomi/nikel/proprietary/bin/fuelgauged:root/sbin/fuelgauged


# MediaTek modules
include $(DEVICE_PATH)/mtk/product.mk

# Binderized HAL adapters for Pie.
$(call inherit-product, $(DEVICE_PATH)/mtk/hidl-services.mk)

# Authenticated early USB access for Pie bring-up; user builds keep their default.
ifneq ($(filter userdebug eng,$(TARGET_BUILD_VARIANT)),)
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += persist.sys.usb.config=adb
endif

# Avoid Mali-T880 GPU page faults in WebView without disabling HWUI.
ifneq ($(filter userdebug eng,$(TARGET_BUILD_VARIANT)),)
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/configs/nikel-webview-command-line:system/etc/nikel-webview-command-line \
    $(DEVICE_PATH)/rootdir/nikel-webview.rc:system/etc/init/nikel-webview.rc
endif

# MTK 3.18 FunctionFS exposes sync read/write only; use adbd's standard fallback.
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += sys.usb.ffs.aio_compat=true

# Legacy Mali damage/preservation handling leaves stale UI pixels on Pie.
# Render full HWUI frames while retaining GLES acceleration and HWC.
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += debug.hwui.use_partial_updates=false

# Legacy Mali renders launcher bitmap icons correctly with the HWUI GL pipeline.
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += debug.hwui.renderer=opengl

# Pie HCI bridge for the legacy ARM32 MTK Bluetooth vendor interface.
PRODUCT_PACKAGES += android.hardware.bluetooth@1.0-service.nikel
PRODUCT_PACKAGES += android.hardware.bluetooth@1.0-impl.nikel

# Pie Wi-Fi HAL and HIDL supplicant; driver/firmware remain Nikel-specific.
PRODUCT_PACKAGES += android.hardware.wifi@1.0-service
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/wifi/wpa_supplicant.conf:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/wpa_supplicant.conf \
    $(DEVICE_PATH)/wifi/wpa_supplicant_overlay.conf:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/wpa_supplicant_overlay.conf \
    $(DEVICE_PATH)/wifi/p2p_supplicant_overlay.conf:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/p2p_supplicant_overlay.conf \
    $(DEVICE_PATH)/mtk/wifi/init.wifi.nikel.rc:$(TARGET_COPY_OUT_VENDOR)/etc/init/init.wifi.nikel.rc

# Include directly so stock copy rules and HAL selection belong to this product
# node. Filtering inherited product markers would not remove child copy rules.
-include vendor/xiaomi/nikel/nikel-vendor.mk
PRODUCT_COPY_FILES := $(foreach cf,$(PRODUCT_COPY_FILES),$(if $(filter $(NIKEL_SOURCE_HAL_COPY_DESTINATIONS),$(word 2,$(subst :, ,$(cf)))),,$(cf)))
NIKEL_SOURCE_HAL_COPY_DESTINATIONS :=

ifeq ($(NIKEL_SHIFT_HWC2),true)
include $(DEVICE_PATH)/mtk/mali-r20p0/product.mk
endif
