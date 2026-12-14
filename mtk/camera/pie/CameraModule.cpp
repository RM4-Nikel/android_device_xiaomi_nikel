// SPDX-License-Identifier: Apache-2.0
#define LOG_TAG "NikelCamera"
#include <device/device1.h>
#include <dlfcn.h>
#include <errno.h>
#include <log/log.h>
#include <mutex>
#include <string.h>

extern "C" {
camera_module_t HAL_MODULE_INFO_SYM = {};
}

namespace {
camera_module_t* stock;
hw_module_methods_t methods;

// The MTK HAL passes null to request_memory even for JPEG and recording.
// Pie needs the CameraDevice supplied to set_callbacks. Keep the original
// MTK object, including its private fields and extended operations, intact.
struct Session {
    camera_device_t* device = nullptr;
    camera_device_ops_t* original = nullptr;
    mtk_camera_device_ops_t ops = {};
    int (*close)(hw_device_t*) = nullptr;
    camera_request_memory request = nullptr;
    void* cookie = nullptr;
    bool logged = false;
};
Session sessions[2];
std::mutex lock;

template<unsigned Id>
camera_memory_t* allocate(int fd, size_t bytes, unsigned count, void*) {
    camera_request_memory request;
    void* cookie;
    {
        std::lock_guard<std::mutex> guard(lock);
        Session& s = sessions[Id];
        request = s.request;
        cookie = s.cookie;
        if (!request || !cookie) return nullptr;
        if (!s.logged) {
            ALOGI("camera %u: forwarding memory callback (%zu x %u)", Id, bytes, count);
            s.logged = true;
        }
    }
    return request(fd, bytes, count, cookie);
}

template<unsigned Id>
void callbacks(camera_device_t* device, camera_notify_callback notify,
               camera_data_callback data, camera_data_timestamp_callback timestamp,
               camera_request_memory request, void* cookie) {
    decltype(camera_device_ops_t::set_callbacks) original;
    {
        std::lock_guard<std::mutex> guard(lock);
        Session& s = sessions[Id];
        if (device != s.device) return;
        s.cookie = cookie;
        s.request = request;
        original = s.original->set_callbacks;
    }
    original(device, notify, data, timestamp, request ? allocate<Id> : nullptr, cookie);
}

template<unsigned Id>
int closeCamera(hw_device_t* device) {
    Session& s = sessions[Id];
    {
        std::lock_guard<std::mutex> guard(lock);
        if (reinterpret_cast<camera_device_t*>(device) != s.device) return -EINVAL;
        s.device->ops = s.original;
        device->close = s.close;
    }
    // Let the original close drain MTK threads before dropping the cookie.
    int result = device->close(device);
    std::lock_guard<std::mutex> guard(lock);
    s = Session{};
    return result;
}

int attach(const char* id, hw_device_t** out, int result) {
    if (result || !out || !*out) return result ? result : -ENODEV;
    if ((*out)->version != CAMERA_DEVICE_API_VERSION_1_0) return 0;
    auto* dev = reinterpret_cast<camera_device_t*>(*out);
    int index = !strcmp(id, "0") ? 0 : !strcmp(id, "1") ? 1 : -1;
    if (index >= 0 && dev->ops && dev->ops->set_callbacks && dev->common.close) {
        std::lock_guard<std::mutex> guard(lock);
        Session& s = sessions[index];
        if (!s.device) {
            s.device = dev;
            s.original = dev->ops;
            s.ops = *reinterpret_cast<mtk_camera_device_ops_t*>(dev->ops);
            s.close = dev->common.close;
            s.ops.ops.set_callbacks = index ? callbacks<1> : callbacks<0>;
            dev->ops = &s.ops.ops;
            dev->common.close = index ? closeCamera<1> : closeCamera<0>;
            ALOGI("camera %d: attached HAL1 callbacks", index);
            return 0;
        }
    }
    if ((*out)->close) (*out)->close(*out);
    *out = nullptr;
    return -ENODEV;
}

int openCamera(const hw_module_t*, const char* id, hw_device_t** out) {
    if (!id || !out) return -EINVAL;
    return attach(id, out, stock->common.methods->open(&stock->common, id, out));
}

int openLegacy(const hw_module_t*, const char* id, uint32_t version, hw_device_t** out) {
    if (!id || !out) return -EINVAL;
    return attach(id, out, stock->open_legacy(&stock->common, id, version, out));
}

__attribute__((constructor)) void loadStock() {
#ifdef __LP64__
    const char* path = "/system/lib64/hw/camera.mt6797.so";
#else
    const char* path = "/system/lib/hw/camera.mt6797.so";
#endif
    void* handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (handle) stock = static_cast<camera_module_t*>(dlsym(handle, HAL_MODULE_INFO_SYM_AS_STR));
    if (!stock || stock == &HAL_MODULE_INFO_SYM || !stock->common.methods ||
        !stock->common.methods->open || strcmp(stock->common.id, CAMERA_HARDWARE_MODULE_ID)) {
        ALOGE("cannot load %s: %s", path, dlerror());
        HAL_MODULE_INFO_SYM.common.id = "unavailable";
        return;
    }
    stock->common.dso = handle;
    HAL_MODULE_INFO_SYM = *stock;
    methods = *stock->common.methods;
    methods.open = openCamera;
    HAL_MODULE_INFO_SYM.common.methods = &methods;
    if (stock->open_legacy) HAL_MODULE_INFO_SYM.open_legacy = openLegacy;
}
} // namespace
