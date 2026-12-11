# MTK GPS HAL reference

Imported from almondnguyen/android_device_samsung_grandppltedx,
commit d2e39584d1ddec2190266752b49dd3ab36e362cb, mtk/gps/gps_hal/.
https://github.com/almondnguyen/android_device_samsung_grandppltedx/tree/d2e39584d1ddec2190266752b49dd3ab36e362cb/mtk/gps/gps_hal

This is a newer MTK reference, not the incompatible local ALPS GPS provider.
Copyright/license headers are retained. UPSTREAM-SHA256.json records pristine
imported bytes before adaptations; Android.mk.upstream is the original recipe.
Stock protocol evidence is in stock-protocol.json. The current code must use
CM13 hardware/gps.h and the Nikel legacy wire format; importing newer platform
headers to make a build pass is not supported.
