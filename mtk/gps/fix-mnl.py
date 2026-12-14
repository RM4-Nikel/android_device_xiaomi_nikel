#!/usr/bin/env python3
"""Prepare the Nikel ARM GPS library for Pie without modifying the stock input."""
import hashlib
from pathlib import Path
import sys

src, dst = map(Path, sys.argv[1:])
if src.resolve() == dst.resolve():
    sys.exit("Expected a separate output file")
blob = bytearray(src.read_bytes())
if hashlib.sha256(blob).hexdigest() != "1142cc3a1115447ca4bb70a845502d4df9f4b6e69215851e24bc7edc92313a7d":
    sys.exit("Unrecognized Nikel libmnl.so, recheck mutex lifecycle")
# ARM32 Thumb, first PT_LOAD has file offset == VA. Stop calls
# mtk_gps_uninit at 0x1e4fc, which destroys slot 3 at 0x1f604.
# The second BL to the same helper (0xed50) aborts under Pie bionic.
# Its result is unused. Leave the first destroy and other slots intact.
if blob[0x1e66a:0x1e672] != bytes.fromhex("0320 f0f770fb 0021"):
    sys.exit("Unexpected MTK stop sequence")
blob[0x1e66c:0x1e670] = bytes.fromhex("00bf 00bf")
dst.parent.mkdir(parents=True, exist_ok=True)
dst.write_bytes(blob)
