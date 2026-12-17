# MediaTek HAL selection for the Nikel source kernel
include $(DEVICE_PATH)/mtk/hal-config.mk

# MediaTek HAL modules
ifneq ($(filter true,$(NIKEL_BUILD_GRALLOC_EXTRA_FROM_SOURCE) $(NIKEL_BUILD_ALPS_LIBRARIES)),)
PRODUCT_PACKAGES += libgralloc_extra
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += \
    system/lib/libgralloc_extra.so \
    system/lib64/libgralloc_extra.so
endif

# Consumer IR
ifeq ($(NIKEL_BUILD_ALPS_LIBRARIES),true)
NIKEL_BUILD_CONSUMERIR_FROM_SOURCE ?= true
endif
ifeq ($(NIKEL_BUILD_CONSUMERIR_FROM_SOURCE),true)
PRODUCT_PACKAGES += consumerir.mt6797
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += \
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
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += $(foreach libdir,lib lib64, \
    $(addsuffix .so,$(addprefix system/$(libdir)/,$(NIKEL_ALPS_LIBRARIES))) \
    $(addsuffix .so,$(addprefix system/$(libdir)/hw/,$(NIKEL_ALPS_HAL_MODULES))))
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += \
    system/lib/libmtksqlite3_custom.so \
    system/lib/librrc.so
endif

include $(DEVICE_PATH)/mtk/audio-compat.mk

# The Pie nvram daemon no longer invokes cp and chmod through a shell.
ifeq ($(PLATFORM_SDK_VERSION),28)
PRODUCT_PACKAGES += nikel_nvram_pie
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += system/bin/nvram_daemon
endif

# GPS
ifeq ($(PLATFORM_SDK_VERSION),28)
PRODUCT_PACKAGES += nikel_mnl_pie nikel_agps_pie
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += system/lib/libmnl.so system/bin/mtk_agpsd
endif
NIKEL_BUILD_GPS_FROM_SOURCE ?= $(NIKEL_BUILD_ALPS_LIBRARIES)
ifeq ($(NIKEL_BUILD_GPS_FROM_SOURCE),true)
PRODUCT_PACKAGES += gps.mt6797
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += system/lib/hw/gps.mt6797.so system/lib64/hw/gps.mt6797.so
endif

# Camera sensor controller
NIKEL_BUILD_HALSENSOR_RUNTIME_CANDIDATE ?= $(NIKEL_BUILD_ALPS_LIBRARIES)
ifeq ($(NIKEL_BUILD_HALSENSOR_RUNTIME_CANDIDATE),true)
PRODUCT_PACKAGES += libcam.halsensor nikel_cam_b6meta32_candidate nikel_cam_b6meta64_candidate
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += system/lib/libcam.halsensor.so system/lib64/libcam.halsensor.so
endif

# Lights
ifneq ($(filter true,$(NIKEL_BUILD_LIGHTS_FROM_SOURCE) $(NIKEL_BUILD_ALPS_LIBRARIES)),)
PRODUCT_PACKAGES += lights.mt6797
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += \
    system/lib/hw/lights.mt6797.so \
    system/lib64/hw/lights.mt6797.so
endif

# ALPS vibrator HAL required by the board-selected VibratorService dispatch.
# Product selection precedes BoardConfig parsing; include this unconditionally.
PRODUCT_PACKAGES += vibrator.mt6797

# Sensors
ifeq ($(NIKEL_BUILD_SENSORS_FROM_SOURCE),true)
PRODUCT_PACKAGES += sensors.mt6797
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += system/lib64/hw/sensors.mt6797.so
endif

# Power
PRODUCT_COPY_FILES += $(DEVICE_PATH)/rootdir/init.mt6797.power.rc:root/init.mt6797.power.rc
ifeq ($(NIKEL_BUILD_POWER_FROM_SOURCE),true)
PRODUCT_PACKAGES += power.mt6797
PRODUCT_DEFAULT_PROPERTY_OVERRIDES += ro.nikel.power_hal=1
endif

# EXIF
ifeq ($(NIKEL_BUILD_EXIF_RUNTIME_CANDIDATE),true)
PRODUCT_PACKAGES += libcam.exif
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += system/lib/libcam.exif.so system/lib64/libcam.exif.so
endif

ifeq ($(PLATFORM_SDK_VERSION),28)
PRODUCT_PACKAGES += libnikel_hdr libeffecthal.base libcam.client libcam.utils.sensorlistener libcam_utils libmtk_mmutils libgralloc_extra libion_mtk
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += $(foreach nikel_libdir,lib lib64,$(foreach nikel_lib,libeffecthal.base libcam.client libcam.utils.sensorlistener libcam_utils libmtk_mmutils libgralloc_extra libion_mtk,system/$(nikel_libdir)/$(nikel_lib).so))
endif

# The Pie package scanner removes non-APK directories under /data/app.
ifeq ($(PLATFORM_SDK_VERSION),28)
PRODUCT_PACKAGES += nikel_trustonic_pie
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += system/bin/mcDriverDaemon
endif
