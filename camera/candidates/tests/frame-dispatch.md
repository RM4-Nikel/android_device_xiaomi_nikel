# Completed-frame dispatch regression

Build/run frame-dispatch.cpp with C++11, pthread and ASan/UBSan. It exercises the
same private core used by the Android pipeline: a completed frame does not
promote an expired map, active missing maps remain Invalid, a Ready snapshot
pins the map, and completion releases that snapshot. Registry tests cover owned,
foreign and erased identities plus concurrent lookup/add/remove.

The Android integration registers only its own concrete frame objects. The
caller holds a strong IPipelineFrame reference during lookup/use. The concrete
resolver reads completion and promotes the weak map under its existing RW lock.
Foreign implementations retain the virtual getter path. No interface slot or
frame data member is added, and the private registry never owns frame/context
references. It is initialized by the loader rather than a lazy static.

This host test does not prove every Android lock, HAL3 graph or lifecycle race.
Build both ABIs, recheck public imports/table layouts and critical callbacks,
then repeat phone open/close and ordinary capture tests. Active invalid maps
must still reach the existing error path; do not globally disable diagnostics.
