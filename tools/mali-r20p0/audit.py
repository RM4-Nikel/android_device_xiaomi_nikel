import re,sys,subprocess as sp
from pathlib import Path
import os
o=Path(os.environ['ANDROID_PRODUCT_OUT'])/'system'
def read(*args):return sp.check_output(['readelf','-W',*args],text=True)
def symbols(path):
    need=set();give=set()
    for l in read('--dyn-syms',path).splitlines():
        a=l.split()
        if len(a)<8 or a[4] not in ('GLOBAL','WEAK'):continue
        name=a[7].split('@')[0]
        if a[6]!='UND':give.add(name)
        elif a[4]=='GLOBAL':need.add(name)
    return need,give
import functools
symbols=functools.lru_cache(None)(symbols)
for abi in ('lib64','lib'):
 lib=o/abi
 dr=Path(sys.argv[1])/abi
 files=Path('list').read_text().split()+sys.argv[2:]
 for item in files:
    f=dr/item
    if not f.exists(): continue
    deps=re.findall(r'NEEDED.*?\[(.*?)\]',read('-d',f))
    paths=[(dr/x if x in files else lib/x) for x in deps]
    missing=[x.name for x in paths if not x.exists()]
    nd,exp=symbols(f)
    provided=set().union(*(symbols(x)[1] for x in paths if x.exists()))
    lost=symbols(lib/item)[1]-exp if (lib/item).exists() else set()
    print(abi,item,missing,'unresolved',len(nd-provided),sorted(nd-provided)[:15],'lost',len(lost),sorted(lost)[:5] if not item.startswith('egl/') else '')
