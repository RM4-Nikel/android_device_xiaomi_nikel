# Nikel voice-call checkpoint — 2026-12-08

On-device validation: LineageOS 13.0, SIM in slot 1. The user confirmed a connected call, intelligible audio in both directions, and no hang after hangup. Two complete speech on/off cycles are present in the saved trace (00:50:15–00:51:09 phone time).

## Evidence

- SCP reports ready; ScpSpeechOn and ScpSpeechOff both return.
- SpeechOn and SpeechOff receive modem acknowledgements; speech parameter acknowledgement checks pass.
- af.modem_1.status and persist.af.scp.call_state.md1 return to 0 after hangup.
- No modem-reset, modem-exception or watchdog signatures were found in the captured successful-call interval.
- mediaserver PID 357 and system_server PID 810 survive both calls; boot animation remains stopped, SIM is READY,ABSENT.

## Required configuration

Keep the paired GSM/C2K RIL services, mux, proxy and socket policy from the preceding commits. Speech additionally requires the stock SPM loader and nine PCM firmware files, media ownership and audio_device label for /dev/audio_ipi, audio_prop labels for af. and persist.af., and the matching stock Aurisys libfvaudio_call.so and parameter files. Stock libaudio_param_parser and libaudiosetting remain selected by audio-compat.mk.

The last failed call had no Aurisys processing library loaded. Adding the stock Aurisys bundle was the final change before the successful tests; earlier SPM, IPI and property fixes remain part of this checkpoint.

Device configuration: 308dc8a (Aurisys manifest), 86c3bf3 (speech properties), 1b75ed0 (IPI), 2502bd2 (SPM). Vendor: 0bdd9cc (Aurisys), 182d7e7 (SPM).

## Local recovery artifact

The tested Boot uses the original phone stock kernel and the current Lineage ramdisk, rather than the source-built kernel selected by the normal bootimage target.

Boot SHA-256: d7ba93df802e34342d73defe3c7f736c916af984232dcde70854245b325757e8

Private host checkpoint: /home/ma3axata/nikel-validation/2026-12-07/fixes/modem/working-call/checkpoint

It contains the tested Boot, copies of installed speech support files and build.prop, repository revisions, working-tree patches and SHA256SUMS. Adjacent logs may contain subscriber information: keep them local. This is a diagnostic checkpoint, not a complete flashable ROM backup. The older full ZIP does not include all fixes and must not be described as this validated build.

## Remaining validation

Incoming calls, slot 2, headset/Bluetooth calls, emergency calling and long-term stability have not been established by these tests. No factory modem, IMEI or NVRAM partition was replaced. No data wipe was performed. Existing unrelated working-tree changes were preserved; this checkpoint has not been pushed.
