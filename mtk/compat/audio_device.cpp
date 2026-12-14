// SPDX-License-Identifier: Apache-2.0
#include <hardware/audio.h>
#include <dlfcn.h>
#include <cerrno>
#include <cstring>
#include <new>

namespace {
using Device = audio_hw_device_t;
struct Bridge {
    Device pie;
    Device callbacks;
    Device* legacy;
};

// Keep the legacy object's private data at its original address. Only the
// dispatch table copy has the extra Pie get_microphones slot.
template<class T, T member> struct Forward;
template<class R, class D, class... Args, R (*Device::*member)(D*, Args...)>
struct Forward<R (*Device::*)(D*, Args...), member> {
    static R call(D* dev, Args... args) {
        auto* b = reinterpret_cast<const Bridge*>(dev);
        return (b->callbacks.*member)(b->legacy, args...);
    }
};

int closeDevice(hw_device_t* dev) {
    auto* b = reinterpret_cast<Bridge*>(dev);
    int rc = b->legacy->common.close(&b->legacy->common);
    delete b;
    return rc;
}

int openDevice(const hw_module_t*, const char* name, hw_device_t** out) {
#ifdef __LP64__
    static void* lib = dlopen("/system/lib64/hw/audio.primary.mt6797.so", RTLD_NOW);
#else
    static void* lib = dlopen("/system/lib/hw/audio.primary.mt6797.so", RTLD_NOW);
#endif
    if (!lib) return -ENOENT;
    auto* mod = static_cast<hw_module_t*>(dlsym(lib, HAL_MODULE_INFO_SYM_AS_STR));
    if (!mod || !mod->methods || !mod->methods->open) return -ENODEV;
    auto* b = new (std::nothrow) Bridge{};
    if (!b) return -ENOMEM;
    hw_device_t* original = nullptr;
    int rc = mod->methods->open(mod, name, &original);
    if (rc || !original) {
        delete b;
        return rc ? rc : -ENODEV;
    }
    b->legacy = reinterpret_cast<Device*>(original);
    constexpr size_t prefix = offsetof(Device, get_microphones);
    constexpr size_t tail = offsetof(Device, dump);
    static_assert(tail == prefix + sizeof(void*), "unexpected Pie layout");
    memcpy(&b->callbacks, original, prefix);
    memcpy(&b->callbacks.dump, reinterpret_cast<const char*>(original) + prefix,
           sizeof(Device) - tail);
    b->pie.common = *original;
    b->pie.common.close = closeDevice;
#define BIND(field) if (b->callbacks.field) b->pie.field = Forward<decltype(&Device::field), &Device::field>::call
    BIND(get_supported_devices);
    BIND(init_check);
    BIND(set_voice_volume);
    BIND(set_master_volume);
    BIND(get_master_volume);
    BIND(set_mode);
    BIND(set_mic_mute);
    BIND(get_mic_mute);
    BIND(set_parameters);
    BIND(get_parameters);
    BIND(get_input_buffer_size);
    BIND(open_output_stream);
    BIND(close_output_stream);
    BIND(open_input_stream);
    BIND(close_input_stream);
    BIND(dump);
    BIND(set_master_mute);
    BIND(get_master_mute);
    BIND(create_audio_patch);
    BIND(release_audio_patch);
    BIND(get_audio_port);
    BIND(set_audio_port_config);
#undef BIND
    *out = &b->pie.common;
    return 0;
}
hw_module_methods_t methods = { .open = openDevice };
}
extern "C" {
audio_module HAL_MODULE_INFO_SYM = {
    .common = {
        .tag = HARDWARE_MODULE_TAG,
        .module_api_version = AUDIO_MODULE_API_VERSION_0_1,
        .hal_api_version = HARDWARE_HAL_API_VERSION,
        .id = AUDIO_HARDWARE_MODULE_ID,
        .name = "Nikel primary audio",
        .author = "Nikel",
        .methods = &methods,
    }
};
}
