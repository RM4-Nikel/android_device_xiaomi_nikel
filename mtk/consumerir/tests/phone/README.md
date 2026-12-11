# Consumer IR public API probe

The ordinary test APK requests only normal TRANSMIT_IR permission and is signed
with a non-platform test certificate. Its exported receiver requires DUMP from
the caller (ADB shell already has it); no new grant or root ADB is needed.
QUERY enumerates emitter/ranges. TX takes explicit frequency and int[] pattern
extras and performs one public API call. No background transmission or power-code
sweep is implemented. Inspect ConsumerIrService logs as well: the Android void
transmit() API may return even when the native HAL fails.

The Skyworth VOL+ fixture was generated from the published NEC/MSB command
0x707028D7, carrier request 38 kHz, 67 slices / 65720 us. Source:
https://iot-kmutnb.github.io/blogs/mini-projects/esp32_ir_remote/
The reference model is 24E510; the user subsequently confirmed this command on
Skyworth 32E3 Opera TV. VOL- is 0x7070A857 and was also physically confirmed.
No Power, service menu or pairing command was transmitted.

Build Probe.java against API 23 with Java 8, dex, package with the manifest and
sign with an ordinary test certificate. Use explicit am broadcast to
org.nikel.irprobe/.Probe with mode QUERY or TX, frequency and pattern extras.
Remove the temporary org.nikel.irprobe APK after testing; the completed run did so.
