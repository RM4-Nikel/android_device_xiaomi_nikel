#pragma once
#include <hardware/sensors.h>
#include <pthread.h>
#include <deque>
#include "NikelYas537Data.h"

class NikelYas537 {
public:
    explicit NikelYas537(int fd);
    ~NikelYas537();
    int getFd() const { return mFd; }
    int enable(int handle, int enabled);
    int setDelay(int handle, int64_t ns);
    int readEvents(sensors_event_t* data, int count);
    bool hasPendingEvents() const;
private:
    int mFd;
    bool mEnabled, mBootClock;
    int64_t mPeriodNs, mNextNs, mLastNs;
    unsigned mErrors;
    NikelYas537Data mInput;
    std::deque<sensors_event_t> mPending;
    mutable pthread_mutex_t mLock;
    bool resync();
};
