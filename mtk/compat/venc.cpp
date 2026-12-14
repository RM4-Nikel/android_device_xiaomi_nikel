// SPDX-License-Identifier: Apache-2.0
#include <ui/Fence.h>
#include <ui/GraphicBuffer.h>
#include <new>

static_assert(sizeof(void*) == 4 && sizeof(android::Fence) == 8,
              "Nikel OMX uses the ARM32 light-refcounted Fence layout");

// Only the Nikel encoder imports this allocator. Its three GraphicBuffer
// call sites allocate 136 bytes before calling the old four-argument ctor.
extern "C" void* nikel_venc_new(size_t bytes) {
    if (bytes == 136 && bytes < sizeof(android::GraphicBuffer))
        bytes = sizeof(android::GraphicBuffer);
    return ::operator new(bytes);
}

extern "C" void nikel_venc_buffer(void* address, uint32_t width, uint32_t height,
                                  int format, uint32_t usage) {
    new (address) android::GraphicBuffer(width, height, format, 1, usage, "Nikel OMX");
}

// The legacy inline decStrong invokes D1 followed by its own operator delete.
// Pie inlines D1. Invoke that exact destructor, including unique_fd cleanup.
extern "C" void nikel_venc_destroy_fence(android::Fence* fence) {
    fence->~Fence();
}
