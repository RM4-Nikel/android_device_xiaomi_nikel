# Device-local compatibility libraries

`libnikel_icu55_compat` forwards the seven ICU55 C converter symbols imported by stock mtk_agpsd to the current real ICU implementation. The signatures, callback structures and enum values are stable in the checked ALPS ICU55 and Pie headers. Converter objects stay opaque and are never mixed between implementations. Conversion failures propagate unchanged. This does not restore an old ICU runtime globally.

Targeted loading uses LineageOS's existing TARGET_LD_SHIM_LIBS support. No platform patch or global LD_PRELOAD is used. Runtime conversion/error tests and agpsd startup are required before acceptance.

`libnikel_audio_compat` supplies only the eight optional legacy VoiceUnlock AudioSystem entrypoints. Pie lacks this MTK AudioFlinger protocol, so creation/start/stop report false and data/configuration/latency requests return -ENOSYS. No output buffer or timestamp is invented. The void release has no resources to free because creation is rejected. VoiceUnlock is not advertised as supported. Normal PCM, routing and speech DSP remain handled by the existing audio HAL. Symbols and signatures were checked against ALPS AudioSystem.h and imports in both primary HAL ABIs. This candidate still requires primary HAL startup and normal audio validation.
