#include <assert.h>
#include "../next/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/aaa/source/IPv1.1/ae_mgr/NikelHhtPolicy.h"
int main() {
    nikel::HhtPolicy p;
    p.update(-20);
    assert(p.query(0) == (30u<<8 | 1u));
    for (unsigned i=0; i<7; ++i) { p.update(-20); assert((p.query(0)&3u)==1u); }
    p.update(-20); assert(p.query(0) == (30u<<8 | 3u));
    assert(p.query(1) == (30u<<8 | 1u));
    assert(p.query(-1) == (30u<<8 | 1u));
    p.update(-21); assert(p.sameBvCount==0 && (p.query(0)&3u)==1u);
    p.update(-100); assert((p.query(0)&0xffu)==1u);
    assert((p.query(0)&0xffffff00u) == ((static_cast<uint32_t>(-100)+50u)<<8));
}
