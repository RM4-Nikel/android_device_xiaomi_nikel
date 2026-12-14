#!/usr/bin/env python3
"""Keep Nikel Trustonic state outside Pie's APK scan directory."""
import hashlib
from pathlib import Path
import sys

src, dst = map(Path, sys.argv[1:])
data = src.read_bytes()
old = b"/data/app/mcRegistry"
new = b"/data/misc/tee_nikel"
if src.resolve() == dst.resolve() or len(old) != len(new):
    sys.exit("Expected separate output and equal-length paths")
if hashlib.sha256(data).hexdigest() != "471798487f6a72710a56e4d750e1c437fb8d75da3f66c23fb55d20276e6eb211":
    sys.exit("Unexpected Nikel mcDriverDaemon")
if data.count(old) != 4:
    sys.exit("Unexpected number of registry paths")
dst.parent.mkdir(parents=True, exist_ok=True)
dst.write_bytes(data.replace(old, new))
