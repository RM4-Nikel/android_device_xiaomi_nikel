#!/usr/bin/env python3
"""Compare parameter-key bytes against independent stock ELF objects, both ABIs."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
import sys,json
root=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
def keys(p):
 result={}
 with p.open('rb') as f:
  e=ELFFile(f)
  for s in e.get_section_by_name('.dynsym').iter_symbols():
   if not s.name.startswith('_ZN7android19MtkCameraParameters') or not isinstance(s['st_shndx'],int) or s['st_info']['type']!='STT_OBJECT':continue
   sec=e.get_section(s['st_shndx']);offset=s['st_value']-sec['sh_addr'];raw=sec.data()[offset:offset+s['st_size']]
   if raw.endswith(b'\0') and all(32<=v<=126 for v in raw[:-1]):result[s.name]=raw.hex()
 return result
rows=[]
for abi in ['lib','lib64']:
 stock=keys(root/'vendor/xiaomi/nikel/proprietary'/abi/'libmtkcamera_client.so');candidate=keys(root/'out-nikel-exif-candidate/target/product/nikel/system'/abi/'libmtkcamera_client.nikel_candidate.so');missing=sorted(set(stock)-set(candidate));changed=sorted(n for n in stock.keys()&candidate.keys() if stock[n]!=candidate[n]);rows.append({'abi':abi,'stock_string_objects':len(stock),'candidate_string_objects':len(candidate),'missing':missing,'changed':changed});print(abi,'stock strings',len(stock),'missing',missing,'changed',changed)
(out/'parameter-key-validation.json').write_text(json.dumps(rows,indent=2)+'\n')
assert all(not x['missing'] and not x['changed'] for x in rows), 'Parameter bytes differ from stock'
