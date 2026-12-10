#ifndef NIKEL_FRAME_DISPATCH_GUARD_H
#define NIKEL_FRAME_DISPATCH_GUARD_H
#include "FrameDispatchCore.h"
#include <v3/pipeline/IPipelineNode.h>
namespace NSCam { namespace v3 {
__attribute__((visibility("hidden")))
NikelFrameDispatch::State resolveNikelFrameDispatch(
        android::sp<IPipelineFrame> const& frame,
        android::sp<IPipelineNodeMap const>& map);
} }
#endif
