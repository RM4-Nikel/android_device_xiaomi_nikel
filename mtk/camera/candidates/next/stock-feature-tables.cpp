#include <camera/MtkCameraParameters.h>
using namespace android;
#include <FeatureDef.h>
#include <dlfcn.h>
#include <pthread.h>
#include <android/log.h>
using NSCameraFeature::FeatureKeyedMap;
namespace {
pthread_once_t once = PTHREAD_ONCE_INIT;
void* provider;
void loadProvider() { provider = dlopen("libcam.b6params.so", RTLD_NOW | RTLD_LOCAL); }
void* lookup(char const* name) {
    pthread_once(&once, loadProvider);
    void* symbol = provider ? dlsym(provider, name) : 0;
    if (!symbol) __android_log_print(ANDROID_LOG_ERROR, "Nikel/B6Features", "Missing stock B6 feature provider: %s", name);
    return symbol;
}
}
extern "C" bool queryCustCamfeature_COMMON_ATVSENSOR(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_COMMON_ATVSENSOR"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_CUSTOM_AFLAMP(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_CUSTOM_AFLAMP"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_CUSTOM_CAMERASHOT(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_CUSTOM_CAMERASHOT"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_CUSTOM_FLASHLIGHT(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_CUSTOM_FLASHLIGHT"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_CUSTOM_SENINDEPFEATURE(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_CUSTOM_SENINDEPFEATURE"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_COMMON_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_COMMON_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_COMMON_YUV(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_COMMON_YUV"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_IMX214_MIPI_MONO(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_IMX214_MIPI_MONO"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_IMX214_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_IMX214_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_IMX219_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_IMX219_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_IMX230_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_IMX230_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_IMX258_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_IMX258_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_IMX258_MIPI_RAW_QTECK(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_IMX258_MIPI_RAW_QTECK"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_IMX318_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_IMX318_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_IMX377_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_IMX377_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_OV13853_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_OV13853_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_OV23850_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_OV23850_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_OV8856_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_OV8856_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K2P8_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K2P8_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K2X8_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K2X8_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K3L8_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K3L8_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K3L8_MIPI_RAW_NEW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K3L8_MIPI_RAW_NEW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K3L8_MIPI_RAW_QTECK(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K3L8_MIPI_RAW_QTECK"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K3L8_MIPI_RAW_SUNNY(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K3L8_MIPI_RAW_SUNNY"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K3M2_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K3M2_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K3P3SX_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K3P3SX_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K3P3SX_MIPI_RAW_QTECK(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K3P3SX_MIPI_RAW_QTECK"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K4ECGX_MIPI_YUV(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K4ECGX_MIPI_YUV"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K4H8_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K4H8_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K4H8_MIPI_RAW_QTECK(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K4H8_MIPI_RAW_QTECK"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_B6_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_B6_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_B6_MIPI_RAW_QTECK(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_B6_MIPI_RAW_QTECK"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_B6_MIPI_RAW_SUNNY(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_B6_MIPI_RAW_SUNNY"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_MAIN_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_MAIN_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_MAIN_MIPI_RAW_QTECK(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_MAIN_MIPI_RAW_QTECK"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_SUB_MIPI_RAW(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_SUB_MIPI_RAW"));
    return fn ? fn(map, type, facing) : false;
}
extern "C" bool queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_SUB_MIPI_RAW_QTECK(FeatureKeyedMap& map, uint32_t type, int facing) {
    typedef bool (*Fn)(FeatureKeyedMap&, uint32_t, int);
    Fn fn = reinterpret_cast<Fn>(lookup("queryCustCamfeature_SENSOR_DRVNAME_S5K5E8YX_SUB_MIPI_RAW_QTECK"));
    return fn ? fn(map, type, facing) : false;
}
namespace NSCameraFeature { namespace NSCustom { void showCustInfo() {
 typedef void (*Fn)();
 Fn fn = reinterpret_cast<Fn>(lookup("_ZN15NSCameraFeature8NSCustom12showCustInfoEv"));
 if (fn) fn();
} } }
