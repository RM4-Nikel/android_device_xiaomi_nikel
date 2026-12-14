// SPDX-License-Identifier: Apache-2.0
#define LOG_TAG "NikelOMX"
#include <media/hardware/OMXPluginBase.h>
#include <media/hardware/HardwareAPI.h>
#include <atomic>
#include <cstring>
#include <dlfcn.h>
#include <log/log.h>
#include <memory>

namespace android {
namespace {
using Empty = decltype(OMX_COMPONENTTYPE::EmptyThisBuffer);
std::atomic<Empty> sendFrame{nullptr};
static_assert(sizeof(VideoNativeHandleMetadata) == sizeof(VideoGrallocMetadata), "metadata layout");
static_assert(offsetof(VideoNativeHandleMetadata, pHandle) == offsetof(VideoGrallocMetadata, pHandle),
              "gralloc handle offset");

OMX_ERRORTYPE submit(OMX_HANDLETYPE component, OMX_BUFFERHEADERTYPE* header) {
    // Only retag the local OMX metadata slot, after HIDL imported the handle.
    // OMXNodeInstance rewrites the descriptor on each submission and retains
    // ownership of its native handle through EmptyBufferDone.
    if (header && header->pBuffer && header->nOffset == 0 &&
        header->nAllocLen == sizeof(VideoNativeHandleMetadata) &&
        header->nFilledLen >= sizeof(VideoNativeHandleMetadata)) {
        VideoNativeHandleMetadata src{};
        memcpy(&src, header->pBuffer, sizeof(src));
        if (src.eType == kMetadataBufferTypeNativeHandleSource && src.pHandle) {
            VideoGrallocMetadata dst{kMetadataBufferTypeGrallocSource, src.pHandle};
            memcpy(header->pBuffer, &dst, sizeof(dst));
            header->nFilledLen = sizeof(dst);
            static std::atomic_flag once = ATOMIC_FLAG_INIT;
            if (!once.test_and_set()) ALOGI("AVC camera input: native handle to gralloc");
        }
    }
    return sendFrame.load()(component, header);
}

struct Plugin final : OMXPluginBase {
    std::unique_ptr<OMXPluginBase> stock;
    explicit Plugin(OMXPluginBase* p) : stock(p) {}
    OMX_ERRORTYPE makeComponentInstance(const char* name, const OMX_CALLBACKTYPE* cb,
            OMX_PTR data, OMX_COMPONENTTYPE** out) override {
        if (!stock) return OMX_ErrorComponentNotFound;
        OMX_ERRORTYPE rc = stock->makeComponentInstance(name, cb, data, out);
        if (rc == OMX_ErrorNone && out && *out && name &&
            !strcmp(name,"OMX.MTK.VIDEO.ENCODER.AVC") && (*out)->EmptyThisBuffer) {
            auto fn = (*out)->EmptyThisBuffer;
            Empty expected = nullptr;
            if (sendFrame.compare_exchange_strong(expected, fn) || expected == fn)
                (*out)->EmptyThisBuffer = submit;
        }
        return rc;
    }
    OMX_ERRORTYPE destroyComponentInstance(OMX_COMPONENTTYPE* c) override {
        if (!stock) return OMX_ErrorInvalidComponent;
        if (c && c->EmptyThisBuffer == submit) c->EmptyThisBuffer = sendFrame.load();
        return stock->destroyComponentInstance(c);
    }
    OMX_ERRORTYPE enumerateComponents(OMX_STRING s, size_t size, OMX_U32 index) override {
        if (!stock) return OMX_ErrorNoMore;
        return stock->enumerateComponents(s,size,index);
    }
    OMX_ERRORTYPE getRolesOfComponent(const char* name, Vector<String8>* roles) override {
        if (!stock) return OMX_ErrorComponentNotFound;
        return stock->getRolesOfComponent(name, roles);
    }
};
}
extern "C" OMXPluginBase* createOMXPlugin() {
    static void* lib = dlopen("/system/lib/libnikel_stagefrighthw.so", RTLD_NOW | RTLD_LOCAL);
    using Create = OMXPluginBase* (*)();
    auto factory = lib ? reinterpret_cast<Create>(dlsym(lib,"_ZN7android15createOMXPluginEv")) : nullptr;
    auto* stock = factory ? factory() : nullptr;
    if (!stock) {
        ALOGE("cannot load MTK plugin");
        // OMXMaster expects a plugin even when no hardware codec is present.
    }
    return new Plugin(stock);
}
}
