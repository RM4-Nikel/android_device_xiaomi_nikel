// SPDX-License-Identifier: Apache-2.0
// NV21 exposure fusion for Nikel's HAL1 shot interface. No proprietary engine.
#include "../candidates/morpho/buffers.h"
#include <string.h>
#include <new>

namespace {
struct State { int status; };
bool formatOk(const char* s) { return s && !strcmp(s, "YUV420_SEMIPLANAR"); }
bool valid(const morpho_ImageData* f,int w,int h) {
    return f && f->width==w && f->height==h && f->dat.semi_planar.y && f->dat.semi_planar.uv;
}
int weight(int y) { return 255-abs(2*y-255); }
}

extern "C" {
int morpho_EasyHDR_getBufferSize(int w,int h,const char* fmt) {
    size_t area,total;
    return formatOk(fmt) && nikel_morpho::imageBytes(w,h,area,total) ? int(sizeof(State)) : -1;
}
int morpho_EasyHDR_initialize(morpho_EasyHDR* c,void* buf,int bytes,int threads,
                             const morpho_EasyHDR_Callback* cb) {
    if (!c || !buf || bytes<int(sizeof(State)) || threads!=1 || cb) return -1;
    c->p=new(buf) State{-1};
    return 0;
}
int morpho_EasyHDR_finalize(morpho_EasyHDR* c) {
    if (!c || !c->p) return -1;
    c->p=nullptr;
    return 0;
}
int morpho_EasyHDR_setImageFormat(morpho_EasyHDR* c,const char* fmt) {
    return c && c->p && formatOk(fmt) ? 0 : -1;
}
// The prebuilt caller requests one fixed profile. Reject unfamiliar profiles.
// Registration is local motion rejection, without geometric warping.
#define PROFILE(name,expected) int morpho_EasyHDR_set##name(morpho_EasyHDR* c,int v) { \
    return c && c->p && v==expected ? 0 : -1; }
PROFILE(ImageAlignmentStatus,1)
PROFILE(GhostRemovalStatus,1)
PROFILE(GhostDetectionSensitivityLevel,7)
PROFILE(AutoScalingStatus,1)
PROFILE(FailSoftMergingStatus,1)
#undef PROFILE
int morpho_EasyHDR_setFMColorCorrectionLevels(morpho_EasyHDR* c,int a,int b) {
    return c && c->p && a==8 && b==2 ? 0 : -1;
}
int morpho_EasyHDR_getMergeStatus(morpho_EasyHDR* c) {
    return c && c->p ? static_cast<State*>(c->p)->status : -1;
}
int morpho_EasyHDR_process(morpho_EasyHDR* c) { return morpho_EasyHDR_getMergeStatus(c); }
int morpho_EasyHDR_merge(morpho_EasyHDR* c,morpho_ImageData* out,morpho_ImageData** in,int n) {
    if (!c || !c->p || !out || !in || (n!=2 && n!=3)) return -1;
    const int w=out->width,h=out->height;
    size_t area,total;
    if (!nikel_morpho::imageBytes(w,h,area,total) || !valid(out,w,h)) return -1;
    const uint8_t* src[3]={};
    for (int k=0;k<n;k++) {
        if (!valid(in[k],w,h)) return -1;
        src[k]=static_cast<const uint8_t*>(in[k]->dat.semi_planar.y);
    }
    auto* dst=static_cast<uint8_t*>(out->dat.semi_planar.y);
    // Reference frame first, followed by short and long exposures. Estimate
    // the typical response for each reference luma to reject moving edges.
    for (size_t i=0;i<area;i++) dst[i]=src[0][i];
    for (int k=1;k<n;k++) {
        unsigned sum[256]={},cnt[256]={};
        for (size_t i=0;i<area;i+=17) {
            unsigned y=src[0][i];
            sum[y]+=src[k][i]; cnt[y]++;
        }
        int expected[256];
        for (int y=0;y<256;y++) expected[y]=cnt[y]?int(sum[y]/cnt[y]):-1;
        for (size_t i=0;i<area;i++) {
            int y=src[0][i],s=src[k][i];
            if ((s-y)*(128-y)<=0 || abs(s-128)>=abs(y-128)) continue;
            int delta=expected[y]<0?0:abs(s-expected[y]);
            int confidence=32-(delta>32?32:delta);
            int alpha=(weight(s)-weight(y))*confidence;
            dst[i]=uint8_t((dst[i]*(16384-alpha)+s*alpha+8192)>>14);
        }
    }
    // Preserve colour from the reference frame to avoid chroma ghosts.
    memcpy(out->dat.semi_planar.uv,in[0]->dat.semi_planar.uv,total-area);
    static_cast<State*>(c->p)->status=0;
    return 0;
}
}
