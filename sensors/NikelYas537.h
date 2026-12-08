#pragma once
#include <hardware/sensors.h>
#include <pthread.h>
#include <deque>

class NikelYas537 {
public:
    explicit NikelYas537(int nativeInputFd);
    ~NikelYas537();
    int getFd() const { return mFd; }
    int enable(int handle,int enabled);
    int setDelay(int handle,int64_t ns);
    int readEvents(sensors_event_t* data,int count);
    bool hasPendingEvents() const;
private:
    int mFd;
    bool mEnabled;
    unsigned mMask;
    int64_t mPeriods[2],mNext[2];
    std::deque<sensors_event_t> mPending;
    int configureTimer(int64_t ns);
    int mPreviousMode;
    int64_t mPeriodNs,mLastNs;
    unsigned mErrors;
    mutable pthread_mutex_t mLock;
};
