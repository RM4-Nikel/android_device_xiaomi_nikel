#!/usr/bin/env python3
"""Compare source virtual dispatch order against real proprietary algorithm tables."""
from pathlib import Path
import sys,re,subprocess,json
sys.dont_write_bytecode=True
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from elf_reader import load
root=Path(sys.argv[1])
header=root/'device/xiaomi/nikel/mtk/camera/candidates/next/src/alps/vendor/mediatek/proprietary/hardware/mtkcam/include/algorithm/mt6797/lib3a/af_algo_if.h'
text=re.sub(r'/\*.*?\*/|//[^\n]*','',header.read_text(),flags=re.S)
names=re.findall(r'virtual\s+(?:[\w:<>]+\s+)?(~?\w+)\s*\(',text)
assert names[0]=='~IAfAlgo',names
source=['~AfAlgo','~AfAlgo']+names[1:]
rows=[]
for abi in ['lib','lib64']:
 table=load(root/'vendor/xiaomi/nikel/proprietary'/abi/'lib3a.so')['vtables']['_ZTVN4NS3A6AfAlgoE']['slots'][:len(source)]
 demangled=subprocess.check_output(['c++filt',*table],text=True).splitlines()
 stock=[re.search(r'NS3A::AfAlgo::([^ (]+)\(',x).group(1) for x in demangled]
 assert stock==source,(abi,[(i,a,b) for i,(a,b) in enumerate(zip(stock,source)) if a!=b])
 rows.append({'abi':abi,'checked_slots':len(source),'getPosRecBuf_slot':stock.index('getPosRecBuf'),'status':'passed'})
print(json.dumps(rows,indent=2))
