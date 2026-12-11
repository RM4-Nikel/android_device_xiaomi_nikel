#pragma once
#include "ZsdVendorShot.h"
namespace android { namespace NSShot {
class MorphoCallbackListener : public virtual RefBase
{
public:
    virtual         ~MorphoCallbackListener() {}
public:
    virtual MVOID   onMetaReceived(
                        MUINT32         const requestNo,
                        StreamId_T      const streamId,
                        MBOOL           const errorResult,
                        IMetadata       const result
                    )                                       = 0;
    virtual MVOID   onDataReceived(
                        MUINT32 const requestNo,
                        StreamId_T const streamId,
                        android::sp<IImageBuffer>& pBuffer
                    )                                       = 0;
};

/*******************************************************************************
*
********************************************************************************/
class MorphoImageCallback
    : public IImageCallback
{
public:
                                        MorphoImageCallback(
                                            MorphoCallbackListener* pListener,
                                            MUINT32 const data
                                            )
                                            : mpListener(pListener)
                                            , mData(data)
                                        {}
public:   ////    interface of IImageCallback
    /**
     *
     * Received result buffer.
     *
     * @param[in] RequestNo : request number.
     *
     * @param[in] pBuffer : IImageBuffer.
     *
     */
    virtual MERROR                      onResultReceived(
                                            MUINT32 const              RequestNo,
                                            StreamId_T const           streamId,
                                            MBOOL   const           errorBuffer,
                                            android::sp<IImageBuffer>& pBuffer
                                        ) {
                                            if (mpListener) {
                                                sp<IImageBuffer> result = errorBuffer ? NULL : pBuffer;
                                                mpListener->onDataReceived(RequestNo,streamId,result);
                                            }
                                            return OK;
                                        }
protected:
    MorphoCallbackListener*                   mpListener;
    MUINT32 const                       mData;
};

/*******************************************************************************
*
********************************************************************************/
class MorphoMetadataListener
    : public ResultProcessor::IListener
{
public:
                                        MorphoMetadataListener(
                                            MorphoCallbackListener* pListener
                                            )
                                            : mpListener(pListener)
                                        {}
public:   ////    interface of IListener
    virtual void                        onResultReceived(
                                            MUINT32         const requestNo,
                                            StreamId_T      const streamId,
                                            MBOOL           const errorResult,
                                            IMetadata       const result
                                        ) {
                                            if( mpListener )
                                                mpListener->onMetaReceived(
                                                    requestNo, streamId, errorResult, result
                                                    );
                                        }

    virtual void                       onFrameEnd(
                                            MUINT32         const requestNo
                                        ) {};

    virtual String8                     getUserName() { return String8("MorphoShotCandidate"); }

protected:
    MorphoCallbackListener*                   mpListener;
};


/******************************************************************************
 *
 ******************************************************************************/

}}
