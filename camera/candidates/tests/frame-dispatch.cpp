#include "../batch6/pipeline/middleware/common/v3/pipeline/FrameDispatchCore.h"
#include <cassert>
#include <memory>
#include <thread>
#include <atomic>
using namespace NikelFrameDispatch;
struct Weak {
    std::weak_ptr<int> value;
    int* calls;
    std::shared_ptr<int> promote() const { ++*calls; return value.lock(); }
};
int main() {
    int calls = 0;
    std::shared_ptr<int> context(new int(7)), map;
    Weak weak{context, &calls};
    assert(snapshot(false, weak, map) == Ready);
    assert(map && *map == 7 && calls == 1);
    context.reset();
    assert(!weak.value.expired()); // Dispatch snapshot pins the routing map.
    map.reset();
    assert(weak.value.expired());
    assert(snapshot(false, weak, map) == Invalid); // Live corruption stays visible.
    const int before = calls;
    assert(snapshot(true, weak, map) == Completed);
    assert(calls == before && !map); // Late completion must not promote expired map.
    context.reset(new int(9)); weak.value = context; map = context;
    assert(snapshot(true, weak, map) == Completed && !map);
    assert(context.use_count() == 1); // No retained frame/context ownership cycle.

    Registry<int,int> registry;
    int identity = 0, owner = 1, foreign = 2;
    assert(registry.find(&foreign) == nullptr);
    registry.add(&identity, &owner);
    assert(registry.find(&identity) == &owner);
    registry.remove(&identity);
    assert(registry.find(&identity) == nullptr);
    std::atomic<bool> done(false);
    std::thread reader([&] {
        while (!done.load()) {
            int* found = registry.find(&identity);
            assert(found == nullptr || found == &owner);
        }
    });
    for (int i=0;i<10000;++i) { registry.add(&identity,&owner); registry.remove(&identity); }
    done.store(true); reader.join();
    assert(registry.find(&identity) == nullptr);
}
