#pragma once
#include "Callbacks.h"
namespace android { namespace NSShot {
class MorphoHhtShot
    : public ImpShot
    , public MorphoCallbackListener
{
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  Interfaces.
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
public:     ////                    Instantiation.
    virtual                         ~MorphoHhtShot();
                                    MorphoHhtShot(
                                        char const*const pszShotName,
                                        uint32_t const u4ShotMode,
                                        int32_t const i4OpenId,
                                        int frameCount, int tuningLevel, int profile
                                    );

public:     ////                    Operations.

    //  This function is invoked when this object is firstly created.
    //  All resources can be allocated here.
    virtual bool                    onCreate();

    //  This function is invoked when this object is ready to destryoed in the
    //  destructor. All resources must be released before this returns.
    virtual void                    onDestroy();

    virtual bool                    sendCommand(
                                        uint32_t const  cmd,
                                        MUINTPTR const  arg1,
                                        uint32_t const  arg2,
                                        uint32_t const  arg3 = 0
                                    );

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  Implementations.
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
protected:  ////                    Operations.
    virtual bool                    onCmd_reset();
    virtual bool                    onCmd_capture();
    virtual void                    onCmd_cancel();


protected:  //// handle data
    MBOOL           handlePostViewData(MUINT8* const puBuf, MUINT32 const u4Size);
    MBOOL           handleJpegData(IImageBuffer* pJpeg);
    MERROR          checkStreamAndEncodeLocked(MUINT32 const requestNo);
    MERROR          postProcessing();
    MVOID           finishCapture();
    MBOOL CDPResize(IImageBuffer*, IImageBuffer*, MUINT32);
    MBOOL CDPResize_simple(IImageBuffer*, IImageBuffer*, MUINT32);

protected:  //// handle setting
    enum SettingType{
        SETTING_NONE,
        SETTING_FLASH_ACQUIRE,
        SETTING_HDR
    };

    MVOID           decideSettingType( MINT32& type );
    MBOOL           applyRawBufferSettings( Vector< SettingSet > vSettings, MINT32 shotCount );
    MERROR          updateCaptureParams(
                        MINT32 shotCount,
                        Vector<NS3Av3::CaptureParam_T>& vHdrCaptureParams
                    );

protected:
    MVOID           beginCapture( MINT32 rAllocateCount );
    MVOID           endCapture();
    MBOOL           constructCapturePipeline();
    MBOOL           createPipeline();
    MERROR          submitCaptureSetting(
                        IMetadata appSetting,
                        IMetadata halSetting
                    );


protected:
    MBOOL           createStreams( MINT32 aBufferCount );
    MINT            getLegacyPipelineMode(void);
    status_t        getSelectorData(IMetadata& rAppSetting,
                                         IMetadata& rHalSetting,
                                         android::sp<IImageBuffer>& pBuffer);

public:     //// interface of CallbackListener
    virtual MVOID   onMetaReceived(
                        MUINT32         const requestNo,
                        StreamId_T      const streamId,
                        MBOOL           const errorResult,
                        IMetadata       const result
                    );

    virtual MVOID   onDataReceived(
                        MUINT32 const requestNo,
                        StreamId_T const streamId,
                        android::sp<IImageBuffer>& pBuffer
                        );

protected:
    struct ResultSet_T {
        MUINT32                       requestNo;
        IMetadata                     appResultMetadata;
        IMetadata                     halResultMetadata;
        IMetadata                     selectorAppMetadata;
        android::sp<IImageBuffer>     selectorGetBuf;
    };
    KeyedVector<MUINT32, ResultSet_T>                   mResultMetadataSetMap;
    mutable Mutex                                       mResultMetadataSetLock;

    struct EncJob {
        enum {
            STREAM_APP_META = 0,
            STREAM_HAL_META,
            STREAM_IMAGE_MAIN,
            STREAM_IMAGE_THUMB,
        };
        struct Source {
            IMetadata                   HalMetadata;
            IMetadata                   AppMetadata;
            sp<IImageBuffer>            pSrc_main;
            sp<IImageBuffer>            pSrc_thumbnail;
        };
        //
        mutable Mutex                   mLock;
        MINT32                          mSrcCnt;
        DefaultKeyedVector<MUINT32, Source>
                                        mvSource;
        sp<IImageBufferHeap>            mpDst;
        //
        IMetadata                       HalMetadata;
        IMetadata                       AppMetadata;
        sp<IImageBuffer>                pSrc_main;
        sp<IImageBuffer>                pSrc_thumbnail;
        //
                                        EncJob()
                                            : mLock()
                                            , mSrcCnt(0)
                                            , mvSource()
                                            , mpDst()
                                            , HalMetadata()
                                            , AppMetadata()
                                            , pSrc_main()
                                            , pSrc_thumbnail()
                                        {}
                                        ~EncJob() {}
        //
        MBOOL                           add(
                                            MUINT32 const requestNo,
                                            MUINT32 type,
                                            IMetadata const &rMeta
                                        )
                                        {
                                            Mutex::Autolock _l(mLock);
                                            if ( type!=STREAM_APP_META && type!=STREAM_HAL_META)
                                                return MFALSE;
                                            //
                                            ssize_t index = mvSource.indexOfKey(requestNo);
                                            if ( index<0 )
                                                mvSource.add(requestNo, Source());
                                            //
                                            if ( type==STREAM_APP_META )
                                                mvSource.editValueFor(requestNo).AppMetadata = rMeta;
                                            if ( type==STREAM_HAL_META )
                                                mvSource.editValueFor(requestNo).HalMetadata = rMeta;
                                            //
                                            return MTRUE;
                                        }

        MBOOL                           add(
                                            MUINT32 const requestNo,
                                            MUINT32 type,
                                            sp<IImageBuffer> pImage
                                        )
                                        {
                                            Mutex::Autolock _l(mLock);
                                            if ( type!=STREAM_IMAGE_MAIN && type!=STREAM_IMAGE_THUMB)
                                                return MFALSE;
                                            //
                                            ssize_t index = mvSource.indexOfKey(requestNo);
                                            if ( index<0 )
                                                mvSource.add(requestNo, Source());
                                            //
                                            if ( type==STREAM_IMAGE_MAIN )
                                                mvSource.editValueFor(requestNo).pSrc_main = pImage;
                                            if ( type==STREAM_IMAGE_THUMB )
                                                mvSource.editValueFor(requestNo).pSrc_thumbnail = pImage;
                                            //
                                            return MTRUE;
                                        }
        //
        MVOID                           setSourceCnt(MUINT32 count) { mSrcCnt = count; }
        MVOID                           setTarget(sp<IImageBufferHeap> pDst) { mpDst = pDst; }
        //
        MBOOL                           isReady()
                                        {
                                            if ( !mSrcCnt || mSrcCnt!=mvSource.size() )
                                                return MFALSE;
                                            //
                                            Mutex::Autolock _l(mLock);
                                            for ( ssize_t i=0; i<mvSource.size(); i++)
                                            {
                                                if ( mvSource[i].HalMetadata.isEmpty()      ||
                                                     mvSource[i].AppMetadata.isEmpty()      ||
                                                     mvSource[i].pSrc_main.get() == NULL    ||
                                                     mvSource[i].pSrc_thumbnail.get() == NULL
                                                   )
                                                return MFALSE;
                                            }
                                            return MTRUE;
                                        }

        MVOID                           clear()
                                        {
                                            Mutex::Autolock _l(mLock);
                                            //
                                            mvSource.clear();
                                            mpDst = NULL;
                                            HalMetadata.clear();
                                            AppMetadata.clear();
                                            pSrc_main = NULL;
                                            pSrc_thumbnail = NULL;
                                        }
    };

protected:
    MSize                                               mSensorSize;
    MSize                                               mJpegsize;
    MUINT32                                             mu4Scenario;
    MUINT32                                             mu4Bitdepth;
    //
    sp<NSCam::v1::NSLegacyPipeline::ILegacyPipeline>    mpPipeline;
    sp<MorphoImageCallback>                                   mpImageCallback;
    sp<BufferCallbackHandler>                           mpCallbackHandler;
    sp<MorphoMetadataListener>                                mpMetadataListener;
    //
    sp<IImageStreamInfo>                                mpInfo_FullRaw;
    sp<IImageStreamInfo>                                mpInfo_ResizedRaw;
    sp<IImageStreamInfo>                                mpInfo_Yuv;
    sp<IImageStreamInfo>                                mpInfo_YuvPostview;
    sp<IImageStreamInfo>                                mpInfo_YuvThumbnail;
    sp<IImageStreamInfo>                                mpInfo_Jpeg;
    //
    sp<BufferPoolImp>                                   mpJpegPool;
    //
    MINT32                                              mCapReqNo;
    wp<StreamBufferProvider>                            mpConsumer;
    Condition                                           mEncDoneCond;
    Mutex                                               mEncJobLock;
    //
    EncJob                                              mEncJob;
    //android::KeyedVector< MUINT32, EncJob >             mvEncJob;
    //

protected:
    std::vector< std::future<MERROR> >                  mvFutures;

private:    //// debug
    friend struct MorphoHhtShotLayoutChecks;
    MUINT32                                             mDumpFlag;
    MINT32 mFrameCount; MINT32 mTuningLevel; MINT32 mProfile; MINT32 mSettingType;

};
static_assert(sizeof(MorphoHhtShot) == (sizeof(void*)==4 ? 384 : 784), "Stock MorphoHhtShot object size");
struct MorphoHhtShotLayoutChecks {
static_assert(__builtin_offsetof(MorphoHhtShot,mDumpFlag) == (sizeof(void*)==4 ? 356 : 744), "Stock mDumpFlag offset");
static_assert(__builtin_offsetof(MorphoHhtShot,mFrameCount) == (sizeof(void*)==4 ? 360 : 748), "Stock mFrameCount offset");
static_assert(__builtin_offsetof(MorphoHhtShot,mTuningLevel) == (sizeof(void*)==4 ? 364 : 752), "Stock mTuningLevel offset");
static_assert(__builtin_offsetof(MorphoHhtShot,mProfile) == (sizeof(void*)==4 ? 368 : 756), "Stock mProfile offset");
static_assert(__builtin_offsetof(MorphoHhtShot,mSettingType) == (sizeof(void*)==4 ? 372 : 760), "Stock mSettingType offset");
};

}}
