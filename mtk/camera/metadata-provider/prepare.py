#!/usr/bin/env python3
"""Copy a pinned stock provider, changing DT_SONAME and adding local-first symbol binding."""
import argparse, hashlib, pathlib, struct
EXPECTED = {'lib': '1d90c8ff4321697288a9da17a6ea18852ff2fefeebe443defa4a68a04a20ad77', 'lib64': '8773ecabf758a4f567c6d060296a95def26e9d21ce3f4dc41309235b2f51e740'}
OLD = b"libcam.halsensor.so\0"
NEW = b"libcam.b6meta.so\0"
def prepare(data, abi):
    if hashlib.sha256(data).hexdigest() != EXPECTED[abi]:
        raise ValueError("stock halsensor hash does not match the audited baseline")
    if data[:4] != b"\x7fELF" or data[5] != 1:
        raise ValueError("expected little-endian ELF")
    bits = data[4]
    if bits != (1 if abi == "lib" else 2): raise ValueError("wrong ABI")
    if bits == 1:
        shoff = struct.unpack_from("<I", data, 32)[0]
        entsize, count = struct.unpack_from("<HH", data, 46)
        fmt, dynfmt = "<10I", "<iI"
    else:
        shoff = struct.unpack_from("<Q", data, 40)[0]
        entsize, count = struct.unpack_from("<HH", data, 58)
        fmt, dynfmt = "<II4QII2Q", "<qQ"
    sections = [struct.unpack_from(fmt, data, shoff + i * entsize) for i in range(count)]
    dyn = next(x for x in sections if x[1] == 6)
    strings = sections[dyn[6]]
    step = struct.calcsize(dynfmt)
    names = [value for tag, value in (struct.unpack_from(dynfmt, data, i) for i in range(dyn[4], dyn[4]+dyn[5], step)) if tag == 14]
    if len(names) != 1: raise ValueError("expected one DT_SONAME")
    offset = strings[4] + names[0]
    if data[offset:offset+len(OLD)] != OLD: raise ValueError("unexpected SONAME")
    result = bytearray(data)
    result[offset:offset+len(OLD)] = NEW.ljust(len(OLD), b"\0")
    # The old HAL contains global C++ singletons as well as metadata factories.
    # Bind its internal references to its own definitions before the global
    # candidate, avoiding mixed HWSync/vtable/global object implementations.
    entries = [(i, *struct.unpack_from(dynfmt, data, i)) for i in range(dyn[4], dyn[4]+dyn[5], step)]
    if any(tag == 16 for _, tag, _ in entries): raise ValueError("unexpected existing DT_SYMBOLIC")
    first_null = next(i for i, tag, _ in entries if tag == 0)
    if first_null + 2*step > dyn[4]+dyn[5] or struct.unpack_from(dynfmt, data, first_null+step) != (0, 0):
        raise ValueError("no spare terminated dynamic slot")
    struct.pack_into(dynfmt, result, first_null, 16, 0)  # DT_SYMBOLIC
    return bytes(result), [(offset, len(OLD)), (first_null, step)]
if __name__ == "__main__":
    ap=argparse.ArgumentParser();ap.add_argument("--abi",choices=EXPECTED,required=True);ap.add_argument("source");ap.add_argument("destination");args=ap.parse_args()
    result, ranges=prepare(pathlib.Path(args.source).read_bytes(),args.abi)
    dst=pathlib.Path(args.destination);dst.parent.mkdir(parents=True,exist_ok=True);dst.write_bytes(result)
