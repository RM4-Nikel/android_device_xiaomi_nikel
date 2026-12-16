#!/usr/bin/env python3
"""Adapt the stock ARM32 MTK BIO and X509 callbacks to Pie's BIO layout."""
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
    # X509_STORE_CTX on ARM32 Pie places these fields 4 bytes earlier.
    # Preserve X509_verify_cert, error handling and hostname checking.
    (0xd90a2, 0x68f0, 0x68b0),  # untrusted +12 -> +8
    (0xd90c0, 0x6d70, 0x6d30),  # chain +84 -> +80
    (0xd9120, 0x6d70, 0x6d30),
    (0xd90b4, 0x6671, 0x6631),  # error +100 -> +96
    (0xd90dc, 0x6672, 0x6632),
    (0xd90f8, 0x6677, 0x6637),
    (0xd91aa, 0x6e74, 0x6e34),
    (0xd9236, 0x6672, 0x6632),
    (0xd923e, 0x6670, 0x6630),
    (0xd92a6, 0x6eb0, 0x6e70),  # current_cert +104 -> +100
    (0xd9330, 0x1068, 0x1064),  # ldr.w r1, [r8, #100]
):
    if struct.unpack_from("<H", data, offset)[0] != old:
        sys.exit("Unexpected instruction at %#x" % offset)
    struct.pack_into("<H", data, offset, new)
dst.parent.mkdir(parents=True, exist_ok=True)
dst.write_bytes(data)
dst.chmod(0o755)
