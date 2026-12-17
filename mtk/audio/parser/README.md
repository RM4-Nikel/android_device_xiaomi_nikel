# Private custom XML paths for the stock Nikel parser

The validated audio stack keeps stock parser/settings code and b6a factory
parameters. The stock parser unconditionally watches a custom directory on
emulated storage. Its default FUSE mode gives mediaserver traversal but no
read access, so even creating the missing folder leaves inotify retrying.

`patch-paths.py` changes only two uniquely identified NUL-terminated .rodata
literals in copies of the known ARM32/64 stock parser:

| Original | Private destination |
|---|---|
| /sdcard/.audio_param_b6a | /data/misc/nap/b6a |
| /sdcard/.audio_param/ | /data/misc/nap/base/ |

Factory `/system/etc/audio_param` paths, functions, NVRAM access, library size,
symbols and ELF metadata are unchanged. Input SHA256 guards reject any other
stock revision or ABI. No binary is checked into this directory. Generated
copies come from the existing vendor inputs; those original blobs stay intact.

Pie runs the audio service as audioserver. Device init creates the
private /data/misc/nap tree with mode 0700 and labels it nikel_audio_tuning.
The HAL can read these overrides without enumerating user storage.
The stock primary HAL stays selected. Pie enables the two generated
parser modules through NIKEL_AUDIO_PRIVATE_TUNING in hal-config.mk.
Install the matching boot image and both parser libraries together.
