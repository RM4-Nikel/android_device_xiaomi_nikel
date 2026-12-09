#!/usr/bin/env python3
"""Verify the real ARM32/ARM64 provider transform and its rejection guards."""
import hashlib
import importlib.util
import json
import pathlib
import sys
sys.dont_write_bytecode = True
root = pathlib.Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('provider', root / 'metadata-provider/prepare.py')
provider = importlib.util.module_from_spec(spec)
spec.loader.exec_module(provider)
vendor = pathlib.Path(sys.argv[1])
results = []
for abi in ('lib', 'lib64'):
    source = vendor / abi / 'libcam.halsensor.so'
    data = source.read_bytes()
    original_hash = hashlib.sha256(data).hexdigest()
    patched, ranges = provider.prepare(data, abi)
    offset = ranges[0][0]
    assert len(patched) == len(data)
    restored = bytearray(patched)
    for start, length in ranges:
        restored[start:start+length] = data[start:start+length]
    assert bytes(restored) == data
    dynamic_offset, dynamic_size = ranges[1]
    import struct
    assert struct.unpack_from('<iI' if abi == 'lib' else '<qQ', patched, dynamic_offset) == (16, 0)
    assert patched[offset:offset + len(provider.OLD)] == provider.NEW.ljust(len(provider.OLD), b'\0')
    for bad, wrong_abi in ((data, 'lib64' if abi == 'lib' else 'lib'),
                           (bytes([data[0] ^ 1]) + data[1:], abi),
                           (patched, abi)):
        try:
            provider.prepare(bad, wrong_abi)
        except ValueError:
            pass
        else:
            raise AssertionError('unexpected input accepted')
    assert hashlib.sha256(source.read_bytes()).hexdigest() == original_hash
    results.append({'abi': abi, 'stock_sha256': original_hash,
                    'provider_sha256': hashlib.sha256(patched).hexdigest(),
                    'soname_offset': offset, 'allowed_changed_ranges': ranges,
                    'symbolic_self_binding': True, 'bounded_changes_only': True,
                    'rejected_wrong_abi_corruption_and_already_patched': True})
print(json.dumps(results, indent=2))
