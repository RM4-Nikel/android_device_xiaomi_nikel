#include "throttle_protocol.h"
#include <cutils/sockets.h>
#include <errno.h>
#include <sys/socket.h>
#include <unistd.h>

extern "C" int ifc_set_throttle(const char* iface, int rx, int tx) {
    NikelThrottleRequest request = {};
    request.magic = kNikelThrottleMagic;
    request.rxKbps = rx;
    request.txKbps = tx;
    if (!iface || strnlen(iface, IFNAMSIZ) >= IFNAMSIZ) {
        errno = EINVAL;
        return -1;
    }
    strcpy(request.iface, iface);
    if (!validThrottleRequest(request)) { errno = EINVAL; return -1; }
    int fd = socket_local_client("nikel_throttle", ANDROID_SOCKET_NAMESPACE_RESERVED,
                                 SOCK_STREAM | SOCK_CLOEXEC);
    if (fd < 0) return -1;
    timeval timeout = {5, 0};
    if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) ||
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout))) {
        int error = errno; close(fd); errno = error; return -1;
    }
    const char* bytes = reinterpret_cast<const char*>(&request);
    size_t sent = 0;
    while (sent < sizeof(request)) {
        ssize_t n = TEMP_FAILURE_RETRY(send(fd, bytes+sent, sizeof(request)-sent, MSG_NOSIGNAL));
        if (n <= 0) { int error = n == 0 ? EPIPE : errno; close(fd); errno = error; return -1; }
        sent += n;
    }
    int32_t result;
    ssize_t n = TEMP_FAILURE_RETRY(recv(fd, &result, sizeof(result), MSG_WAITALL));
    int error = errno;
    close(fd);
    if (n != sizeof(result)) { errno = n < 0 ? error : EPROTO; return -1; }
    if (result > 0 || result < -4095) { errno = EPROTO; return -1; }
    if (result) { errno = -result; return -1; }
    return 0;
}
