#!/usr/bin/env python3
"""Compare scoped customization dispatch against both actual stock vtables."""
from pathlib import Path
import sys,re,subprocess,json
sys.dont_write_bytecode=True
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from elf_reader import load
root=Path(sys.argv[1]);header=root/'device/xiaomi/nikel/mtk/camera/candidates/next/compat/isp_tuning_custom.h'
text=re.sub(r'/\*.*?\*/|//[^\n]*','',header.read_text(),flags=re.S)
signatures=re.findall(r'\bvirtual\s+([^({;]+?)\(',text)
names=[re.search(r'(~?\w+)\s*$',s).group(1) for s in signatures]
assert names[0]=='~IspTuningCustom',names
source=[names[0]]+names
rows=[]
for abi in ['lib','lib64']:
 table=load(root/'vendor/xiaomi/nikel/proprietary'/abi/'libcameracustom.so')['vtables']['_ZTVN11NSIspTuning15IspTuningCustomE']['slots']
 assert len(table)==len(source),(abi,'slot count',len(table),len(source))
 demangled=subprocess.check_output(['c++filt',*table],text=True).splitlines()
 for i in range(6,len(source)):
  name=re.search(r'IspTuningCustom::([^ (]+)\(',demangled[i]).group(1)
  assert name==source[i],(abi,i,name,source[i])
 rows.append({'abi':abi,'slots':len(table),'named_slots_6_onwards':'passed','ISO_value_to_index_slot':source.index('map_ISO_value_to_index')})
print(json.dumps(rows,indent=2))
