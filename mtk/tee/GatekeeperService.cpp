// SPDX-License-Identifier: Apache-2.0
#define LOG_TAG "NikelGatekeeperService"

#include <android/hardware/gatekeeper/1.0/IGatekeeper.h>
#include <hidl/LegacySupport.h>
#include <log/log.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdlib>

namespace {
// Only the HAL process needs a working directory. Do not change gatekeeperd.
bool enterRecordDirectory(const char* path) {
    const int fd = open(path, O_DIRECTORY | O_NOFOLLOW | O_RDONLY | O_CLOEXEC);
    if (fd < 0) return false;
    struct stat st{};
    const bool ok = fstat(fd, &st) == 0 && st.st_uid == geteuid() &&
                    st.st_gid == getegid() && (st.st_mode & 07777) == 0700 &&
                    fchdir(fd) == 0;
    close(fd);
    return ok;
}
}  // namespace

int main() {
    using android::hardware::gatekeeper::V1_0::IGatekeeper;
    umask(0077);
    if (!enterRecordDirectory("/data/vendor/nikel_gatekeeper")) {
        ALOGE("Private Gatekeeper record directory unavailable");
        return EXIT_FAILURE;
    }
    ALOGI("Private Gatekeeper record directory ready");
    return android::hardware::defaultPassthroughServiceImplementation<IGatekeeper>();
}
