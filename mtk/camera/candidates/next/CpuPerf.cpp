// Reconstructed Nikel wrapper contract around the ALPS HDR performance backend.
#include <utils/RefBase.h>
#include <utils/Singleton.h>
#include <utils/StrongPointer.h>
#include <sys/types.h>
#include <unistd.h>
#include "../remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/feature/include/common/hdr/Platform.h"
namespace NSCam {
class ICpuPerf : virtual public android::RefBase {
public:
    virtual int enable() = 0;
    virtual int disable() = 0;
};
class CpuPlatform : public android::Singleton<CpuPlatform> {
public:
    android::sp<ICpuPerf> getPerf();
};
}
using NSCam::CpuPlatform;
ANDROID_SINGLETON_STATIC_INSTANCE(CpuPlatform);
class CpuPerf : public NSCam::ICpuPerf {
public:
    CpuPerf();
    int enable();
    int disable();
    virtual ~CpuPerf();
private:
    android::sp<NSCam::IPerf> perf;
};
CpuPerf::CpuPerf() : perf(NSCam::Platform::getInstance().getPerf()) {}
CpuPerf::~CpuPerf() {}
int CpuPerf::enable() {
    if (perf.get()) perf->enableAffinity(gettid());
    return 0; // Stock discards the backend return value.
}
int CpuPerf::disable() {
    if (perf.get()) perf->disableAffinity(gettid());
    return 0;
}
android::sp<NSCam::ICpuPerf> NSCam::CpuPlatform::getPerf() { return new CpuPerf(); }
static_assert(sizeof(CpuPerf) == 4 * sizeof(void*), "Nikel CpuPerf object layout");
