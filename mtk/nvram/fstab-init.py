#!/usr/bin/env python3
"""Delegate fstab provisioning to init instead of running shell glob commands."""
import hashlib
from pathlib import Path
import sys

source, target = map(Path, sys.argv[1:])
if source.resolve() == target.resolve():
    raise ValueError("Never overwrite the vendor input")
blob = source.read_bytes()
if hashlib.sha256(blob).hexdigest() != '0b2a9edafb991dbfba465ff77627e027414053648fc636c604fec613a1afba6e':
    raise ValueError("Unrecognized nvram_daemon revision")
for command in (b'cp fstab* -f /data/nvram/', b'chmod 644 /data/nvram/fstab*'):
    if blob.count(command + b'\0') != 1:
        raise ValueError("Expected a unique NUL-terminated shell command")
    # A shell builtin preserves the success status without invoking toolbox.
    blob = blob.replace(command + b'\0', b':' + bytes(len(command)))
target.parent.mkdir(parents=True, exist_ok=True)
target.write_bytes(blob)
