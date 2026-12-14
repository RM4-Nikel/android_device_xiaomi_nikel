# Give Nikel resources priority over common Lineage overlays.
DEVICE_PACKAGE_OVERLAYS += device/xiaomi/nikel/overlay device/xiaomi/nikel/overlay-lineage

# Inherit platform configuration.
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)
$(call inherit-product, vendor/lineage/config/common_full_phone.mk)

# Device configuration.
$(call inherit-product, device/xiaomi/nikel/device.mk)

PRODUCT_DEVICE := nikel
PRODUCT_NAME := lineage_nikel
PRODUCT_BRAND := Xiaomi
PRODUCT_MODEL := Redmi Note 4
PRODUCT_MANUFACTURER := Xiaomi
