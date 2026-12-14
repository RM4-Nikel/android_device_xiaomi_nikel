# Nikel fingerprint HIDL bridge

Based on the Android Pie fingerprint 2.1 default implementation (Apache-2.0).
The bridge selects the Goodix module when the Goodix node is present.
It runs a Binder pool for callbacks from goodixfingerprintd alongside the
HwBinder service. The stock Android fingerprintd stays disabled.

## Legacy operations

- A HAL that provides synchronous 2.0 enumeration supplies the IDs used
  for HIDL callbacks. Goodix on Nikel lacks that operation. The bridge
  terminates the request with an error and preserves existing records.
- For Goodix, a successful synchronous stop of an active enrollment or
  authentication sends the cancellation callback expected by Pie. A
  rejected finger leaves authentication active. Vendor errors propagate.
- The bridge passes through enrollment challenges, authenticator IDs and
  hardware authentication tokens. It does not generate a match.

See the [Goodix device test](../../docs/los16-goodix-20261214.md) and
[Gatekeeper setup](../../docs/los16-gatekeeper-20261214.md).
