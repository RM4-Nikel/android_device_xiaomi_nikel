#!/usr/bin/env python3
from pathlib import Path
import sys,json,collections,shutil
sys.dont_write_bytecode=True
from elf_reader import load
root=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
built=root/'out-nikel-exif-candidate/target/product/nikel/system';vendor=root/'vendor/xiaomi/nikel/proprietary';runtime=root/'out-nikel-alps/target/product/nikel/system';rows=[]
names=sys.argv[3:] or ['libcamdrv_imem','libcam.exif.v3','libcam.utils.sensorlistener','libcam.metadata']
for name in names:
 for abi in ['lib','lib64']:
  cp=built/abi/(name+'.nikel_candidate.so')
  if not cp.exists():rows.append({'module':name,'abi':abi,'status':'not_built'});continue
  stock=load(vendor/abi/(name+'.so'));c=load(cp);required=set();consumers=[]
  assert c['elfclass']==stock['elfclass']==(32 if abi=='lib' else 64), (name,abi,'wrong ELF class')
  assert c['soname']==name+'.nikel_candidate.so', (name,abi,'wrong SONAME')
  for p in (vendor/abi).rglob('*.so'):
   try:x=load(p)
   except Exception:continue
   if name+'.so' in x['needed']:
    u=x['undefined']&stock['defined'];required|=u;consumers.append({'path':str(p.relative_to(vendor)),'imports':sorted(u)})
  q=collections.deque(c['needed']);seen=set();defs=set(c['defined']);missing=[]
  while q:
   n=q.popleft()
   if n in seen:continue
   seen.add(n);p=next((p for p in [runtime/abi/n,vendor/abi/n,built/abi/n] if p.exists()),None)
   if not p:missing.append(n);continue
   d=load(p);defs|=d['defined'];q.extend(d['needed'])
  tables={n:{'stock':v,'candidate':c['vtables'].get(n),'equal':v==c['vtables'].get(n)} for n,v in stock['vtables'].items() if not n.startswith('_ZTVN7android')}
  bad_imports=sorted(required-c['defined']);unresolved=sorted(c['undefined']-defs)
  rows.append({'module':name,'abi':abi,'status':'static_checked','sha256':c['sha256'],'needed':c['needed'],'missing_consumer_imports':bad_imports,'unresolved_imports':unresolved,'missing_dependencies':missing,'missing_stock_exports':sorted(stock['defined']-c['defined']),'extra_exports':sorted(c['defined']-stock['defined']),'virtual_tables':tables,'consumers':consumers})
  dst=out/'artifacts'/abi/cp.name;dst.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(cp,dst)
  print(name,abi,'missing imports',len(bad_imports),'unresolved',unresolved,'vtable differences',[n for n,v in tables.items() if not v['equal']])
(out/'abi-results.json').write_text(json.dumps(rows,indent=2)+'\n')
print('Offline inspection complete; static_checked does not imply runtime compatibility')

if any(r.get("status")=="not_built" or r.get("missing_consumer_imports") or r.get("unresolved_imports") or r.get("missing_dependencies") for r in rows):
 raise SystemExit("REJECT: missing ABI requirements; candidates must not be installed as a batch")
