#include <stdio.h>
#include <math.h>
#include <memory>
#include <unistd.h>
#include <SImager/ISImager.h>
#include <common/utils/ImageBufferUtils.h>
#include "../wrappers.h"
#include "../buffers.h"
#include "FrameCopy.h"
#include <limits.h>
/* Copyright Statement:
 *
 * This software/firmware and related documentation ("MediaTek Software") are
 * protected under relevant copyright laws. The information contained herein is
 * confidential and proprietary to MediaTek Inc. and/or its licensors. Without
 * the prior written permission of MediaTek inc. and/or its licensors, any
 * reproduction, modification, use or disclosure of MediaTek Software, and
 * information contained herein, in whole or in part, shall be strictly
 * prohibited.
 *
 * MediaTek Inc. (C) 2010. All rights reserved.
 *
 * BY OPENING THIS FILE, RECEIVER HEREBY UNEQUIVOCALLY ACKNOWLEDGES AND AGREES
 * THAT THE SOFTWARE/FIRMWARE AND ITS DOCUMENTATIONS ("MEDIATEK SOFTWARE")
 * RECEIVED FROM MEDIATEK AND/OR ITS REPRESENTATIVES ARE PROVIDED TO RECEIVER
 * ON AN "AS-IS" BASIS ONLY. MEDIATEK EXPRESSLY DISCLAIMS ANY AND ALL
 * WARRANTIES, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE OR
 * NONINFRINGEMENT. NEITHER DOES MEDIATEK PROVIDE ANY WARRANTY WHATSOEVER WITH
 * RESPECT TO THE SOFTWARE OF ANY THIRD PARTY WHICH MAY BE USED BY,
 * INCORPORATED IN, OR SUPPLIED WITH THE MEDIATEK SOFTWARE, AND RECEIVER AGREES
 * TO LOOK ONLY TO SUCH THIRD PARTY FOR ANY WARRANTY CLAIM RELATING THERETO.
 * RECEIVER EXPRESSLY ACKNOWLEDGES THAT IT IS RECEIVER'S SOLE RESPONSIBILITY TO
 * OBTAIN FROM ANY THIRD PARTY ALL PROPER LICENSES CONTAINED IN MEDIATEK
 * SOFTWARE. MEDIATEK SHALL ALSO NOT BE RESPONSIBLE FOR ANY MEDIATEK SOFTWARE
 * RELEASES MADE TO RECEIVER'S SPECIFICATION OR TO CONFORM TO A PARTICULAR
 * STANDARD OR OPEN FORUM. RECEIVER'S SOLE AND EXCLUSIVE REMEDY AND MEDIATEK'S
 * ENTIRE AND CUMULATIVE LIABILITY WITH RESPECT TO THE MEDIATEK SOFTWARE
 * RELEASED HEREUNDER WILL BE, AT MEDIATEK'S OPTION, TO REVISE OR REPLACE THE
 * MEDIATEK SOFTWARE AT ISSUE, OR REFUND ANY SOFTWARE LICENSE FEES OR SERVICE
 * CHARGE PAID BY RECEIVER TO MEDIATEK FOR SUCH MEDIATEK SOFTWARE AT ISSUE.
 *
 * The following software/firmware and/or related documentation ("MediaTek
 * Software") have been modified by MediaTek Inc. All revisions are subject to
 * any receiver's applicable license agreements with MediaTek Inc.
 */

#define LOG_TAG "MtkCam/Shot"
//
#include <Log.h>
#include <common.h>
//
#include <hwutils/CameraProfile.h>
using namespace CPTool;
//
#include <IHalSensor.h>
//
#include <camshot/ICamShot.h>
#include <camshot/ISingleShot.h>
#include <camshot/ISmartShot.h>
//
#include <Shot/IShot.h>
//
#include "ImpShot.h"
#include "MorphoHdrShot.h"
#include <ExifJpegUtils.h>
//
#include <hwutils/CamManager.h>
using namespace NSCam::Utils;
//
#include <LegacyPipeline/StreamId.h>
#include <camshot/_params.h>
//
#include <metadata/client/mtk_metadata_tag.h>
//
#include <LegacyPipeline/ILegacyPipeline.h>
#include <hwutils/HwInfoHelper.h>
#include <metadata/mtk_platform_metadata_tag.h>
#include <utils/Vector.h>
//
#include <Hal3/dngInfo.h>
//
#include <LegacyPipeline/LegacyPipelineUtils.h>
#include <LegacyPipeline/LegacyPipelineBuilder.h>
#include <LegacyPipeline/buffer/StreamBufferProviderFactory.h>
#include <aaa_hal_common.h>
#include <IHal3A.h>

using namespace android;
using namespace NSShot;
using namespace NSCam::v1;
using namespace NSCam::v1::NSLegacyPipeline;
using namespace NSCamHW;
using namespace NS3Av3;

#define CHECK_OBJECT(x)  do{                                        \
    if (x == nullptr) { MY_LOGE("Null %s Object", #x); return MFALSE;} \
} while(0)

#include <cutils/properties.h>
#define DUMP_KEY  "debug.morphohdr.dump"
#define DUMP_PATH "/sdcard/morphohdrshot"
#define VENDORSHOT_SOURCE_COUNT     (1)
/******************************************************************************
 *
 ******************************************************************************/
#define MY_LOGV(fmt, arg...)        CAM_LOGV("(%d)(%s)[%s] " fmt, ::gettid(), getShotName(), __FUNCTION__, ##arg)
#define MY_LOGD(fmt, arg...)        CAM_LOGD("(%d)(%s)[%s] " fmt, ::gettid(), getShotName(), __FUNCTION__, ##arg)
#define MY_LOGI(fmt, arg...)        CAM_LOGI("(%d)(%s)[%s] " fmt, ::gettid(), getShotName(), __FUNCTION__, ##arg)
#define MY_LOGW(fmt, arg...)        CAM_LOGW("(%d)(%s)[%s] " fmt, ::gettid(), getShotName(), __FUNCTION__, ##arg)
#define MY_LOGE(fmt, arg...)        CAM_LOGE("(%d)(%s)[%s] " fmt, ::gettid(), getShotName(), __FUNCTION__, ##arg)
#define MY_LOGA(fmt, arg...)        CAM_LOGA("(%d)(%s)[%s] " fmt, ::gettid(), getShotName(), __FUNCTION__, ##arg)
#define MY_LOGF(fmt, arg...)        CAM_LOGF("(%d)(%s)[%s] " fmt, ::gettid(), getShotName(), __FUNCTION__, ##arg)
//
#define MY_LOGV_IF(cond, ...)       do { if ( (cond) ) { MY_LOGV(__VA_ARGS__); } }while(0)
#define MY_LOGD_IF(cond, ...)       do { if ( (cond) ) { MY_LOGD(__VA_ARGS__); } }while(0)
#define MY_LOGI_IF(cond, ...)       do { if ( (cond) ) { MY_LOGI(__VA_ARGS__); } }while(0)
#define MY_LOGW_IF(cond, ...)       do { if ( (cond) ) { MY_LOGW(__VA_ARGS__); } }while(0)
#define MY_LOGE_IF(cond, ...)       do { if ( (cond) ) { MY_LOGE(__VA_ARGS__); } }while(0)
#define MY_LOGA_IF(cond, ...)       do { if ( (cond) ) { MY_LOGA(__VA_ARGS__); } }while(0)
#define MY_LOGF_IF(cond, ...)       do { if ( (cond) ) { MY_LOGF(__VA_ARGS__); } }while(0)
#define FUNC_START                  MY_LOGD("+")
#define FUNC_END                    MY_LOGD("-")

/******************************************************************************
 *
 ******************************************************************************/

// Stock-derived capture policy with checked completion and buffer ownership.
MorphoHdrShot::
MorphoHdrShot(
    char const*const pszShotName,
    uint32_t const u4ShotMode,
    int32_t const i4OpenId,
    int captureOptions
)
    : ImpShot(pszShotName, u4ShotMode, i4OpenId)
    , mCapReqNo(0)
    , mpPipeline(NULL)
    , mpJpegPool()
    , mEncDoneCond()
    , mEncJobLock()
    , mEncJob()
    , mCaptureOptions(captureOptions)
{
    mDumpFlag = ::property_get_int32(DUMP_KEY, 0);
    if( mDumpFlag ) {
        MY_LOGD("enable dump flag 0x%x", mDumpFlag);
        mkdir(DUMP_PATH, S_IRWXU | S_IRWXG | S_IRWXO);
    }
}

MorphoHdrShot::
~MorphoHdrShot()
{
    MY_LOGD("~MorphoHdrShot()");
    if( mResultMetadataSetMap.size() > 0 )
    {
        int n = mResultMetadataSetMap.size();
        for(int i=0; i<n; i++)
        {
            MY_LOGW("requestNo(%d) doesn't clear before MorphoHdrShot destroyed",mResultMetadataSetMap.keyAt(i));
            mResultMetadataSetMap.editValueAt(i).selectorGetBuf = NULL;
        }
    }
    mResultMetadataSetMap.clear();
}

bool
MorphoHdrShot::
onCreate()
{
    bool ret = true;
    return ret;
}

void
MorphoHdrShot::
onDestroy()
{

}

bool
MorphoHdrShot::
onCmd_reset()
{
    bool ret = true;
    return ret;
}

void
MorphoHdrShot::
onCmd_cancel()
{
}

bool
MorphoHdrShot::
sendCommand(
    uint32_t const  cmd,
    MUINTPTR const  arg1,
    uint32_t const  arg2,
    uint32_t const  arg3
)
{
    bool ret = true;
    //
    switch  (cmd)
    {
    //  This command is to reset this class. After captures and then reset,
    //  performing a new capture should work well, no matter whether previous
    //  captures failed or not.
    //
    //  Arguments:
    //          N/A
    case eCmd_reset:
        ret = onCmd_reset();
        break;

    //  This command is to perform capture.
    //
    //  Arguments:
    //          N/A
    case eCmd_capture:
        ret = onCmd_capture();
        break;

    //  This command is to perform cancel capture.
    //
    //  Arguments:
    //          N/A
    case eCmd_cancel:
        onCmd_cancel();
        break;
    //
    default:
        ret = ImpShot::sendCommand(cmd, arg1, arg2, arg3);
    }
    //
    return ret;
}

extern "C" sp<IShot> createInstance_MorphoHdrShot(const char* name, uint32_t mode, int32_t id, int captureOptions)
{
    char value[PROPERTY_VALUE_MAX]={};
    property_get("persist.camera.enable.log",value,"0");
    if (value[0]=='0') property_set("persist.camera.enable.log","1");
    snprintf(value,sizeof(value),"-%d +%d",captureOptions%10,captureOptions/10);
    property_set("persist.camera.debug.checkerf",value);
    sp<MorphoHdrShot> impl = new MorphoHdrShot(name,mode,id,captureOptions);
    if (!impl.get() || !impl->onCreate()) { if(impl.get()) impl->onDestroy(); return sp<IShot>(); }
    return new IShot(impl);
}

// ALPS pipeline substrate with recovered stock Morpho entry and result processing.
MBOOL
MorphoHdrShot::
createStreams( MINT32 aBufferCount )
{
    CAM_TRACE_CALL();
    MUINT32 const openId        = getOpenId();
    MUINT32 const sensorMode    = mu4Scenario;
    MUINT32 const bitDepth      = mu4Bitdepth;
    //
    MSize const previewsize     = MSize(mShotParam.mi4PostviewWidth, mShotParam.mi4PostviewHeight);
    MINT const previewfmt       = static_cast<EImageFormat>(mShotParam.miPostviewDisplayFormat);
    MINT const yuvfmt_main      = eImgFmt_NV21;
    MINT const yuvfmt_thumbnail = eImgFmt_YUY2;
    //
    MSize const thumbnailsize = MSize(mJpegParam.mi4JpegThumbWidth, mJpegParam.mi4JpegThumbHeight);
    //
    //
#if 0
    // postview
    if( isDataMsgEnabled(ECamShot_DATA_MSG_POSTVIEW) )
    {
        MSize size        = previewsize;
        MINT format       = previewfmt;
        MUINT const usage = 0; //not necessary here
        MUINT32 transform = 0;
        sp<IImageStreamInfo>
            pStreamInfo = createImageStreamInfo(
                    "SingleShot:Postview",
                    eSTREAMID_IMAGE_PIPE_YUV_00,
                    eSTREAMTYPE_IMAGE_INOUT,
                    1, 1,
                    usage, format, size, transform
                    );
        if( pStreamInfo == nullptr ) {
            return MFALSE;
        }
        //
        mpInfo_YuvPostview = pStreamInfo;
    }
#endif
    //
    // Yuv
    {
        MSize size        = mJpegsize;
        MINT format       = yuvfmt_main;
        MUINT const usage = 0; //not necessary here
        MUINT32 transform = mShotParam.mu4Transform;
        sp<IImageStreamInfo>
            pStreamInfo = createImageStreamInfo(
                    "MorphoHdrShot:MainYuv",
                    eSTREAMID_IMAGE_PIPE_YUV_JPEG,
                    eSTREAMTYPE_IMAGE_INOUT,
                    aBufferCount, aBufferCount,
                    usage, format, size, transform
                    );
        if( pStreamInfo == nullptr ) {
            return MFALSE;
        }
        //
        mpInfo_Yuv = pStreamInfo;
    }
    //
    // Thumbnail Yuv
    {
        MSize size        = thumbnailsize;
        MINT format       = yuvfmt_thumbnail;
        MUINT const usage = 0; //not necessary here
        MUINT32 transform = 0;
        sp<IImageStreamInfo>
            pStreamInfo = createImageStreamInfo(
                    "MorphoHdrShot:ThumbnailYuv",
                    eSTREAMID_IMAGE_PIPE_YUV_THUMBNAIL,
                    eSTREAMTYPE_IMAGE_INOUT,
                    aBufferCount, aBufferCount,
                    usage, format, size, transform
                    );
        if( pStreamInfo == nullptr ) {
            return MFALSE;
        }
        //
        mpInfo_YuvThumbnail = pStreamInfo;
    }
    //
    // Jpeg
    {
        MSize size        = mJpegsize;
        MINT format       = eImgFmt_BLOB;
        MUINT const usage = 0; //not necessary here
        MUINT32 transform = 0;
        sp<IImageStreamInfo>
            pStreamInfo = createImageStreamInfo(
                    "MorphoHdrShot:Jpeg",
                    eSTREAMID_IMAGE_JPEG,
                    eSTREAMTYPE_IMAGE_INOUT,
                    1, 1,
                    usage, format, size, transform
                    );
        if( pStreamInfo == nullptr ) {
            return MFALSE;
        }
        //
        mpInfo_Jpeg = pStreamInfo;
    }
    //
    return MTRUE;

}

MINT
MorphoHdrShot::
getLegacyPipelineMode(void)
{
    int shotMode = getShotMode();
    EPipelineMode pipelineMode = getPipelineMode();
    int legacyPipeLineMode = LegacyPipelineMode_T::PipelineMode_Capture;
    switch(shotMode)
    {
        default:
            legacyPipeLineMode = (pipelineMode == ePipelineMode_Feature) ?
                LegacyPipelineMode_T::PipelineMode_Feature_Capture :
                LegacyPipelineMode_T::PipelineMode_Capture;
            break;
    }
    return legacyPipeLineMode;
}

MBOOL
MorphoHdrShot::
createPipeline()
{
    CAM_TRACE_CALL();
    FUNC_START;
    LegacyPipelineBuilder::ConfigParams LPBConfigParams;
    LPBConfigParams.mode = getLegacyPipelineMode();
    LPBConfigParams.enableEIS = MFALSE;
    LPBConfigParams.enableLCS = MFALSE;

    sp<LegacyPipelineBuilder> pBuilder = LegacyPipelineBuilder::createInstance(
                                            getOpenId(),
                                            "MorphoHdrShot",
                                            LPBConfigParams);
    CHECK_OBJECT(pBuilder);

    mpImageCallback = new MorphoImageCallback(this, 0);
    CHECK_OBJECT(mpImageCallback);

    sp<BufferCallbackHandler> pCallbackHandler = new BufferCallbackHandler(getOpenId());
    pCallbackHandler->setImageCallback(mpImageCallback);
    mpCallbackHandler = pCallbackHandler;

    sp<StreamBufferProviderFactory> pFactory =
                StreamBufferProviderFactory::createInstance();
    //
    Vector<PipelineImageParam> vImageParam;
    //
    if (getShotMode() == eShotMode_HdrShot) {
        HwInfoHelper helper(getOpenId());
        MINT32 fps = 0;
        MUINT32 pixelMode = 0;
        if (!helper.updateInfos() || !helper.getSensorFps(mu4Scenario, fps) ||
            !helper.queryPixelMode(mu4Scenario, fps, pixelMode)) return MFALSE;
        PipelineSensorParam sensor = {
            .mode = mu4Scenario, .rawType = NSCamShot::ECamShot_RAWTYPE_PURE,
            .size = mSensorSize, .fps = MUINT32(fps), .pixelMode = pixelMode,
            .vhdrMode = SENSOR_VHDR_MODE_NONE
        };
        if (pBuilder->setSrc(sensor) != OK) return MFALSE;
        sp<IScenarioControl> scenario = IScenarioControl::create(getOpenId());
        if (scenario == NULL) return MFALSE;
        IScenarioControl::ControlParam control;
        control.scenario = IScenarioControl::Scenario_Capture;
        control.sensorSize = mSensorSize;
        control.sensorFps = fps;
        scenario->enterScenario(control);
        pBuilder->setScenarioControl(scenario);
        sp<CallbackBufferPool> pool = new CallbackBufferPool(mpInfo_FullRaw);
        if (pool->allocateBuffer(LOG_TAG, mpInfo_FullRaw->getMaxBufNum(),
            mpInfo_FullRaw->getMinInitBufNum()) != OK) return MFALSE;
        pCallbackHandler->setBufferPool(pool);
        pFactory->setImageStreamInfo(mpInfo_FullRaw);
        pFactory->setUsersPool(pool);
        vImageParam.push_back(PipelineImageParam{mpInfo_FullRaw, pFactory->create(), 0});
        MY_LOGI("Morpho HDR source: sensor P1 -> P2 (non-ZSD)");
    } else {
        MY_LOGD("createPipeline for ZSD vendor shot");
        // zsd flow
        sp<IImageStreamInfo> pStreamInfo = mpInfo_FullRaw;
        //
        sp<CallbackBufferPool> pPool = new CallbackBufferPool(pStreamInfo);
        pCallbackHandler->setBufferPool(pPool);
        //
        pFactory->setImageStreamInfo(pStreamInfo);
        pFactory->setUsersPool(
                    pCallbackHandler->queryBufferPool(pStreamInfo->getStreamId())
                );
        PipelineImageParam imgParam = {
            .pInfo     = pStreamInfo,
            .pProvider = pFactory->create(),
            .usage     = 0
        };
        //
        if( OK != pBuilder->setSrc(imgParam) ) {
            MY_LOGE("setSrc failed");
            return MFALSE;
        //
        }
    }
    //
    {
        if( mpInfo_Yuv.get() )
        {
            sp<IImageStreamInfo> pStreamInfo = mpInfo_Yuv;
            //
            sp<CallbackBufferPool> pPool = new CallbackBufferPool(pStreamInfo);
            {
                if (pPool->allocateBuffer(
                                  pStreamInfo->getStreamName(),
                                  pStreamInfo->getMaxBufNum(),
                                  pStreamInfo->getMinInitBufNum()) != OK) return MFALSE;
                pCallbackHandler->setBufferPool(pPool);
            }
            //
            pFactory->setImageStreamInfo(pStreamInfo);
            pFactory->setUsersPool(
                        pCallbackHandler->queryBufferPool(pStreamInfo->getStreamId())
                    );
            //
            PipelineImageParam imgParam = {
                .pInfo     = pStreamInfo,
                .pProvider = pFactory->create(),
                .usage     = 0
            };
            vImageParam.push_back(imgParam);
        }
        //
        if( mpInfo_YuvPostview.get() )
        {
            sp<IImageStreamInfo> pStreamInfo = mpInfo_YuvPostview;
            //
            sp<CallbackBufferPool> pPool = new CallbackBufferPool(pStreamInfo);
            {
                if (pPool->allocateBuffer(
                                  pStreamInfo->getStreamName(),
                                  pStreamInfo->getMaxBufNum(),
                                  pStreamInfo->getMinInitBufNum()) != OK) return MFALSE;
            }
            pCallbackHandler->setBufferPool(pPool);
            //
            pFactory->setImageStreamInfo(pStreamInfo);
            pFactory->setUsersPool(
                        pCallbackHandler->queryBufferPool(pStreamInfo->getStreamId())
                    );
            //
            PipelineImageParam imgParam = {
                .pInfo     = pStreamInfo,
                .pProvider = pFactory->create(),
                .usage     = 0
            };
            vImageParam.push_back(imgParam);
        }
        //
        if( mpInfo_YuvThumbnail.get() )
        {
            sp<IImageStreamInfo> pStreamInfo = mpInfo_YuvThumbnail;
            //
            sp<CallbackBufferPool> pPool = new CallbackBufferPool(pStreamInfo);
            {
                if (pPool->allocateBuffer(
                                  pStreamInfo->getStreamName(),
                                  pStreamInfo->getMaxBufNum(),
                                  pStreamInfo->getMinInitBufNum()) != OK) return MFALSE;
            }
            pCallbackHandler->setBufferPool(pPool);
            //
            pFactory->setImageStreamInfo(pStreamInfo);
            pFactory->setUsersPool(
                        pCallbackHandler->queryBufferPool(pStreamInfo->getStreamId())
                    );
            //
            PipelineImageParam imgParam = {
                .pInfo     = pStreamInfo,
                .pProvider = pFactory->create(),
                .usage     = 0
            };
            vImageParam.push_back(imgParam);
        }
#if 0
        //
        if( mpInfo_Jpeg.get() )
        {
            sp<IImageStreamInfo> pStreamInfo = mpInfo_Jpeg;
            //
            sp<CallbackBufferPool> pPool = new CallbackBufferPool(pStreamInfo);
            {
                if (pPool->allocateBuffer(
                                  pStreamInfo->getStreamName(),
                                  pStreamInfo->getMaxBufNum(),
                                  pStreamInfo->getMinInitBufNum()) != OK) return MFALSE;
            }
            pCallbackHandler->setBufferPool(pPool);
            //
            pFactory->setImageStreamInfo(pStreamInfo);
            pFactory->setUsersPool(
                        pCallbackHandler->queryBufferPool(pStreamInfo->getStreamId())
                    );
            //
            PipelineImageParam imgParam = {
                .pInfo     = pStreamInfo,
                .pProvider = pFactory->create(),
                .usage     = 0
            };
            vImageParam.push_back(imgParam);
        }
#endif
        //
        if( OK != pBuilder->setDst(vImageParam) ) {
            MY_LOGE("setDst failed");
            return MFALSE;
        }
    }
    //
    mpPipeline = pBuilder->create();
    //
    FUNC_END;
    return MTRUE;

}

MBOOL
MorphoHdrShot::
constructCapturePipeline()
{
    CAM_TRACE_CALL();
    sp<StreamBufferProvider> pProvider = mpConsumer.promote();
    CHECK_OBJECT(pProvider);
    mpInfo_FullRaw = pProvider->queryImageStreamInfo();
    mpInfo_ResizedRaw = nullptr;
    //
    MY_LOGD("zsd raw stream %#" PRIxPTR , "(%s) size(%dx%d), fmt 0x%x",
            mpInfo_FullRaw->getStreamId(),
            mpInfo_FullRaw->getStreamName(),
            mpInfo_FullRaw->getImgSize().w,
            mpInfo_FullRaw->getImgSize().h,
            mpInfo_FullRaw->getImgFormat()
           );
    // create new pipeline
    if ( ! createPipeline() ) {
        MY_LOGE("createPipeline failed");
        return MFALSE;
    }
    CHECK_OBJECT(mpPipeline);
    //
    sp<ResultProcessor> pResultProcessor = mpPipeline->getResultProcessor().promote();
    CHECK_OBJECT(pResultProcessor);

    // metadata
    mpMetadataListener = new MorphoMetadataListener(this);
    pResultProcessor->registerListener( 0, 1000, true, mpMetadataListener);

    return MTRUE;
}

status_t
MorphoHdrShot::
getSelectorData(
    IMetadata& rAppSetting,
    IMetadata& rHalSetting,
    android::sp<IImageBuffer>& pBuffer
)
{
    CAM_TRACE_CALL();
    //
    sp<StreamBufferProvider> pConsumer = mpConsumer.promote();
    if(pConsumer == NULL) {
        MY_LOGE("mpConsumer is NULL!");
        return UNKNOWN_ERROR;
    }
    //
    sp< ISelector > pSelector = pConsumer->querySelector();
    if(pSelector == NULL) {
        MY_LOGE("can't find Selector in Consumer");
        return UNKNOWN_ERROR;
    }
    //
    status_t status = OK;
    MINT32 rRequestNo;
    Vector<ISelector::MetaItemSet> rvResultMeta;
    android::sp<IImageBufferHeap> rpHeap;
    status = pSelector->getResult(rRequestNo, rvResultMeta, rpHeap);

    if(status != OK) {
        MY_LOGE("Selector getResult Fail!");
        return UNKNOWN_ERROR;
    }

    if (rpHeap == NULL) return BAD_VALUE;
    bool queued=false;
    std::shared_ptr<void> returnRaw(this, [pSelector,rpHeap,&queued](void*) {
        if (!queued) pSelector->returnBuffer(rpHeap);
    });
    if(rvResultMeta.size() != 2) {
        MY_LOGE("ZsdSelect getResult rvResultMeta != 2");
        return UNKNOWN_ERROR;
    }

    // get app & hal metadata
    if(    rvResultMeta.editItemAt(0).id == eSTREAMID_META_APP_DYNAMIC_P1
        && rvResultMeta.editItemAt(1).id == eSTREAMID_META_HAL_DYNAMIC_P1 )
    {
        rAppSetting  = rvResultMeta.editItemAt(0).meta;
        rHalSetting += rvResultMeta.editItemAt(1).meta;
    }
    else
    if(    rvResultMeta.editItemAt(1).id == eSTREAMID_META_APP_DYNAMIC_P1
        && rvResultMeta.editItemAt(0).id == eSTREAMID_META_HAL_DYNAMIC_P1 )
    {
        rAppSetting  = rvResultMeta.editItemAt(1).meta;
        rHalSetting += rvResultMeta.editItemAt(0).meta;
    }
    else {
        MY_LOGE("Something wrong for selector metadata.");
        return UNKNOWN_ERROR;
    }

    //
    pBuffer = rpHeap->createImageBuffer();
    //
    if(pBuffer == NULL) {
        MY_LOGE("get buffer is NULL!");
        return UNKNOWN_ERROR;
    }

   //update p1 buffer to pipeline pool
    sp<CallbackBufferPool> pPool = mpCallbackHandler->queryBufferPool( eSTREAMID_IMAGE_PIPE_RAW_OPAQUE );
    if( pPool == NULL) {
        MY_LOGE("query Pool Fail!");
        return UNKNOWN_ERROR;
    }
    pPool->addBuffer(pBuffer);
    //
    {
        Mutex::Autolock _l(mResultMetadataSetLock);

        IMetadata resultAppMetadata;
        IMetadata resultHalMetadata;
        IMetadata selectorAppMetadata = rAppSetting;
        mResultMetadataSetMap.add(mCapReqNo,ResultSet_T{mCapReqNo, resultAppMetadata, resultHalMetadata, selectorAppMetadata, pBuffer});
        queued=true;
    }
    sp<TimestampProcessor> pTimestampProcessor = mpPipeline->getTimestampProcessor().promote();
    if (pTimestampProcessor == nullptr) return UNKNOWN_ERROR;
    pTimestampProcessor->onResultReceived(mCapReqNo, eSTREAMID_META_APP_DYNAMIC_P1,
                                         MFALSE, rAppSetting);


    return OK;
}

MERROR
MorphoHdrShot::
submitCaptureSetting(
    IMetadata appSetting,
    IMetadata halSetting
)
{

    IMetadata::IEntry entry(MTK_HAL_REQUEST_SENSOR_SIZE);
    entry.push_back(mSensorSize, Type2Type< MSize >());
    halSetting.update(entry.tag(), entry);
    //
    ILegacyPipeline::ResultSet resultSet;
    {
        Mutex::Autolock _l(mResultMetadataSetLock);
        resultSet.add(eSTREAMID_META_APP_DYNAMIC_P1, mResultMetadataSetMap.editValueFor(mCapReqNo).selectorAppMetadata);
    }
    // submit setting to capture pipeline
    MY_LOGD("submitSetting %d",mCapReqNo);
    if( OK != mpPipeline->submitSetting(
                mCapReqNo,
                appSetting,
                halSetting,
                &resultSet
                )
      )
    {
        MY_LOGE("submitRequest failed");
        return UNKNOWN_ERROR;
    }

    return OK;
}

MVOID
MorphoHdrShot::
beginCapture(
    MINT32 rAllocateCount
)
{
    CAM_TRACE_CALL();
    //
    mu4Scenario = SENSOR_SCENARIO_ID_NORMAL_CAPTURE;
    mu4Bitdepth = 10;
    //
     HwInfoHelper helper(getOpenId());
     if( ! helper.updateInfos() ) {
         MY_LOGE("cannot properly update infos");
         mpConsumer.clear(); return;
     }
     if( ! helper.getSensorSize( mu4Scenario, mSensorSize) ) {
         MY_LOGE("cannot get params about sensor");
         mpConsumer.clear(); return;
     }
     //
     mJpegsize      = (mShotParam.mu4Transform & eTransform_ROT_90) ?
         MSize(mShotParam.mi4PictureHeight, mShotParam.mi4PictureWidth):
         MSize(mShotParam.mi4PictureWidth, mShotParam.mi4PictureHeight);
    //
    mpConsumer = IResourceContainer::getInstance(getOpenId())->queryConsumer( eSTREAMID_IMAGE_PIPE_RAW_OPAQUE );
    MY_LOGD("Query Consumer OpenID(%d) StreamID(%d)", getOpenId(), eSTREAMID_IMAGE_PIPE_RAW_OPAQUE);
    sp<StreamBufferProvider> pProvider = mpConsumer.promote();
    if( pProvider == NULL) {
        MY_LOGE("can't find StreamBufferProvider in ConsumerContainer");
        return;
    }
    //
    sp<IImageStreamInfo> pInfo = pProvider->queryImageStreamInfo();
    if (pInfo == NULL) { mpConsumer.clear(); return; }
    pProvider->updateBufferCount("MorphoHdrShot", pInfo->getMaxBufNum() + rAllocateCount);
}

MVOID
MorphoHdrShot::
endCapture()
{
    // 1. change to ZSD selector
    sp<StreamBufferProvider> pConsumer = mpConsumer.promote();
    if(pConsumer != NULL) {
        sp<ZsdSelector> pSelector = new ZsdSelector();
        pConsumer->setSelector(pSelector);
    }
    //
    {
        Mutex::Autolock job(mEncJobLock);
        while (true) {
            { Mutex::Autolock results(mResultMetadataSetLock);
              if (mResultMetadataSetMap.isEmpty()) break; }
            if (mEncDoneCond.waitRelative(mEncJobLock, 60000000000LL) != OK) break;
        }
    }
    //
    // Futures are consumed by onCmd_capture after completion.

    // 2. wait pipeline done
    if (mpPipeline != NULL) mpPipeline->waitUntilDrained();
}

MVOID MorphoHdrShot::decideSettingType(MINT32& type) {
    type = SETTING_HDR;
    auto remap = [](int v) { return v == -6 ? -5 : v == -1 ? -2 : v == 1 ? 2 : v == 6 ? 5 : v; };
    mLowEV = remap(-(mCaptureOptions % 10));
    mHighEV = remap(mCaptureOptions / 10);
    mExposureEV[0] = 0; mFrameCount = 1;
    if (mLowEV) mExposureEV[mFrameCount++] = mLowEV;
    if (mHighEV) mExposureEV[mFrameCount++] = mHighEV;
    if (mFrameCount == 1) {
        mLowEV = -3; mHighEV = 3; mExposureEV[1] = -3; mExposureEV[2] = 3; mFrameCount = 3;
    }
}

MERROR
MorphoHdrShot::
updateCaptureParams(
    MINT32 shotCount,
    Vector<CaptureParam_T>& vHdrCaptureParams
)
{
    if (shotCount < 1 || shotCount > 3) return BAD_VALUE;
    IHal3A *hal3A = IHal3A::createInstance(
                    IHal3A::E_Camera_3, getOpenId(), LOG_TAG);
    //
    if (!hal3A) return NO_INIT;
    std::shared_ptr<void> release3A(hal3A, [hal3A](void*) { hal3A->destroyInstance(LOG_TAG); });
    ExpSettingParam_T rExpSetting = {};
    if (hal3A->send3ACtrl(E3ACtrl_GetExposureInfo,
        reinterpret_cast<MINTPTR>(&rExpSetting),0) < 0) return BAD_VALUE;
    CaptureParam_T tmpCap3AParam = {};
    if (hal3A->send3ACtrl(E3ACtrl_GetExposureParam,
        reinterpret_cast<MINTPTR>(&tmpCap3AParam),0) < 0) return BAD_VALUE;
    //
    MUINT32 delayedFrames = 0;
    if (hal3A->send3ACtrl(E3ACtrl_GetCaptureDelayFrame,
        reinterpret_cast<MINTPTR>(&delayedFrames),0) < 0 || delayedFrames > 64) return BAD_VALUE;
    //
    for (MINT32 i = 0; i < shotCount; i++)
    {
        // copy original capture parameter
        CaptureParam_T modifiedCap3AParam = tmpCap3AParam;

        float ev = float(double(mExposureEV[i]) / 3.0);
        ev = fmaxf(-1.5f, fminf(1.5f, ev));
        const double scaled = double(float(tmpCap3AParam.u4Eposuretime) * float(pow(2.0, double(ev))));
        modifiedCap3AParam.u4Eposuretime = scaled >= UINT_MAX ? UINT_MAX : MUINT32(scaled);
        modifiedCap3AParam.u4AfeGain      = tmpCap3AParam.u4AfeGain;
        //
        modifiedCap3AParam.u4IspGain      = 1024; // fix ISP gain to 1x
        modifiedCap3AParam.u4FlareOffset  = tmpCap3AParam.u4FlareOffset;
        MY_LOGD_IF( 1, "Modified ExposureParam[%d] w/ Exp(%d) Gain(%d)",
                    i, modifiedCap3AParam.u4Eposuretime, modifiedCap3AParam.u4AfeGain);
        vHdrCaptureParams.push_back(modifiedCap3AParam);
    }
    release3A.reset();
    // Nikel stock appends unchanged exposure settings for delayed frames.
    for (MUINT32 i = 0; i < delayedFrames; ++i)
    {
        vHdrCaptureParams.push_back(tmpCap3AParam);
    }
    //
    return OK;
}

MBOOL
MorphoHdrShot::
applyRawBufferSettings(
    Vector< SettingSet > vSettings,
    MINT32 shotCount
)
{
    MY_LOGD("Apply user's setting.");
    //
    sp<StreamBufferProvider> pProvider = mpConsumer.promote();
    if(pProvider == NULL) {
        MY_LOGE("pProvider is NULL!");
        return MFALSE;
    }
    //
    sp<IFeatureFlowControl> pFeatureFlowControl = IResourceContainer::getInstance(getOpenId())->queryFeatureFlowControl();
    if(pFeatureFlowControl == NULL) {
        MY_LOGE("IFeatureFlowControl is NULL!");
        return MFALSE;
    }
    //
    HwInfoHelper helper(getOpenId());
    MSize sensorSize;
    if( ! helper.updateInfos() ) {
        MY_LOGE("cannot properly update infos!");
        return MFALSE;
    }
    //
    if( ! helper.getSensorSize( mu4Scenario, sensorSize) ) {
        MY_LOGE("cannot get params about sensor!");
        return MFALSE;
    }
    MY_LOGD("sensorMode(%d), sensorSize(%d,%d)", mu4Scenario, sensorSize.w, sensorSize.h);
    //
    for ( size_t i = 0; i < vSettings.size(); ++i ) {
        IMetadata::IEntry entry(MTK_HAL_REQUEST_SENSOR_SIZE);
        entry.push_back(sensorSize, Type2Type< MSize >());
        vSettings.editItemAt(i).halSetting.update(entry.tag(), entry);
    }
    //
    BufferList           vDstStreams;
    Vector< MINT32 >     vRequestNo;

    vDstStreams.push_back(BufferSet{eSTREAMID_IMAGE_PIPE_RAW_OPAQUE, true});
    //prepare_stream(vDstStreams, eSTREAMID_IMAGE_PIPE_RAW_RESIZER, false);
    //prepare_stream(vDstStreams, eSTREAMID_IMAGE_PIPE_YUV_00,      false);

    if( OK != pFeatureFlowControl->submitRequest(
                vSettings,
                vDstStreams,
                vRequestNo
                )
      )
    {
        MY_LOGE("submitRequest failed");
        return MFALSE;
    }
    //

    // Only select requested output frames, excluding trailing delay requests.
    // Keep the stock size_t comparison (including its negative-count behavior).
    Vector<MINT32> vSelectedRequestNo;
    if (vRequestNo.size() > static_cast<size_t>(shotCount))
    {
        for (MINT32 i = 0; i < shotCount; ++i)
        {
            vSelectedRequestNo.push_back(vRequestNo[i]);
        }
    }
    else
    {
        vSelectedRequestNo = vRequestNo;
    }
    sp<ZsdRequestSelector> pSelector = new ZsdRequestSelector();
    pSelector->setWaitRequestNo(vSelectedRequestNo);
    status_t status = pProvider->setSelector(pSelector);
    if(status != OK)
    {
        MY_LOGE("change to ZSD Flash selector Fail!");
        return MFALSE;
    }
    MY_LOGD("change to ZSD Flash selector");
    //
    return MTRUE;
}

bool
MorphoHdrShot::
onCmd_capture()
{
    CAM_TRACE_NAME("Zsd vendor Capture");
    if (getShotMode() == eShotMode_HdrShot) return captureFromSensor();

    // TODO: decide different shot. Ex. zsh with flash light, HDR..
    MINT32 type;
    decideSettingType(type);

    // prepare necessary setting for capture
    // 1. get sensor size
    // 2. get streamBufferProvider
    // 3. runtime allocate full raw buffer [optional]
    // TODO
    MINT32 runtimeAllocateCount = 0;
    std::shared_ptr<void> cleanup(this, [this](void*) {
        if (mpPipeline != NULL) mpPipeline->waitUntilDrainedAndFlush();
        for (auto& task : mvFutures) if (task.valid()) task.wait();
        mvFutures.clear();
        finishCapture();
        sp<StreamBufferProvider> provider=mpConsumer.promote();
        if (provider != NULL) provider->setSelector(new ZsdSelector());
        mEncJob.clear();
    });
    mEncJob.clear();
    beginCapture( runtimeAllocateCount );
    if (mpConsumer.promote() == NULL) return false;
    //
    // decide raw buffer source & count
    // TODO: add different setting here [optional]
    MINT32 shotCount = mFrameCount;
    if (shotCount < 1 || shotCount > 3) return false;
    MINT32 YuvBufferCount = shotCount;
    Vector<NS3Av3::CaptureParam_T> vHdrCaptureParams;
    mEncJob.setSourceCnt(shotCount);
    {
        MBOOL res = MTRUE;
        //
        Vector< SettingSet > vSettings;
        switch(type) {
            // zsd + flash light
            case SETTING_FLASH_ACQUIRE:
                shotCount = 1;
                mEncJob.setSourceCnt(shotCount);
                //
                vSettings.push_back(
                    SettingSet{
                        .appSetting = mShotParam.mAppSetting,
                        .halSetting = mShotParam.mHalSetting
                    }
                );
                //
                // submit to zsd preview pipeline
                res = applyRawBufferSettings( vSettings, shotCount );
                break;
            case SETTING_HDR:
                {
                    static_assert(sizeof(NS3Av3::CaptureParam_T) == 36,
                                  "Nikel stock exposure packet size");
                    static_assert(MTK_3A_AE_CAP_PARAM == 0x30002 &&
                                  MTK_FOCUS_PAUSE == 0x3000c &&
                                  MTK_CONTROL_SCENE_MODE == 0x10010 &&
                                  MTK_CONTROL_SCENE_MODE_HDR == 18,
                                  "Nikel stock HDR request tags");
                    if (updateCaptureParams(shotCount, vHdrCaptureParams) != OK) return false;
                    // Delay requests restore exposure; they are not output images.
                    mEncJob.setSourceCnt(shotCount);
                    for (size_t i = 0; i < vHdrCaptureParams.size(); ++i)
                    {
                        IMetadata appSetting = mShotParam.mAppSetting;
                        IMetadata halSetting = mShotParam.mHalSetting;
                        IMetadata::Memory capParams;
                        capParams.resize(sizeof(NS3Av3::CaptureParam_T));
                        memcpy(capParams.editArray(), &vHdrCaptureParams[i],
                               sizeof(NS3Av3::CaptureParam_T));
                        IMetadata::IEntry exposure(MTK_3A_AE_CAP_PARAM);
                        exposure.push_back(capParams, Type2Type<IMetadata::Memory>());
                        halSetting.update(exposure.tag(), exposure);
                        IMetadata::IEntry focus(MTK_FOCUS_PAUSE);
                        focus.push_back(i == 0 ? MUINT8(0) : MUINT8(1), Type2Type<MUINT8>());
                        halSetting.update(focus.tag(), focus);
                        IMetadata::IEntry scene(MTK_CONTROL_SCENE_MODE);
                        scene.push_back(MUINT8(MTK_CONTROL_SCENE_MODE_HDR), Type2Type<MUINT8>());
                        appSetting.update(scene.tag(), scene);
                        vSettings.push_back(SettingSet{appSetting, halSetting});
                        // Stock submits each growing prefix, then keeps the last result.
                        res = applyRawBufferSettings(vSettings, shotCount);
                    }
                } break;
            // default zsd flow
            default:
                break;
        }

        if(res == MFALSE){
            MY_LOGE("applySettings Fail!");
            return MFALSE;
        }
        //
    }
    //
// Main NV21 and thumbnail YUY2 streams are prepared by createStreams.
    if ( ! createStreams(YuvBufferCount) ) {
        MY_LOGE("createStreams failed");
        return MFALSE;
    }
// Allocate the JPEG destination before submitting RAW frames.
    mpJpegPool = new BufferPoolImp(mpInfo_Jpeg);
    if (mpJpegPool->allocateBuffer(LOG_TAG, mpInfo_Jpeg->getMaxBufNum(),
        mpInfo_Jpeg->getMinInitBufNum()) != OK) return false;

    if (!constructCapturePipeline()) return false;

    // get multiple raw buffer and send to capture pipeline
    for ( size_t i = 0; i < shotCount; ++i ) {
        // get Selector Data (buffer & metadata)
        status_t status = OK;
        android::sp<IImageBuffer> pBuf = NULL; // full raw buffer
        IMetadata selectorAppMetadata; // app setting for this raw buffer. Ex.3A infomation
        status = getSelectorData(
                    selectorAppMetadata,
                    mShotParam.mHalSetting,
                    pBuf
                );
        if( status != OK ) {
            MY_LOGE("GetSelectorData Fail!");
            return MFALSE;
        }
        //
        // TODO: modify capture setting here! [optional] ex. diff EV
        IMetadata appSetting = mShotParam.mAppSetting;
        IMetadata halSetting = mShotParam.mHalSetting;


        // submit setting to capture pipeline
        if (OK != submitCaptureSetting(appSetting, halSetting) ) {
            MY_LOGE("Submit capture setting fail.");
            return MFALSE;
        }
        //
        mCapReqNo++;
    }

    // 1. wait pipeline done
    // 2. set selector back to default zsd selector
    // 3. set full raw buffer count back to normal
    endCapture();
    if (mvFutures.empty()) return false;
    for (auto& task : mvFutures) if (task.valid() && task.get() != OK) return false;
    mvFutures.clear();
    //
    return MTRUE;
}



bool MorphoHdrShot::captureFromSensor() {
    // No ZSD consumer or preview flow is alive after normal capture stops preview.
    // Build a real P1/P2 sensor pipeline, retaining the same Morpho/EXIF stage.
    std::shared_ptr<void> cleanup(this, [this](void*) {
        if (mpPipeline != NULL) mpPipeline->waitUntilDrainedAndFlush();
        for (auto& task : mvFutures) if (task.valid()) task.wait();
        mvFutures.clear();
        finishCapture();
        mEncJob.clear();
        mpPipeline.clear();
        mpConsumer.clear();
    });
    mEncJob.clear();
    mpConsumer.clear();
    mCapReqNo = 0;
    MINT32 type;
    decideSettingType(type);
    if (mFrameCount < 1 || mFrameCount > 3) return false;
    mu4Scenario = SENSOR_SCENARIO_ID_NORMAL_CAPTURE;
    mu4Bitdepth = 10;
    mJpegsize = (mShotParam.mu4Transform & eTransform_ROT_90) ?
        MSize(mShotParam.mi4PictureHeight, mShotParam.mi4PictureWidth) :
        MSize(mShotParam.mi4PictureWidth, mShotParam.mi4PictureHeight);
    HwInfoHelper helper(getOpenId());
    MINT32 fps = 0, format = 0;
    MUINT32 pixelMode = 0;
    if (!helper.updateInfos() || !helper.getSensorSize(mu4Scenario, mSensorSize) ||
        !helper.getSensorFps(mu4Scenario, fps) ||
        !helper.queryPixelMode(mu4Scenario, fps, pixelMode)) return false;
    MSize rawSize = mSensorSize;
    size_t stride = 0;
    if (!helper.getImgoFmt(mu4Bitdepth, format) ||
        !helper.alignPass1HwLimitation(pixelMode, format, true, rawSize, stride)) return false;
    mpInfo_FullRaw = createRawImageStreamInfo("MorphoHdrShot:SensorRaw",
        eSTREAMID_IMAGE_PIPE_RAW_OPAQUE, eSTREAMTYPE_IMAGE_INOUT, mFrameCount, 1,
        eBUFFER_USAGE_SW_READ_OFTEN | eBUFFER_USAGE_HW_CAMERA_READWRITE,
        format, rawSize, stride);
    mpInfo_ResizedRaw = NULL;
    if (mpInfo_FullRaw == NULL || !createStreams(mFrameCount)) return false;
    mpJpegPool = new BufferPoolImp(mpInfo_Jpeg);
    if (mpJpegPool->allocateBuffer(LOG_TAG, mpInfo_Jpeg->getMaxBufNum(),
        mpInfo_Jpeg->getMinInitBufNum()) != OK) return false;
    Vector<CaptureParam_T> exposures;
    // Query before building P1, whose 3A initialization changes live AE state.
    if (updateCaptureParams(mFrameCount, exposures) != OK ||
        exposures.size() < size_t(mFrameCount)) return false;
    mEncJob.setSourceCnt(mFrameCount);
    if (!createPipeline() || mpPipeline == NULL) return false;
    sp<ResultProcessor> processor = mpPipeline->getResultProcessor().promote();
    if (processor == NULL) return false;
    mpMetadataListener = new MorphoMetadataListener(this);
    processor->registerListener(0, mFrameCount, true, mpMetadataListener);
    // Register every expected frame before submitting any asynchronous work.
    {
        Mutex::Autolock lock(mResultMetadataSetLock);
        for (MINT32 i = 0; i < mFrameCount; ++i) {
            ResultSet_T result;
            result.requestNo = i;
            mResultMetadataSetMap.add(i, result);
        }
    }
    for (MINT32 i = 0; i < mFrameCount; ++i) {
        IMetadata app = mShotParam.mAppSetting;
        IMetadata hal = mShotParam.mHalSetting;
        IMetadata::Memory bytes;
        bytes.resize(sizeof(CaptureParam_T));
        memcpy(bytes.editArray(), &exposures[i], sizeof(CaptureParam_T));
        IMetadata::IEntry exposure(MTK_3A_AE_CAP_PARAM);
        exposure.push_back(bytes, Type2Type<IMetadata::Memory>());
        hal.update(exposure.tag(), exposure);
        IMetadata::IEntry sensorSize(MTK_HAL_REQUEST_SENSOR_SIZE);
        sensorSize.push_back(mSensorSize, Type2Type<MSize>());
        hal.update(sensorSize.tag(), sensorSize);
        if (mpPipeline->submitSetting(i, app, hal) != OK) return false;
        ++mCapReqNo;
    }
    endCapture();
    if (mvFutures.empty()) return false;
    bool ok = true;
    for (auto& task : mvFutures) if (task.valid() && task.get() != OK) ok = false;
    mvFutures.clear();
    return ok;
}

MVOID MorphoHdrShot::finishCapture() {
    std::vector<sp<IImageBuffer> > pending;
    {
        Mutex::Autolock job(mEncJobLock);
        {
            Mutex::Autolock results(mResultMetadataSetLock);
            for (size_t i=0; i<mResultMetadataSetMap.size(); ++i)
                if (mResultMetadataSetMap[i].selectorGetBuf != NULL)
                    pending.push_back(mResultMetadataSetMap[i].selectorGetBuf);
            mResultMetadataSetMap.clear();
        }
        mEncJob.setSourceCnt(0);
        mEncDoneCond.broadcast();
    }
    sp<StreamBufferProvider> provider = mpConsumer.promote();
    sp<ISelector> selector = provider != NULL ? provider->querySelector() : NULL;
    if (selector != NULL)
        for (size_t i=0; i<pending.size(); ++i) selector->returnBuffer(pending[i]->getImageBufferHeap());
}
MVOID MorphoHdrShot::onMetaReceived(MUINT32 requestNo, StreamId_T streamId,
                           MBOOL errorResult, IMetadata const result) {
    if (getShotMode() == eShotMode_HdrShot && streamId == eSTREAMID_META_APP_DYNAMIC_P1) {
        Mutex::Autolock job(mEncJobLock);
        if (!mEncJob.mSrcCnt || !mvFutures.empty()) return;
        Mutex::Autolock lock(mResultMetadataSetLock);
        if (!errorResult && mResultMetadataSetMap.indexOfKey(requestNo) >= 0)
            mResultMetadataSetMap.editValueFor(requestNo).selectorAppMetadata = result;
        return;
    }
    if (streamId != eSTREAMID_META_HAL_DYNAMIC_P2 && streamId != eSTREAMID_META_APP_DYNAMIC_P2) return;
    {
        // Same job -> results lock order as completion. Check membership while
        // holding the job lock: a late callback must not repopulate EncJob.
        Mutex::Autolock job(mEncJobLock);
        if (!mEncJob.mSrcCnt || !mvFutures.empty()) return;
        IMetadata app;
        {
            Mutex::Autolock lock(mResultMetadataSetLock);
            if (mResultMetadataSetMap.indexOfKey(requestNo) < 0) return;
            if (!errorResult) {
                ResultSet_T& set=mResultMetadataSetMap.editValueFor(requestNo);
                if (streamId == eSTREAMID_META_HAL_DYNAMIC_P2) set.halResultMetadata=result;
                else {
                    set.appResultMetadata += result;
                    app=set.selectorAppMetadata; app+=set.appResultMetadata;
                }
            }
        }
        if (!errorResult) {
            mEncJob.add(requestNo, streamId == eSTREAMID_META_HAL_DYNAMIC_P2 ?
                EncJob::STREAM_HAL_META : EncJob::STREAM_APP_META,
                streamId == eSTREAMID_META_HAL_DYNAMIC_P2 ? result : app);
            checkStreamAndEncodeLocked(requestNo);
            return;
        }
        // Abort readiness before dropping the lock, then return pending RAW.
        mEncJob.setSourceCnt(0);
    }
    finishCapture();
}
MVOID MorphoHdrShot::onDataReceived(MUINT32 requestNo, StreamId_T streamId, sp<IImageBuffer>& buffer) {
    if (streamId != eSTREAMID_IMAGE_PIPE_YUV_JPEG && streamId != eSTREAMID_IMAGE_PIPE_YUV_THUMBNAIL) return;
    sp<IImageBuffer> raw;
    {
        Mutex::Autolock job(mEncJobLock);
        if (!mEncJob.mSrcCnt || !mvFutures.empty()) return;
        Mutex::Autolock lock(mResultMetadataSetLock);
        if (mResultMetadataSetMap.indexOfKey(requestNo) < 0) return;
        if (streamId == eSTREAMID_IMAGE_PIPE_YUV_JPEG) {
            raw=mResultMetadataSetMap.valueFor(requestNo).selectorGetBuf;
            mResultMetadataSetMap.editValueFor(requestNo).selectorGetBuf=NULL;
        }
    }
    // Calling the selector outside our locks avoids callback reentrancy deadlock.
    if (raw != NULL) {
        sp<StreamBufferProvider> provider=mpConsumer.promote();
        sp<ISelector> selector=provider != NULL ? provider->querySelector() : NULL;
        if (selector != NULL) selector->returnBuffer(raw->getImageBufferHeap());
    }
    {
        Mutex::Autolock job(mEncJobLock);
        if (!mEncJob.mSrcCnt || !mvFutures.empty()) return;
        { Mutex::Autolock lock(mResultMetadataSetLock);
          if (mResultMetadataSetMap.indexOfKey(requestNo) < 0) return; }
        if (buffer != NULL) {
            mEncJob.add(requestNo, streamId == eSTREAMID_IMAGE_PIPE_YUV_JPEG ?
                EncJob::STREAM_IMAGE_MAIN : EncJob::STREAM_IMAGE_THUMB, buffer);
            checkStreamAndEncodeLocked(requestNo);
            return;
        }
        mEncJob.setSourceCnt(0);
    }
    finishCapture();
}
MERROR MorphoHdrShot::checkStreamAndEncodeLocked(MUINT32 const) {
    if (!mvFutures.empty() || !mEncJob.isReady()) return NAME_NOT_FOUND;
    mvFutures.push_back(std::async(std::launch::async, [this]() -> MERROR {
        // Completion is unconditional, including all algorithm/encoder failures.
        std::shared_ptr<void> completion(this, [this](void*) { finishCapture(); });
        MERROR err=postProcessing();
        if (err != OK) return err;
        sp<IImageBufferHeap> dst;
        MUINT32 transform=0;
        err=mpJpegPool->acquireFromPool(LOG_TAG, 0, dst, transform);
        if (err != OK || dst == NULL) return err != OK ? err : NO_MEMORY;
        // The pool owns a normal sp; do not manually decStrong an unowned reference.
        std::shared_ptr<void> release(this, [this, dst](void*) {
            mpJpegPool->releaseToPool(LOG_TAG, 0, dst, 0, false);
        });
        mEncJob.setTarget(dst);
        sp<ExifJpegUtils> encoder=ExifJpegUtils::createInstance(getOpenId(),
            mEncJob.HalMetadata, mEncJob.AppMetadata, dst, mEncJob.pSrc_main, mEncJob.pSrc_thumbnail);
        if (encoder == NULL) return NO_MEMORY;
        err=encoder->execute();
        if (err != OK) return err;
        sp<IImageBuffer> jpeg=dst->createImageBuffer();
        return handleJpegData(jpeg.get()) ? OK : BAD_VALUE;
    }));
    return OK;
}
MBOOL MorphoHdrShot::handlePostViewData(MUINT8* const, MUINT32 const) { return MTRUE; }
MBOOL MorphoHdrShot::handleJpegData(IImageBuffer* jpeg) {
    if (!jpeg || mpShotCallback == NULL || !jpeg->lockBuf(LOG_TAG, eBUFFER_USAGE_SW_READ_MASK)) return MFALSE;
    const size_t size=jpeg->getBitstreamSize();
    const uint8_t* data=reinterpret_cast<const uint8_t*>(jpeg->getBufVA(0));
    if (!data || !size || size > jpeg->getBufSizeInBytes(0)) {
        jpeg->unlockBuf(LOG_TAG); return MFALSE;
    }
    mpShotCallback->onCB_Shutter(true,0);
    mpShotCallback->onCB_RawImage(0,0,NULL);
    mpShotCallback->onCB_CompressedImage_packed(0,size,data,0,true);
    jpeg->unlockBuf(LOG_TAG);
    return MTRUE;
}


MBOOL MorphoHdrShot::CDPResize_simple(IImageBuffer* src, IImageBuffer* dst, MUINT32 transform) {
    if (!src || !dst) return MFALSE;
    using NSCam::NSIoPipe::NSSImager::ISImager;
    ISImager* imager=ISImager::createInstance(src);
    if (!imager) return MFALSE;
    const MBOOL ok=imager->setTransform(transform) && imager->setTargetImgBuffer(dst) && imager->execute();
    imager->destroyInstance();
    return ok;
}
MBOOL MorphoHdrShot::CDPResize(IImageBuffer* src, IImageBuffer* dst, MUINT32 transform) {
    if (!src || !dst) return MFALSE;
    MSize a=src->getImgSize(), b=dst->getImgSize();
    if (a.w <= 0 || a.h <= 0 || b.w <= 0 || b.h <= 0) return MFALSE;
    // Stock uses locked ImageBufferUtils intermediates when upscaling >32x.
    // Apply rotation only on the final pass, preserving NV21 until conversion.
    sp<IImageBuffer> intermediate;
    std::shared_ptr<void> cleanup(this, [&intermediate](void*) {
        if (intermediate != NULL) ImageBufferUtils::getInstance().deallocBuffer(intermediate);
    });
    while (int64_t(b.w)>int64_t(a.w)*32 || int64_t(b.h)>int64_t(a.h)*32) {
        MSize next(int64_t(b.w)>int64_t(a.w)*32 ? a.w*32 : b.w,
                   int64_t(b.h)>int64_t(a.h)*32 ? a.h*32 : b.h);
        next.w=(next.w+1)&~1; next.h=(next.h+1)&~1;
        sp<IImageBuffer> tmp;
        if (!ImageBufferUtils::getInstance().allocBuffer(tmp,next.w,next.h,src->getImgFormat())) return MFALSE;
        if (!CDPResize_simple(src,tmp.get(),0)) {
            ImageBufferUtils::getInstance().deallocBuffer(tmp); return MFALSE;
        }
        if (intermediate != NULL) ImageBufferUtils::getInstance().deallocBuffer(intermediate);
        intermediate=tmp; src=intermediate.get(); a=next;
    }
    return CDPResize_simple(src,dst,transform);
}
MERROR MorphoHdrShot::postProcessing() {
    const int count=mFrameCount;
    if (count < 2 || count > 3 || mEncJob.mvSource.size() != size_t(count)) return BAD_VALUE;
    mEncJob.HalMetadata=mEncJob.mvSource[0].HalMetadata;
    mEncJob.AppMetadata=mEncJob.mvSource[0].AppMetadata;
    mEncJob.pSrc_main=mEncJob.mvSource[0].pSrc_main;
    mEncJob.pSrc_thumbnail=mEncJob.mvSource[0].pSrc_thumbnail;
    const MSize size=mJpegsize;
    size_t y=0, bytes=0;
    if (!nikel_morpho::imageBytes(size.w,size.h,y,bytes)) return BAD_VALUE;
    std::vector<uint8_t> frames[3];
    uint8_t* packed[3]={NULL,NULL,NULL};
    for (int i=0; i<count; ++i) {
        IImageBuffer* src=mEncJob.mvSource[i].pSrc_main.get();
        if (!src || src->getImgFormat()!=eImgFmt_NV21 || src->getPlaneCount()!=2 ||
            src->getImgSize()!=size) return BAD_VALUE;
        frames[i].resize(bytes); packed[i]=frames[i].data();
        if (!src->lockBuf(LOG_TAG,eBUFFER_USAGE_SW_READ_MASK)) return BAD_VALUE;
        bool ok=nikel_morpho::copyRows(packed[i],y,size.w,
            reinterpret_cast<const uint8_t*>(src->getBufVA(0)),src->getBufSizeInBytes(0),src->getBufStridesInBytes(0),size.w,size.h) &&
            nikel_morpho::copyRows(packed[i]+y,bytes-y,size.w,
            reinterpret_cast<const uint8_t*>(src->getBufVA(1)),src->getBufSizeInBytes(1),src->getBufStridesInBytes(1),size.w,size.h/2);
        src->unlockBuf(LOG_TAG);
        if (!ok) return BAD_VALUE;
    }
    const int backendResult = HDR_Function(count,packed[0],packed[1],packed[2],size.h,size.w);
    MY_LOGI("Morpho HDR backend: frames=%d result=%d size=%dx%d", count, backendResult, size.w, size.h);
    if (backendResult != 1) return BAD_VALUE;
    IImageBuffer* dst=mEncJob.pSrc_main.get();
    if (!dst->lockBuf(LOG_TAG,eBUFFER_USAGE_SW_WRITE_MASK)) return BAD_VALUE;
    bool ok=nikel_morpho::copyRows(reinterpret_cast<uint8_t*>(dst->getBufVA(0)),
        dst->getBufSizeInBytes(0),dst->getBufStridesInBytes(0),packed[0],y,size.w,size.w,size.h) &&
        nikel_morpho::copyRows(reinterpret_cast<uint8_t*>(dst->getBufVA(1)),
        dst->getBufSizeInBytes(1),dst->getBufStridesInBytes(1),packed[0]+y,bytes-y,size.w,size.w,size.h/2);
    dst->unlockBuf(LOG_TAG);
    if (!ok) return BAD_VALUE;
    IImageBuffer* thumb=mEncJob.pSrc_thumbnail.get();
    if (!thumb || !dst->lockBuf(LOG_TAG,eBUFFER_USAGE_SW_READ_MASK | eBUFFER_USAGE_HW_CAMERA_READ)) return BAD_VALUE;
    if (!thumb->lockBuf(LOG_TAG,eBUFFER_USAGE_SW_WRITE_MASK | eBUFFER_USAGE_HW_CAMERA_WRITE)) {
        dst->unlockBuf(LOG_TAG); return BAD_VALUE;
    }
    ok=CDPResize(dst,thumb,0);
    thumb->unlockBuf(LOG_TAG); dst->unlockBuf(LOG_TAG);
    return ok ? OK : BAD_VALUE;
}
