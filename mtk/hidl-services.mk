# Pie adapters around the preserved Nikel legacy HALs.
# Camera and radio bridges remain separate bring-up tasks.
PRODUCT_PACKAGES += \
    android.hardware.graphics.composer@2.1-impl \
    android.hardware.graphics.composer@2.1-service \
    android.hardware.graphics.allocator@2.0-impl \
    android.hardware.graphics.allocator@2.0-service \
    android.hardware.graphics.mapper@2.0-impl \
    android.hardware.audio@2.0-impl \
    android.hardware.audio.effect@2.0-impl \
    android.hardware.audio@2.0-service \
    android.hardware.light@2.0-impl \
    android.hardware.light@2.0-service \
    android.hardware.vibrator@1.0-impl \
    android.hardware.vibrator@1.0-service \
    android.hardware.power@1.0-impl \
    android.hardware.power@1.0-service \
    android.hardware.ir@1.0-impl \
    android.hardware.ir@1.0-service \
    android.hardware.gnss@1.0-impl \
    android.hardware.gnss@1.0-service

# Standard legacy-module/software fallback services for credential storage.
PRODUCT_PACKAGES += \
    android.hardware.keymaster@3.0-impl \
    android.hardware.keymaster@3.0-service \
    android.hardware.gatekeeper@1.0-impl \
    android.hardware.gatekeeper@1.0-service.nikel

# The source ALPS module supplies Pie API 1.3, including ordered flush metadata.
PRODUCT_PACKAGES += android.hardware.sensors@1.0-impl android.hardware.sensors@1.0-service

PRODUCT_PACKAGES += libnikel_icu55_compat libnikel_audio_compat
PRODUCT_PACKAGES += audio.primary.nikel
PRODUCT_PROPERTY_OVERRIDES += ro.hardware.audio.primary=nikel

# Legacy camera HAL through the standard Pie camera1 provider.
PRODUCT_PACKAGES += camera.nikel
PRODUCT_PROPERTY_OVERRIDES += ro.hardware.camera=nikel
PRODUCT_PACKAGES += android.hardware.camera.provider@2.4-impl android.hardware.camera.provider@2.4-service.nikel

PRODUCT_PACKAGES += android.hardware.biometrics.fingerprint@2.1-service.nikel

PRODUCT_PACKAGES += nikel-rild

PRODUCT_PACKAGES += libnikel_thermal_compat nikel-throttled tc

PRODUCT_COPY_FILES += device/xiaomi/nikel/mtk/compat/mediacodec.policy:$(TARGET_COPY_OUT_VENDOR)/etc/seccomp_policy/mediacodec.policy
PRODUCT_PACKAGES += libnikel_camera_flip
PRODUCT_PACKAGES += libnikel_venc

ifeq ($(NIKEL_SHIFT_HWC2),true)
PRODUCT_PROPERTY_OVERRIDES += ro.hardware.hwcomposer=mt6797
else
# Keep mirrored YV12 camera previews out of legacy overlays.
PRODUCT_PACKAGES += hwcomposer.nikel
PRODUCT_PROPERTY_OVERRIDES += ro.hardware.hwcomposer=nikel
endif

# Micro-USB without a dual_role_usb class needs a fixed device role in Pie.
PRODUCT_PACKAGES += android.hardware.usb@1.0-service.basic

# Legacy ALPS reads the sensor event nodes via the input group.
PRODUCT_COPY_FILES += $(DEVICE_PATH)/mtk/sensors/init.nikel.sensors.rc:$(TARGET_COPY_OUT_VENDOR)/etc/init/init.nikel.sensors.rc
