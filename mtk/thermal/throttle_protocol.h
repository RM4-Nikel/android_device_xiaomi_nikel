#pragma once
#include <net/if.h>
#include <stdint.h>
#include <string.h>

struct NikelThrottleRequest {
    uint32_t magic;
    int32_t rxKbps;
    int32_t txKbps;
    char iface[IFNAMSIZ];
};
static constexpr uint32_t kNikelThrottleMagic = 0x4e4b5448;
static_assert(sizeof(NikelThrottleRequest) == 28, "local IPC ABI");
inline bool validThrottleRequest(const NikelThrottleRequest& request) {
    if (request.magic != kNikelThrottleMagic || request.rxKbps < -1 ||
        request.txKbps < -1 || request.rxKbps == 0 || request.txKbps == 0)
        return false;
    size_t length = strnlen(request.iface, IFNAMSIZ);
    if (!length || length == IFNAMSIZ) return false;
    for (size_t i = 0; i < length; ++i) {
        char c = request.iface[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.'))
            return false;
    }
    return true;
}
