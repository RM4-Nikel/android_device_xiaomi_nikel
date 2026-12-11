#include <assert.h>
#include <stdint.h>
#include <initializer_list>
#include <string.h>
#include "../remaining/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/middleware/v1.4/v3/hwnode/NikelStockCapture.h"
int main() {
    for (uint32_t value : {0u, 1u, 0xffffffffu}) {
        unsigned char* p = new unsigned char[4];
        memcpy(p, &value, 4);
        assert(nikel::stockCaptureType(p) == value);
        delete[] p;
    }
    unsigned char unaligned[5] = {0, 1, 2, 3, 4};
    uint32_t expected; memcpy(&expected, unaligned+1, 4);
    assert(nikel::stockCaptureType(unaligned+1) == expected);
}
