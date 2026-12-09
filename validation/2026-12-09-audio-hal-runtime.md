# ALPS primary audio HAL phone validation — 2026-12-09

## Installation and rollback

Installed both separately built candidate ABIs through TWRP 3.2.1-1 under the
active audio.primary.mt6797.so filenames. Readback matches the candidate bytes.
The first candidate installation preserved the existing HALs plus raw nvram
(5242880 bytes) and nvdata partition backups. No Data wipe, Boot update, audio
policy replacement, new root ADB or permanent security setting was used.
Private evidence and rollback files are under
`/home/ma3axata/nikel-validation/2026-12-09/audio-hal/runtime/`;
`preinstall/` contains the original libraries and partition backups.
The ordinary ROM package selection still uses stock audio; this is a phone-only
candidate test. The vendor tree is unchanged.

## Initial candidate

Android boot completed with SELinux Enforcing. mediaserver PID 360 remained
unchanged across playback and recording tests. A temporary ordinary APK uses
AudioTrack/AudioRecord, only RECORD_AUDIO permission, and a receiver restricted
by the system DUMP permission. Voice samples are held in memory only, not saved
or transferred. The test tone is 440Hz for six seconds at 0.35 track gain.

Speaker test: 96000 mono PCM16 samples at 16kHz; playback head reached 96000.
The user confirmed clean sound. The initial six-second recording was quiet
(peak 368, RMS 19.23); an extended repeated test captured 256000 samples with
peak 7514 and RMS 405.42, and the user confirmed normal speech playback. Microphone
gain/calibration was not changed to compensate for the initial test result.

## Errors corrected separately

- 48e6c96: CM13 AudioFlinger primes a cold FastMixer using write(buffer,0)
  (frameworks/av/services/audioflinger/Threads.cpp). ALPS passed the empty payload
  through filters/converters and logged nonzero-buffer assertions. Return 0
  before opening hardware for zero-length writes; reject null nonempty buffers.
- 129de6e: Playback open called pcm_start before queueing any frames, producing
  an immediate Broken pipe/XRUN. CM13 tinyalsa pcm_write prepares and starts
  PCM_OUT after data is queued. Remove the premature manual playback start;
  capture startup is unchanged.

Both updated ABI targets built successfully in 32 seconds; ELF/HMI and strong
candidate import checks passed again with 61 dependency files per ABI.

| ABI | Installed SHA256 after fixes |
|---|---|
| ARM32 | efd677022e9536bdf8164b266034ef18d457c67469f2ef8958f268a77016c667 |
| ARM64 | d138793da20590b11c67b352a92bdb3160214820b69a5b0d0c07b5b4a2a5ddc5 |

The corrected candidates were installed through TWRP with matching readback,
0644 mode and the existing system_file labels. Raw nvram after the first tests
is byte-identical to its preinstallation backup. nvdata is retained for rollback;
filesystem-level background writes are not claimed absent.

## Current validation scope

Post-fix playback completed with 96000 samples and matching playback head. The
user confirmed clean speaker audio again. No empty-buffer assertions, premature
pcm_start failures or fatal signals were present in the captured regression
log. mediaserver remained PID 354. A2DP routing was confirmed by dumpsys audio,
and the user confirmed the same tone in Bluetooth headphones without artifacts.
This A2DP test validates system routing; it does not validate primary-HAL SCO.
The return from A2DP to the speaker was checked separately: dumpsys confirmed
the speaker route,96000 samples played, PID 354 was retained, and the user
confirmed clean speaker sound again.
Ordinary voice calls and Bluetooth SCO were subsequently checked below.
The confirmed scope is the exercised routes; long-term daily-use stability and
untested hardware configurations are not implied.


## Remaining diagnostic at this checkpoint

The tuning-watch retry described below was subsequently resolved by relocating
the stock parser's custom directory literals, without changing its code or adding
storage permissions. See [the integration checkpoint](2026-12-09-audio-integration.md).


The stock parser still logs retries while watching the optional custom tuning
folder on shared storage (`/sdcard/.audio_param/` in the reference SDK). Factory
parameter loading and tested playback/recording work. This is retained as an
unresolved tuning-watch issue; no broad shared-storage permission or permissive
policy was added to hide it. Wired headset, FM and extended stability are not
covered by the current tests.


## Calls, ringtone investigation and final checkpoint

The user confirmed ordinary calls with audio at both ends. One incoming call
initially had no audible ringtone. RING volume was 7/7, the stream was not muted,
Zen mode was 0 and a default ringtone was configured. A standalone STREAM_RING
test was first reported silent; a subsequent paired MUSIC/RING test was audible
on both streams. The selected ringtone preview was also audible.

Two subsequent actual incoming calls were deliberately allowed to ring for
15–20 seconds, including one after a completed conversation with no music in
between. The user confirmed the ringtone on both. No ringtone-specific code or
settings change was applied: the initial omission did not reproduce and remains
an item to observe rather than a claimed root-cause fix.

The user then confirmed a 20–30-second Bluetooth-headset call with both headset
audio and microphone working, without a post-call hang. Afterwards dumpsys audio
returned to bt_a2dp; the six-second tone played 96000 frames and the user confirmed
clean headset sound again. This separately covers SCO and the return to A2DP.

The bounded phone-side main/system/crash capture contains six completed
ScpSpeechOn/ScpSpeechOff cycles, zero fatal signals, zero empty-buffer assertions
and zero Aurisys library-open errors. mediaserver remained PID 354 throughout the
post-fix tests. Final sys.boot_completed=1, both observed speech-state properties
returned 0, SELinux remained Enforcing, and ro.nikel.power_hal remained 1.
A separate radio capture yielded no usable logfile; these observations rely on
the audio/DSP logs and physical call checks, not a claim of a complete radio audit.

The temporary org.nikel.audioprobe APK was uninstalled successfully. Only this
run's surviving logger was stopped after matching its recorded PID/cmdline;
its generated phone log files were copied to the private checkpoint and removed
from the phone. No voice recordings were stored. The corrected source HALs remain
installed; stock libraries and calibration backups remain available for rollback.
`CHECKPOINT-SHA256SUMS`, `final-call-metrics.json` and `final-state.txt` identify the
private checkpoint. The public API probe source is retained in
[audio/tests/phone](../audio/tests/phone/README.md).
