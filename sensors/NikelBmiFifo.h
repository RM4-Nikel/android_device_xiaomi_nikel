#pragma once
#include <hardware/sensors.h>
#include <pthread.h>
#include <deque>

class NikelBmiFifo {
public:
    explicit NikelBmiFifo(float scale);
    ~NikelBmiFifo();
    int getFd() const { return mFd; }
    int enable(int enabled);
    int setDelay(int64_t ns);
    int readEvents(sensors_event_t* data, int count);
    bool hasPendingEvents() const;
private:
    int mFd;
    bool mEnabled;
    float mScale;
    int mPreviousSelection;
    int mPreviousWatermark;
    int mPreviousOdr;
    int64_t mPeriodNs;
    int64_t mLastFrameNs;
    int64_t mLastReportNs;
    unsigned int mBadChunks;
    unsigned int mEmptyReads;
    mutable pthread_mutex_t mLock;
    std::deque<sensors_event_t> mPending;
};
