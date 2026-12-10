# Morpho shot recovery — compile-only

These sources recover constructor/factory and class-layout contracts using ALPS ZsdVendorShot infrastructure and stock Nikel evidence. They include a provisional pipeline-construction/selector substrate. They are **incomplete and non-runnable**: capture entry and asynchronous callbacks remain undefined, and twelve stock methods per class are not recovered. No stub capture implementation or stock-method delegation is used to hide this gap.

`build-morpho-shots.sh` builds ARM/ARM64 `.a` archives, not a usable `.so`. Compile-time checks enforce stock object sizes and tail offsets; the checker records vtable sizes and missing methods. Factory host tests use mock classes and cannot validate Android ownership or camera capture.

The inherited ALPS pipeline bodies still need Morpho-specific verification. In particular HHT selector restoration is conditional in stock but provisional here; YUY2 output must be converted for semiplanar algorithm input; HDR EV planning and async error/drain behavior are absent. Do not link this stage against stock camadapter to satisfy missing methods, or enable it in product packages.

See the [recovery report](../../../../validation/2026-12-10-morpho-shots.md). B6 tuning, protected metadata and OTP are untouched. No phone installation occurred.
