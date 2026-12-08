#pragma once
#include <linux/input.h>
#include <stdint.h>

// YAS native input is already board-position transformed, in signed nT.
// Never feed these values through the generic MTK magnetic divisor again.
struct NikelYas537Data {
    int32_t raw[3];
    bool fresh, dropping;
    NikelYas537Data() { reset(); }
    void reset() { raw[0]=raw[1]=raw[2]=0; fresh=dropping=false; }
    // 1 = complete measurement, -1 = resync required, 0 = no measurement.
    int accept(const input_event& e) {
        if (e.type==EV_SYN && e.code==SYN_DROPPED) { dropping=true; fresh=false; return 0; }
        if (dropping) {
            if (e.type==EV_SYN && e.code==SYN_REPORT) { dropping=false; return -1; }
            return 0;
        }
        if (e.type==EV_ABS) {
            if (e.code>=ABS_X && e.code<=ABS_Z) raw[e.code-ABS_X]=e.value;
            if (e.code==ABS_RUDDER) fresh=true;
        }
        if (e.type==EV_SYN && e.code==SYN_REPORT) {
            bool complete=fresh; fresh=false; return complete?1:0;
        }
        return 0;
    }
    void microtesla(float out[3]) const {
        for (int i=0;i<3;++i) out[i]=raw[i]*0.001f;
    }
};
