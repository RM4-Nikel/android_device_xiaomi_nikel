#pragma once
#include <hardware/sensors.h>
#include <deque>

// Two logical sensors, one serialized native hardware FIFO reader.
class NikelBmiFifo {
public:
    explicit NikelBmiFifo(float scale, bool gyro = false);
    ~NikelBmiFifo();
    int getFd() const { return mFd; }
    int enable(int enabled);
    int setDelay(int64_t ns);
    int readEvents(sensors_event_t* data, int count);
    bool hasPendingEvents() const;
private:
    int mFd;
    int mKind;
    bool mEnabled;
    float mScale;
    int64_t mPeriodNs;
    int64_t mNextReportNs;
    std::deque<sensors_event_t> mPending;
    static NikelBmiFifo* sClients[2];
    static void pump();
};
