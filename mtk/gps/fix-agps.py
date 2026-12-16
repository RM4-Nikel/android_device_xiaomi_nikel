#!/usr/bin/env python3
"""Adapt the stock ARM32 MTK socket BIO callbacks to Pie's BIO layout."""
import hashlib
from pathlib import Path
import struct
import sys

src, dst = map(Path, sys.argv[1:])
if src.resolve() == dst.resolve():
    sys.exit("Use a separate output file")
data = bytearray(src.read_bytes())
if hashlib.sha256(data).hexdigest() != "7992337118f92f53bb2f553ac2e25df83589d366e92ef9fc897aa812153628d2":
    sys.exit("Unexpected mtk_agpsd, recheck the ARM32 BIO callbacks")
# First PT_LOAD uses VA == file offset. Only replace the Thumb immediate
# in the create, ctrl, read and write callbacks of the private BIO_METHOD.
# Pie external/boringssl/src/include/openssl/bio.h: init +4, ptr +28.
for offset, old, new in (
    (0xda15e, 0x60c3, 0x6043),  # str r3, [r0, #12] -> #4
    (0xda178, 0x6243, 0x61c3),  # str r3, [r0, #36] -> #28
    (0xda182, 0x6a40, 0x69c0),  # ldr r0, [r0, #36] -> #28
    (0xda1a2, 0x6a40, 0x69c0),
):
    if struct.unpack_from("<H", data, offset)[0] != old:
        sys.exit("Unexpected instruction at %#x" % offset)
    struct.pack_into("<H", data, offset, new)
dst.parent.mkdir(parents=True, exist_ok=True)
dst.write_bytes(data)
dst.chmod(0o755)
