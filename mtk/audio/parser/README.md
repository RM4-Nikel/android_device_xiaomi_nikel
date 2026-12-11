# Private custom XML paths for the stock Nikel parser

The validated audio stack keeps stock parser/settings code and b6a factory
parameters. The stock parser unconditionally watches a custom directory on
emulated storage. Its default FUSE mode gives mediaserver traversal but no
read access, so even creating the missing folder leaves inotify retrying.

`patch-paths.py` changes only two uniquely identified NUL-terminated .rodata
literals in copies of the known ARM32/64 stock parser:

| Original | Private destination |
|---|---|
| /sdcard/.audio_param_b6a | /data/misc/audio/b6a |
| /sdcard/.audio_param/ | /data/misc/audio/base |

Factory `/system/etc/audio_param` paths, functions, NVRAM access, library size,
symbols and ELF metadata are unchanged. Input SHA256 guards reject any other
stock revision or ABI. No binary is checked into this directory. Generated
copies come from the existing vendor inputs; those original blobs stay intact.

The existing CM13 audio_data_file policy covers /data/misc/audio. Device init
creates 0700 media:audio directories and restores their contexts at post-fs-data.
No sdcard group, new allow rule or permissive domain is added. A matching Boot
is required on first installation. External custom overrides are not imported;
this phone had no such directories/files before the diagnostic.

`NIKEL_AUDIO_PRIVATE_TUNING` defaults to the source-primary selection. Two
explicit install-copy modules package the generated libraries at canonical
system/lib and system/lib64 paths. Full ALPS builds additionally require
`patches/hardware-mediatek-audio-parser-provider.patch` on hardware/mediatek:
without it, the optional source module defines a later conflicting install rule
even when absent from PRODUCT_PACKAGES. The patch omits that inactive module
entirely while the private provider is selected, including its debug destinations. Stock settings logic must remain selected;
contradictory support-library flags fail before the build.

For the bounded-change and hash-rejection checks against real vendor inputs:

```sh
python3 device/xiaomi/nikel/mtk/audio/parser/test-paths.py
```

The patch tool uses Python3 standard library only. ELF verification additionally
uses pyelftools, available in the current development environment.
