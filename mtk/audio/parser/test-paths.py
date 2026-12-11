#!/usr/bin/env python3
"""Check real ARM32/64 inputs, bounded data changes, ELF ABI, and hash rejection."""
from pathlib import Path
from io import BytesIO
import importlib.util
import sys
sys.dont_write_bytecode = True
from elftools.elf.elffile import ELFFile

root = Path(__file__).resolve().parents[6]
spec = importlib.util.spec_from_file_location('patch_paths', Path(__file__).with_name('patch-paths.py'))
patch = importlib.util.module_from_spec(spec)
spec.loader.exec_module(patch)
for arch, libdir in [('arm', 'lib'), ('arm64', 'lib64')]:
    src = root / 'vendor/xiaomi/nikel/proprietary' / libdir / 'libaudio_param_parser.so'
    original = src.read_bytes()
    output = patch.relocate(original, arch)
    permitted = set()
    for old, new in patch.PATHS:
        offset = original.index(old + b'\0')
        permitted.update(range(offset, offset + len(old) + 1))
        assert output[offset:offset + len(new) + 1] == new + b'\0'
    changes = {i for i, (a, b) in enumerate(zip(original, output)) if a != b}
    assert changes and changes <= permitted
    before, after = ELFFile(BytesIO(original)), ELFFile(BytesIO(output))
    assert before.header == after.header
    assert before.num_sections() == after.num_sections()
    for a, b in zip(before.iter_sections(), after.iter_sections()):
        assert a.header == b.header
        if a.name != '.rodata':
            assert a.data() == b.data(), a.name
    for bad, bad_arch in [(original[:-1] + bytes([original[-1] ^ 1]), arch),
                          (original, 'arm64' if arch == 'arm' else 'arm')]:
        try:
            patch.relocate(bad, bad_arch)
        except ValueError:
            pass
        else:
            raise AssertionError('Unexpected stock revision/ABI accepted')
    assert src.read_bytes() == original
    print(arch, 'PASS: only bounded rodata paths changed; ABI/code preserved; bad inputs rejected')
