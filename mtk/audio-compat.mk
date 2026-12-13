# Keep matching stock parser/settings logic for the validated primary HAL.
# The private parser variant changes only custom XML path literals.
NIKEL_USE_STOCK_AUDIO_SUPPORT_LIBRARIES ?= true
ifeq ($(NIKEL_USE_STOCK_AUDIO_SUPPORT_LIBRARIES),true)
PRODUCT_PACKAGES := $(filter-out libaudio_param_parser libaudiosetting,$(PRODUCT_PACKAGES))
NIKEL_SOURCE_HAL_COPY_DESTINATIONS := $(filter-out \
    system/lib/libaudio_param_parser.so system/lib64/libaudio_param_parser.so \
    system/lib/libaudiosetting.so system/lib64/libaudiosetting.so, \
    $(NIKEL_SOURCE_HAL_COPY_DESTINATIONS))
endif

# ALPS product builds use the phone-validated primary provider. Explicit false
# keeps stock primary audio available for rollback/product comparisons.
NIKEL_BUILD_AUDIO_FROM_SOURCE ?= $(NIKEL_BUILD_ALPS_LIBRARIES)
NIKEL_AUDIO_PRIVATE_TUNING ?= $(NIKEL_BUILD_AUDIO_FROM_SOURCE)
ifeq ($(NIKEL_BUILD_AUDIO_FROM_SOURCE),true)
PRODUCT_PACKAGES += audio.primary.mt6797
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += system/lib/hw/audio.primary.mt6797.so system/lib64/hw/audio.primary.mt6797.so
endif
ifeq ($(NIKEL_AUDIO_PRIVATE_TUNING),true)
ifneq ($(NIKEL_USE_STOCK_AUDIO_SUPPORT_LIBRARIES),true)
$(error NIKEL_AUDIO_PRIVATE_TUNING requires NIKEL_USE_STOCK_AUDIO_SUPPORT_LIBRARIES=true)
endif
PRODUCT_PACKAGES += nikel_audio_parser_private32 nikel_audio_parser_private64
NIKEL_SOURCE_HAL_COPY_DESTINATIONS += system/lib/libaudio_param_parser.so system/lib64/libaudio_param_parser.so
endif
