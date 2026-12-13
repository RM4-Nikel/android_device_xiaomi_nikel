# Device-local compatibility libraries

`libnikel_icu55_compat` forwards the seven ICU55 C converter symbols imported by stock mtk_agpsd to the current real ICU implementation. The signatures, callback structures and enum values are stable in the checked ALPS ICU55 and Pie headers. Converter objects stay opaque and are never mixed between implementations. Conversion failures propagate unchanged. This does not restore an old ICU runtime globally.

Targeted loading uses LineageOS's existing TARGET_LD_SHIM_LIBS support. No platform patch or global LD_PRELOAD is used. Runtime conversion/error tests and agpsd startup are required before acceptance.
