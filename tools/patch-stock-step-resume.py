#!/usr/bin/env python3
"""Apply the reviewed BMI160 step resume fix to one exact Nikel stock kernel.

Suspend only sets obj->suspend. Resume must clear it without re-running probe's
200 Hz/suspend initialization against the dummy 0x7a client. Preserve the primary
BMI160 owner's registers. See validation/2026-12-08-step-resume.md.
"""
import argparse
import gzip
import hashlib
from pathlib import Path
import zlib

STOCK_SHA256 = "fe3d4f60ebf16cd515bdc1e71a385a495852cc78050e967c819e1993facaf661"
OFFSET = 0x3f6e78
BEFORE = bytes.fromhex("7effff97")  # bl step_c_init_client (0x3f6c70)
AFTER = bytes.fromhex("00008052")   # mov w0, #0; retain suspend flag clear
CONTEXT = bytes.fromhex(
    "fd7bbea9619200d0fd030091f35301a9349045f97effff97f303002a"
    "c0000035806600b9e003132af35341a9fd7bc2a8c0035fd6")


def patch(data):
    if hashlib.sha256(data).hexdigest() != STOCK_SHA256:
        raise ValueError("unsupported kernel SHA256; refusing an offset-only patch")
    decoder = zlib.decompressobj(31)
    image = decoder.decompress(data)
    dtb = decoder.unused_data
    if not decoder.eof or image[56:60] != b"ARM\x64":
        raise ValueError("invalid ARM64 gzip kernel")
    if dtb[:4] != bytes.fromhex("d00dfeed") or int.from_bytes(dtb[4:8], "big") != len(dtb):
        raise ValueError("expected one unchanged appended DTB")
    if image[0x3f6e64:0x3f6e98] != CONTEXT or image[OFFSET:OFFSET+4] != BEFORE:
        raise ValueError("unexpected resume instructions")
    fixed = image[:OFFSET] + AFTER + image[OFFSET+4:]
    assert fixed[:OFFSET] == image[:OFFSET] and fixed[OFFSET+4:] == image[OFFSET+4:]
    result = gzip.compress(fixed, compresslevel=9, mtime=0) + dtb
    check = zlib.decompressobj(31)
    assert check.decompress(result) == fixed and check.unused_data == dtb
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    if args.input.resolve() == args.output.resolve():
        parser.error("input and output must differ; keep the original for rollback")
    result = patch(args.input.read_bytes())
    # Exclusive creation protects existing candidates/backups.
    with args.output.open("xb") as out:
        out.write(result)
    print(hashlib.sha256(result).hexdigest(), args.output)


if __name__ == "__main__":
    main()
