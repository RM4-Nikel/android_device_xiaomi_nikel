# Nikel Bluetooth HIDL implementation

Source: hardware/interfaces at 7eafd414f34733e1a0058081b4cc1826beaa0153, bluetooth/1.0/default, Apache-2.0. This device-local implementation retains the tested packet-atomic H4 transport for MTK STP and its explicit libcutils dependency. Shared Bluetooth interfaces are unchanged. The module has a Nikel-specific build name and a distinct -impl.nikel.so filename accepted by the stock Pie passthrough loader (package/version -impl prefix scan). Only ARM32 is built because the stock vendor backend is ARM32.

The system/bt DLE compatibility patch remains necessary: controller capability handling lives in the framework stack, not in this transport HAL.
