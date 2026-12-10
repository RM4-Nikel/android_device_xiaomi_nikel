#pragma once
#include "sdk/morpho_easy_hdr.h"
#include <stddef.h>
static_assert(sizeof(morpho_ImageData) == (sizeof(void*) == 4 ? 20 : 32), "stock image descriptor size");
static_assert(offsetof(morpho_ImageData, dat) == 8, "stock plane-pointer offset");
static_assert(sizeof(morpho_EasyHDR) == sizeof(void*), "stock HDR context storage");
extern "C" int morpho_EasyHDR_setFMColorCorrectionLevels(morpho_EasyHDR*, int, int);
// Recovered from Nikel callers and algorithm DSOs, not assumed from Flo SDK.
struct NikelHhtContext { void* impl; };
extern "C" {
int morpho_ImageStabilizer4_getBufferSize(int,int,int,const char*);
int morpho_ImageStabilizer4_initialize(NikelHhtContext*,void*,int,int,int);
int morpho_ImageStabilizer4_finalize(NikelHhtContext*);
int morpho_ImageStabilizer4_setCoreSetting(NikelHhtContext*,int,int);
int morpho_ImageStabilizer4_setImageFormat(NikelHhtContext*,const char*);
int morpho_ImageStabilizer4_setNumberOfMergeImages(NikelHhtContext*,int);
int morpho_ImageStabilizer4_setObjBlurCorrectionLevel(NikelHhtContext*,int);
int morpho_ImageStabilizer4_setLumaNoiseReductionLevel(NikelHhtContext*,int);
int morpho_ImageStabilizer4_setChromaNoiseReductionLevel(NikelHhtContext*,int);
int morpho_ImageStabilizer4_setRemoveSpikeNoiseLevel(NikelHhtContext*,int);
int morpho_ImageStabilizer4_setGain(NikelHhtContext*,int);
int morpho_ImageStabilizer4_setGamma(NikelHhtContext*,int);
int morpho_ImageStabilizer4_setSharpnessEnhanceLevel(NikelHhtContext*,int);
int morpho_ImageStabilizer4_start(NikelHhtContext*,morpho_ImageData*,int);
int morpho_ImageStabilizer4_addImage(NikelHhtContext*,morpho_ImageData*);
int morpho_ImageStabilizer4_getResult(NikelHhtContext*);
int morpho_ImageStabilizer4_reset(NikelHhtContext*);
}
