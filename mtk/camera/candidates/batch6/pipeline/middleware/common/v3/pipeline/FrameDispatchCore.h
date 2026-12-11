#ifndef NIKEL_FRAME_DISPATCH_CORE_H
#define NIKEL_FRAME_DISPATCH_CORE_H
#include <map>
#include <mutex>
namespace NikelFrameDispatch {
enum State { Ready, Completed, Invalid };
// The caller holds the frame's state lock while taking this snapshot.
template<class Weak, class Strong>
State snapshot(bool completed, Weak const& weak, Strong& map) {
    if (completed) { map = Strong(); return Completed; }
    map = weak.promote();
    return map.get() ? Ready : Invalid;
}
// Non-owning identity registry: callers keep a strong frame reference during
// lookup/use. No interface vtable or concrete frame data layout is extended.
template<class Frame, class Owner>
class Registry {
    std::mutex mutex;
    std::map<Frame const*, Owner*> owners;
public:
    void add(Frame const* frame, Owner* owner) {
        std::lock_guard<std::mutex> lock(mutex); owners[frame] = owner;
    }
    void remove(Frame const* frame) {
        std::lock_guard<std::mutex> lock(mutex); owners.erase(frame);
    }
    Owner* find(Frame const* frame) {
        std::lock_guard<std::mutex> lock(mutex);
        typename std::map<Frame const*, Owner*>::const_iterator it = owners.find(frame);
        return it == owners.end() ? nullptr : it->second;
    }
};
}
#endif
