# Pair the stock audio HAL with its matching parameter/configuration libraries.
# Keep the ALPS implementations opt-in until speech/modem interoperability is verified.
NIKEL_USE_STOCK_AUDIO_SUPPORT_LIBRARIES ?= true
ifeq ($(NIKEL_USE_STOCK_AUDIO_SUPPORT_LIBRARIES),true)
PRODUCT_PACKAGES := $(filter-out libaudio_param_parser libaudiosetting,$(PRODUCT_PACKAGES))
PRODUCT_COPY_FILES_OVERRIDES := $(filter-out \
    system/lib/libaudio_param_parser.so system/lib64/libaudio_param_parser.so \
    system/lib/libaudiosetting.so system/lib64/libaudiosetting.so, \
    $(PRODUCT_COPY_FILES_OVERRIDES))
endif
