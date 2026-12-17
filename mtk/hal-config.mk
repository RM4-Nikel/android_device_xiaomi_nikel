# Shared defaults must be visible during product and Android.mk evaluation.
NIKEL_BUILD_SENSORS_FROM_SOURCE ?= true
NIKEL_SENSORS_CUSTOM_KERNEL_BMI_FRAME ?= true

# Validated basic HAL profile, independent of optional camera candidates.
NIKEL_BUILD_LIGHTS_FROM_SOURCE ?= true
NIKEL_BUILD_VIBRATOR_FROM_SOURCE ?= true
NIKEL_BUILD_POWER_FROM_SOURCE ?= true
NIKEL_BUILD_GPS_FROM_SOURCE ?= true
NIKEL_BUILD_CONSUMERIR_FROM_SOURCE ?= true

# Local SHIFT binaries are optional. Set false to build the original stack.
NIKEL_SHIFT_HWC2 ?= $(if $(wildcard device/xiaomi/nikel/mtk/mali-r20p0/stage/lib64/libdisp_nkl.so),true,false)

# Pie uses the stock primary HAL but still needs the private parser paths.
ifeq ($(PLATFORM_SDK_VERSION),28)
NIKEL_AUDIO_PRIVATE_TUNING ?= true
endif
