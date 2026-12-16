# Hermes display properties adapted to the selected Nikel graphics stack.
# The SHIFT r20p0 driver reports GLES 3.2. Keep the legacy profile at 3.0.
ifeq ($(NIKEL_SHIFT_HWC2),true)
PRODUCT_PROPERTY_OVERRIDES += ro.opengles.version=196610
else
PRODUCT_PROPERTY_OVERRIDES += ro.opengles.version=196608
endif

# Legacy Mali damage/preservation handling leaves stale UI pixels on Pie.
# Render full HWUI frames while retaining GLES acceleration and HWC.
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += debug.hwui.use_partial_updates=false

# Legacy Mali renders launcher bitmap icons correctly with the HWUI GL pipeline.
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += debug.hwui.renderer=opengl
