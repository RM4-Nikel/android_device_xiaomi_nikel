#!/usr/bin/env python3
"""Relocate only the two custom XML path literals in known Nikel stock parsers."""
import argparse
import hashlib
from pathlib import Path

STOCK = {
    'arm': '68c5f8fec72c02cb0218ea20aaf058d6526ba7d032660bdf3676710eb59f3d9f',
    'arm64': 'ab7582cb4cb7f1e861ab169b7ce3ce7469c1cb0d40de45614d5c96dcd2dc2d75',
}
PATHS = [(b'/sdcard/.audio_param_b6a', b'/data/misc/audio/b6a'),
         (b'/sdcard/.audio_param/', b'/data/misc/audio/base')]

def relocate(data, arch):
    if hashlib.sha256(data).hexdigest() != STOCK[arch]:
        raise ValueError('Unexpected stock parser hash; refuse to patch another revision')
    result = bytearray(data)
    for old, new in PATHS:
        needle = old + b'\0'
        if len(new) > len(old) or data.count(needle) != 1:
            raise ValueError('Path is not a unique, bounded NUL-terminated literal')
        offset = data.index(needle)
        result[offset:offset + len(needle)] = new.ljust(len(needle), b'\0')
    assert len(result) == len(data)
    return bytes(result)

if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--arch', required=True, choices=STOCK)
    p.add_argument('source', type=Path)
    p.add_argument('output', type=Path)
    a = p.parse_args()
    if a.source.resolve() == a.output.resolve():
        p.error('Source and output must be different files')
    result = relocate(a.source.read_bytes(), a.arch)
    a.output.parent.mkdir(parents=True, exist_ok=True)
    temporary = a.output.with_name(a.output.name + '.tmp')
    temporary.write_bytes(result)
    temporary.replace(a.output)
    print(a.arch, hashlib.sha256(result).hexdigest())
