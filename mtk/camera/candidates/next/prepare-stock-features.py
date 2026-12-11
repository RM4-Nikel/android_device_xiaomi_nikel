#!/usr/bin/env python3
"""Create a pinned B6 feature-table provider; never modify the original blob."""
import argparse, hashlib, json, struct
from pathlib import Path

def prepare(data, expected):
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError("stock paramsmgr does not match pinned inventory")
    if data[:4] != b"\x7fELF" or data[5] != 1: raise ValueError("bad ELF")
    word = data[4]
    if word == 1:
        shoff = struct.unpack_from("<I", data, 32)[0]
        entsize, count = struct.unpack_from("<HH", data, 46)
        section_format, dynamic_format = "<10I", "<iI"
    elif word == 2:
        shoff = struct.unpack_from("<Q", data, 40)[0]
        entsize, count = struct.unpack_from("<HH", data, 58)
        section_format, dynamic_format = "<II4QII2Q", "<qQ"
    else: raise ValueError("bad ABI")
    sections = [struct.unpack_from(section_format, data, shoff+i*entsize) for i in range(count)]
    dynamic = next(s for s in sections if s[1] == 6)
    strings = sections[dynamic[6]]
    step = struct.calcsize(dynamic_format)
    entries = [(i,*struct.unpack_from(dynamic_format,data,i)) for i in range(dynamic[4],dynamic[4]+dynamic[5],step)]
    names = [v for _,tag,v in entries if tag == 14]
    if len(names) != 1: raise ValueError("ambiguous SONAME")
    old = b"libcam.paramsmgr.so\0"; new = b"libcam.b6params.so\0"
    offset = strings[4]+names[0]
    if data[offset:offset+len(old)] != old: raise ValueError("unexpected SONAME")
    result = bytearray(data); result[offset:offset+len(old)] = new.ljust(len(old),b"\0")
    ranges = [(offset,len(old))]
    if not any(tag == 16 for _,tag,_ in entries):
        slot = next(i for i,tag,_ in entries if tag == 0)
        if slot+2*step > dynamic[4]+dynamic[5] or struct.unpack_from(dynamic_format,data,slot+step) != (0,0):
            raise ValueError("no spare terminated dynamic slot")
        struct.pack_into(dynamic_format,result,slot,16,0) # DT_SYMBOLIC: protect stock-owned singleton internals.
        ranges.append((slot,step))
    allowed = {i for start,length in ranges for i in range(start,start+length)}
    if any(a!=b and i not in allowed for i,(a,b) in enumerate(zip(data,result))): raise ValueError("unexpected mutation")
    return bytes(result), ranges

if __name__ == "__main__":
    ap=argparse.ArgumentParser(); ap.add_argument("root",type=Path); ap.add_argument("output",type=Path); args=ap.parse_args()
    inv=json.loads((args.root/"device/xiaomi/nikel/mtk/camera/stock-blob-inventory.json").read_text())["files"]
    report=[]
    for abi in ["lib","lib64"]:
        expected=next(x["sha256"] for x in inv if x["module"]=="libcam.paramsmgr" and x["abi"]==abi)
        src=args.root/"vendor/xiaomi/nikel/proprietary"/abi/"libcam.paramsmgr.so"
        data,ranges=prepare(src.read_bytes(),expected)
        dst=args.output/abi/"libcam.b6params.so"; dst.parent.mkdir(parents=True,exist_ok=True); dst.write_bytes(data)
        report.append({"abi":abi,"stock_sha256":expected,"provider_sha256":hashlib.sha256(data).hexdigest(),"changed_ranges":ranges})
    (args.output/"provider.json").write_text(json.dumps(report,indent=2)+"\n")
