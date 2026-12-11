#include "wrappers.h"
#include "buffers.h"
#include <string.h>
using namespace nikel_morpho;
extern "C" int HDR_Function(int count, uint8_t* first, uint8_t* second,
                             uint8_t* third, int height, int width)
{
    size_t y=0, total=0;
    if ((count!=2 && count!=3) || !first || !second || (count==3 && !third) ||
        !imageBytes(width,height,y,total)) return -1;
    morpho_ImageData inputs[3] = {
        image(width,height,first,first+y),
        image(width,height,second,second+y),
        image(width,height,third,third ? third+y : nullptr)
    };
    morpho_ImageData* refs[3] = {&inputs[0],&inputs[1],&inputs[2]};
    Buffer output(malloc(total));
    if (!output) return 0;
    auto* bytes=static_cast<uint8_t*>(output.get());
    morpho_ImageData result=image(width,height,bytes,bytes+y);
    int workSize=morpho_EasyHDR_getBufferSize(width,height,"YUV420_SEMIPLANAR");
    if (workSize<=0) return 0;
    Buffer work(malloc(size_t(workSize)));
    if (!work) return 0;
    morpho_EasyHDR context={};
    if (morpho_EasyHDR_initialize(&context,work.get(),workSize,1,nullptr)!=0) return 0;
    // Normal-path constants recovered from stock. Fail explicitly if a setter
    // fails; stock only logs several of these errors.
    bool ok = morpho_EasyHDR_setImageFormat(&context,"YUV420_SEMIPLANAR")==0;
    if (ok) ok=morpho_EasyHDR_setImageAlignmentStatus(&context,1)==0;
    if (ok) ok=morpho_EasyHDR_setGhostRemovalStatus(&context,1)==0;
    if (ok) ok=morpho_EasyHDR_setGhostDetectionSensitivityLevel(&context,7)==0;
    if (ok) ok=morpho_EasyHDR_setAutoScalingStatus(&context,1)==0;
    if (ok) ok=morpho_EasyHDR_setFailSoftMergingStatus(&context,1)==0;
    if (ok) ok=morpho_EasyHDR_setFMColorCorrectionLevels(&context,8,2)==0;
    if (ok) {
        int status=morpho_EasyHDR_merge(&context,&result,refs,count);
        while (status==1) status=morpho_EasyHDR_process(&context);
        ok=status==0 && result.width==width && result.height==height &&
            result.dat.semi_planar.y==bytes && result.dat.semi_planar.uv==bytes+y;
        if (ok) {
            // Stock queries this diagnostic status but copies even if nonzero.
            (void)morpho_EasyHDR_getMergeStatus(&context);
            memcpy(first,result.dat.semi_planar.y,y);
            memcpy(first+y,result.dat.semi_planar.uv,y/2);
        }
    }
    int finalStatus=morpho_EasyHDR_finalize(&context);
    return ok && finalStatus==0 ? 1 : 0;
}
