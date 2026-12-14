// SPDX-License-Identifier: Apache-2.0
#define LOG_TAG "NikelHwc"
#include <hardware/hwcomposer.h>
#include <ui/gralloc_extra.h>
#include <dlfcn.h>
#include <errno.h>
#include <log/log.h>
#include <string.h>
#include <atomic>

extern "C" {
hwc_module_t HAL_MODULE_INFO_SYM = {};
}

namespace {
hw_module_t* stock;
hw_module_methods_t methods;
using Prepare = decltype(hwc_composer_device_1_t::prepare);
std::atomic<Prepare> stockPrepare{nullptr};

bool needsClientPreview(const hwc_layer_1_t& layer) {
    if (!layer.handle || (layer.flags & HWC_SKIP_LAYER) ||
        (layer.compositionType != HWC_FRAMEBUFFER && layer.compositionType != HWC_OVERLAY))
        return false;
    // A single flip is a reflection. Both flips together are a rotation.
    const int flips = layer.transform & (HWC_TRANSFORM_FLIP_H | HWC_TRANSFORM_FLIP_V);
    const bool mirrored = flips == HWC_TRANSFORM_FLIP_H || flips == HWC_TRANSFORM_FLIP_V;
    if (!mirrored) {
        // The back sensor uses an unreflected 16:9 stream in Snap video.
        const auto& crop = layer.sourceCropf;
        const float w = crop.right - crop.left;
        const float h = crop.bottom - crop.top;
        if (w <= 0 || h <= 0 || w * 9 != h * 16) return false;
    }
    int format = 0;
    int usage = 0;
    gralloc_extra_ion_sf_info_t info{};
    if (gralloc_extra_query(layer.handle, GRALLOC_EXTRA_GET_FORMAT, &format) ||
        format != HAL_PIXEL_FORMAT_YV12 ||
        gralloc_extra_query(layer.handle, GRALLOC_EXTRA_GET_USAGE, &usage) ||
        (usage & GRALLOC_USAGE_PROTECTED) || !(usage & GRALLOC_USAGE_HW_TEXTURE) ||
        gralloc_extra_query(layer.handle, GRALLOC_EXTRA_GET_IOCTL_ION_SF_INFO, &info))
        return false;
    return (info.status & GRALLOC_EXTRA_MASK_TYPE) == GRALLOC_EXTRA_BIT_TYPE_CAMERA;
}

int prepare(hwc_composer_device_1_t* dev, size_t count, hwc_display_contents_1_t** displays) {
    // MT6797 tears reflected or wide camera YV12 on the built-in panel. Request GLES for
    // this layer alone. HWC2On1 rebuilds composition flags on each validate.
    if (count && displays && displays[HWC_DISPLAY_PRIMARY]) {
        auto* primary = displays[HWC_DISPLAY_PRIMARY];
        for (size_t i = 0; i < primary->numHwLayers; ++i) {
            auto& layer = primary->hwLayers[i];
            if (!needsClientPreview(layer)) continue;
            layer.flags |= HWC_SKIP_LAYER;
            layer.compositionType = HWC_FRAMEBUFFER;
            static std::atomic_flag logged = ATOMIC_FLAG_INIT;
            if (!logged.test_and_set(std::memory_order_relaxed))
                ALOGI("YV12 camera preview goes to GLES, transform=%d", layer.transform);
        }
    }
    return stockPrepare.load()(dev, count, displays);
}

int openDevice(const hw_module_t*, const char* name, hw_device_t** out) {
    if (!name || !out) return -EINVAL;
    int rc = stock->methods->open(stock, name, out);
    if (rc || !*out) return rc ? rc : -ENODEV;
    if (strcmp(name, HWC_HARDWARE_COMPOSER) || (*out)->version != HWC_DEVICE_API_VERSION_1_5)
        return 0;
    auto* dev = reinterpret_cast<hwc_composer_device_1_t*>(*out);
    if (dev->prepare && dev->prepare != prepare) {
        stockPrepare.store(dev->prepare);
        dev->prepare = prepare;
        ALOGI("attached MT6797 HWC 1.5 preview policy");
    }
    return 0;
}

__attribute__((constructor)) void initModule() {
#ifdef __LP64__
    const char* path = "/system/lib64/hw/hwcomposer.mt6797.so";
#else
    const char* path = "/system/lib/hw/hwcomposer.mt6797.so";
#endif
    void* lib = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (lib) stock = static_cast<hw_module_t*>(dlsym(lib, HAL_MODULE_INFO_SYM_AS_STR));
    auto& module = HAL_MODULE_INFO_SYM.common;
    if (!stock || stock == &module || !stock->id || strcmp(stock->id, HWC_HARDWARE_MODULE_ID)
        || !stock->methods || !stock->methods->open) {
        ALOGE("cannot open stock composer %s", path);
        module.id = "unavailable";
        return;
    }
    stock->dso = lib;
    module = *stock;
    methods = *stock->methods;
    methods.open = openDevice;
    module.methods = &methods;
}
}
