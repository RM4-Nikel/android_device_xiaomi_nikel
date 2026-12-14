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

// The Marshmallow input stream ends at get_input_frames_lost. Its private
// state occupies the Pie get_capture_position slot. Do not read or overwrite it.
struct Input {
    audio_stream_in_t pie;
    audio_stream_in_t* legacy;
};
template<class T, T method> struct InputForward;
template<class R, class C, class D, class... Args, R (*C::*method)(D*, Args...)>
struct InputForward<R (*C::*)(D*, Args...), method> {
    static R call(D* stream, Args... args) {
        auto* in = reinterpret_cast<const Input*>(stream);
        auto* original = reinterpret_cast<C*>(in->legacy);
        return (original->*method)(original, args...);
    }
};

int openInput(Device* dev, audio_io_handle_t handle, audio_devices_t devices,
              audio_config* config, audio_stream_in_t** out, audio_input_flags_t flags,
              const char* address, audio_source_t source) {
    if (!out) return -EINVAL;
    *out = nullptr;
    auto* b = reinterpret_cast<Bridge*>(dev);
    auto* in = new (std::nothrow) Input{};
    if (!in) return -ENOMEM;
    int rc = b->callbacks.open_input_stream(b->legacy, handle, devices, config,
                                           &in->legacy, flags, address, source);
    if (rc || !in->legacy) {
        delete in;
        return rc ? rc : -ENODEV;
    }
#define COMMON(f) if (in->legacy->common.f) in->pie.common.f = InputForward<decltype(&audio_stream::f), &audio_stream::f>::call
    COMMON(get_sample_rate);
    COMMON(set_sample_rate);
    COMMON(get_buffer_size);
    COMMON(get_channels);
    COMMON(get_format);
    COMMON(set_format);
    COMMON(standby);
    COMMON(dump);
    COMMON(get_device);
    COMMON(set_device);
    COMMON(set_parameters);
    COMMON(get_parameters);
    COMMON(add_audio_effect);
    COMMON(remove_audio_effect);
#undef COMMON
#define INPUT(f) if (in->legacy->f) in->pie.f = InputForward<decltype(&audio_stream_in_t::f), &audio_stream_in_t::f>::call
    INPUT(set_gain);
    INPUT(read);
    INPUT(get_input_frames_lost);
#undef INPUT
    *out = &in->pie;
    return 0;
}

void closeInput(Device* dev, audio_stream_in_t* stream) {
    if (!stream) return;
    auto* b = reinterpret_cast<Bridge*>(dev);
    auto* in = reinterpret_cast<Input*>(stream);
    b->callbacks.close_input_stream(b->legacy, in->legacy);
    delete in;
}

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
    if (b->callbacks.open_input_stream && b->callbacks.close_input_stream) {
        b->pie.open_input_stream = openInput;
        b->pie.close_input_stream = closeInput;
    }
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
