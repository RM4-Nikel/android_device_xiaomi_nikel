# Shared defaults must be visible during product and Android.mk evaluation.
NIKEL_BUILD_SENSORS_FROM_SOURCE ?= true
NIKEL_SENSORS_CUSTOM_KERNEL_BMI_FRAME ?= true

# Validated basic HAL profile, independent of optional camera candidates.
NIKEL_BUILD_LIGHTS_FROM_SOURCE ?= true
NIKEL_BUILD_VIBRATOR_FROM_SOURCE ?= true
NIKEL_BUILD_POWER_FROM_SOURCE ?= true
NIKEL_BUILD_GPS_FROM_SOURCE ?= true
NIKEL_BUILD_CONSUMERIR_FROM_SOURCE ?= true
