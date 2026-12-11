#!/usr/bin/env python3
"""Compare embedded device factory names and exported factory symbols offline."""
from pathlib import Path
import json
import re
import sys
from elftools.elf.elffile import ELFFile

root, output = map(Path, sys.argv[1:3])
rows = []
pattern = rb'(?:createCam[13]Device_[A-Za-z0-9_]+|libcam\.device[13]\.so)'

def inspect(path):
    literals = sorted({s.decode('ascii') for s in re.findall(pattern, path.read_bytes())})
    with path.open('rb') as stream:
        symbols = sorted({s.name for s in ELFFile(stream).get_section_by_name('.dynsym').iter_symbols()
                          if s.name.startswith('createCam') and s['st_shndx'] != 'SHN_UNDEF'
                          and s['st_info']['bind'] in ('STB_GLOBAL', 'STB_WEAK')})
    return {'embedded_factory_names': literals, 'exported_factories': symbols}

for module in ['libcam.device1', 'libcam.device3', 'libcam_platform']:
    for abi in ['lib', 'lib64']:
        stock = inspect(root / 'vendor/xiaomi/nikel/proprietary' / abi / (module + '.so'))
        candidate = inspect(root / 'out-nikel-exif-candidate/target/product/nikel/system' / abi /
                            (module + '.nikel_candidate.so'))
        rows.append({'module': module, 'abi': abi, 'stock': stock,
                     'candidate': candidate, 'equal': stock == candidate})
assert any(r['stock']['embedded_factory_names'] for r in rows), 'No factory literals inspected'
output.parent.mkdir(parents=True, exist_ok=True)
output.write_text(json.dumps(rows, indent=2) + '\n')
for row in rows:
    print(row['module'], row['abi'], 'factory names/exports match:', row['equal'])
if not all(r['equal'] for r in rows):
    raise SystemExit('Factory naming differs from stock; review before runtime use')
print('Offline names only: does not test dlopen execution or disabled optional factories')
