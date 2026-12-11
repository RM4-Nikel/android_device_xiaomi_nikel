# Public API audio probe

Ordinary API23 test APK; it is not included in the ROM. The exported receiver
requires the caller's DUMP permission (ADB shell already holds it). RECORD_AUDIO
is used only by the explicitly selected record phase. No audio is saved to disk,
transferred or placed in logcat; only sample counts, peaks and RMS are logged.
Run one phase at a time with the user ready to listen or speak.

Build Probe.java with Java8 against prebuilts/sdk/23/android.jar, dex the classes,
package with this manifest and sign with an ordinary non-platform test key.
Install the APK with ADB; grant RECORD_AUDIO for the recording test only.

```sh
adb shell am broadcast -n org.nikel.audioprobe/.Probe --es phase tone
adb shell am broadcast -n org.nikel.audioprobe/.Probe --es phase ringstream
adb shell am broadcast -n org.nikel.audioprobe/.Probe --es phase ringtone
adb shell pm grant org.nikel.audioprobe android.permission.RECORD_AUDIO
adb shell am broadcast -n org.nikel.audioprobe/.Probe --es phase record
```

`tone`: six seconds of 440 Hz PCM16 mono at 16 kHz, STREAM_MUSIC, track gain 0.35.
`ringstream`: the same signal on STREAM_RING.
`ringtone`: seven seconds of the selected default ringtone via Ringtone API.
`record`: sixteen seconds from MIC followed by playback, with per-second levels.
Recording and replay can hold the broadcast for about 34 seconds. Check logs under
NikelAudioProbe and obtain physical confirmation: advancing playback counters
alone do not prove audible output. Confirm the current audio route separately.
The recording playback stream is explicitly MUSIC, regardless of earlier phases.

Remove the temporary APK after testing with `adb uninstall org.nikel.audioprobe`.
