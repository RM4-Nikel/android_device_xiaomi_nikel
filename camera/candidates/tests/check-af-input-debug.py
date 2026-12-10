#!/usr/bin/env python3
"""Verify every compiled AF_INPUT_T definition in the final dual-ABI source 3A."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
import json,sys
r=Path(sys.argv[1]);rows=[]
for abi,wanted in [('lib',328456),('lib64',328464)]:
 p=r/'out-nikel-exif-candidate/target/product/nikel/symbols/system'/abi/'libcam.hal3a.v3.nikel_next.so';sizes={};bad=[]
 with p.open('rb') as f:
  dwarf=ELFFile(f).get_dwarf_info()
  for cu in dwarf.iter_CUs():
   for die in cu.iter_DIEs():
    name=die.attributes.get('DW_AT_name')
    if name and name.value==b'AF_INPUT_T' and 'DW_AT_type' in die.attributes:
     t=die.get_DIE_from_attribute('DW_AT_type');size=t.attributes['DW_AT_byte_size'].value;sizes[size]=sizes.get(size,0)+1
     if size!=wanted:bad.append(cu.get_top_DIE().attributes['DW_AT_name'].value.decode())
 assert sizes,(abi,"missing AF_INPUT_T debug definition")
 assert not bad,(abi,bad)
 rows.append({'abi':abi,'AF_INPUT_T_sizes_by_compile_unit':sizes,'expected':wanted})
print(json.dumps(rows,indent=2))
