#include "wrappers.h"
#include "buffers.h"
#include <cutils/properties.h>
#include <stdio.h>
#include <string.h>
using namespace nikel_morpho;
// This immutable table is byte-identical in stock ARM and ARM64.
#include "hht_parameters.h"
extern "C" int get_hht_param(const char* suffix)
{
    if (!suffix) return 0;
    char key[PROPERTY_VALUE_MAX]={},value[PROPERTY_VALUE_MAX]={};
    int length=snprintf(key,sizeof(key),"persist.camera.hht.%s",suffix);
    if (length<0 || size_t(length)>=sizeof(key)) return 0;
    property_get(key,value,"0");
    return atoi(value);
}
extern "C" int PhotoSolid_Function(uint8_t* y0,uint8_t* uv0,
    uint8_t* y1,uint8_t* uv1,uint8_t* y2,uint8_t* uv2,
    int width,int height,int nr,int tuningLevel,int count,int cores,int profile)
{
    (void)nr; // Stock uses this input only in diagnostics.
    size_t y=0,total=0;
    if (count<1 || count>3 || cores<1 || cores>30 ||
        !imageBytes(width,height,y,total)) return -1;
    uint8_t* planesY[3]={y0,y1,y2};
    uint8_t* planesUV[3]={uv0,uv1,uv2};
    for (int i=0;i<count;++i) if (!planesY[i] || !planesUV[i]) return -1;
    int bin=tuningLevel/6;
    if (bin<0) bin=0;
    if (bin>4) bin=4;
    // Stock names profiles 1 OMEGA and 2 NIKEL; other values use row zero.
    const int* p=kHhtParameters[profile==2 ? 1 : 0][bin];
    int values[7]; memcpy(values,p,sizeof(values));
    const char* overrides[5]={"luma","chroma","gamma","sharp","gain"};
    const int fields[5]={1,2,4,5,6};
    for (int i=0;i<5;++i) {
        int v=get_hht_param(overrides[i]);
        if (v!=0) values[fields[i]]=v;
    }
    int workSize=morpho_ImageStabilizer4_getBufferSize(width,height,count,"YUV420_SEMIPLANAR");
    if (workSize<=0) return -1;
    Buffer work(malloc(size_t(workSize)));
    if (!work) return -1;
    NikelHhtContext context={};
    if (morpho_ImageStabilizer4_initialize(&context,work.get(),workSize,width,height)!=0) return -1;
    bool ok=morpho_ImageStabilizer4_setCoreSetting(&context,cores,int((uint32_t(1)<<cores)-1))==0;
    if (ok) ok=morpho_ImageStabilizer4_setImageFormat(&context,"YUV420_SEMIPLANAR")==0;
    if (ok) ok=morpho_ImageStabilizer4_setNumberOfMergeImages(&context,count)==0;
    if (ok) ok=morpho_ImageStabilizer4_setObjBlurCorrectionLevel(&context,values[0])==0;
    if (ok) ok=morpho_ImageStabilizer4_setLumaNoiseReductionLevel(&context,values[1])==0;
    if (ok) ok=morpho_ImageStabilizer4_setChromaNoiseReductionLevel(&context,values[2])==0;
    if (ok) ok=morpho_ImageStabilizer4_setRemoveSpikeNoiseLevel(&context,values[3])==0;
    if (ok) ok=morpho_ImageStabilizer4_setGain(&context,values[6])==0;
    if (ok) ok=morpho_ImageStabilizer4_setGamma(&context,values[4])==0;
    if (ok) ok=morpho_ImageStabilizer4_setSharpnessEnhanceLevel(&context,values[5])==0;
    Buffer output(ok ? malloc(total) : nullptr);
    if (!output) ok=false;
    morpho_ImageData result={};
    // Keep descriptors alive through reset AND finalize: the DSO may retain
    // pointers passed to addImage until the engine is destroyed.
    morpho_ImageData inputs[3]={};
    for (int i=0;i<count;++i) inputs[i]=image(width,height,planesY[i],planesUV[i]);
    if (ok) {
        auto* bytes=static_cast<uint8_t*>(output.get());
        result=image(width,height,bytes,bytes+y);
        ok=morpho_ImageStabilizer4_start(&context,&result,count)==0;
        const bool started=ok;
        for (int i=0;ok && i<count;++i) {
            ok=morpho_ImageStabilizer4_addImage(&context,&inputs[i])==0;
        }
        if (ok) ok=morpho_ImageStabilizer4_getResult(&context)==0;
        // Stock resets before copying the output.
        int resetStatus=started ? morpho_ImageStabilizer4_reset(&context) : 0;
        ok=ok && resetStatus==0 && result.width==width && result.height==height &&
            result.dat.semi_planar.y==bytes && result.dat.semi_planar.uv==bytes+y;
        if (ok) {
            memcpy(y0,result.dat.semi_planar.y,y);
            memcpy(uv0,result.dat.semi_planar.uv,y/2);
        }
    }
    int finalStatus=morpho_ImageStabilizer4_finalize(&context);
    return ok && finalStatus==0 ? 0 : -1;
}
