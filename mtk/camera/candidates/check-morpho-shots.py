#!/usr/bin/env python3
"""Inspect linked source camadapter with Morpho; no device access or runtime approval."""
from pathlib import Path
import sys,json,collections,shutil,re,struct,hashlib
sys.dont_write_bytecode=True
sys.path.insert(0,str(Path(__file__).resolve().parent))
from elf_reader import load
root=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
# Verify the reconstructed HHT table against both actual stock images.
table_text=(Path(__file__).resolve().parent/'morpho/hht_parameters.h').read_text()
table_values=[int(n) for n in re.findall(r'\b\d+\b',table_text[table_text.index('= {'):])]
assert len(table_values)==70
table_raw=struct.pack('<70i',*table_values)
table_rows=[]
for abi in ['lib','lib64']:
    stock=(root/'vendor/xiaomi/nikel/proprietary'/abi/'libcam.camadapter.so').read_bytes()
    offset=stock.find(table_raw)
    assert offset>=0, (abi,'HHT table differs from stock')
    table_rows.append({'abi':abi,'stock_file_offset':offset,'sha256':hashlib.sha256(table_raw).hexdigest()})
(out/'hht-table-check.json').write_text(json.dumps(table_rows,indent=2)+'\n')
rows=[]
for abi,bits in [('lib',32),('lib64',64)]:
 p=root/'out-nikel-exif-candidate/target/product/nikel/system'/abi/'libcam.camadapter.nikel_candidate.so';c=load(p)
 stock=load(root/'vendor/xiaomi/nikel/proprietary'/abi/'libcam.camadapter.so')
 assert c['elfclass']==bits and c['soname']=='libcam.camadapter.nikel_candidate.so'
 assert {'HDR_Function','PhotoSolid_Function','createInstance_MorphoHdrShot','createInstance_MorphoHhtShot','_Z18isMorphoHHTEnabledji','g_hht_num','g_hht_luma','g_hht_anti_shake'}<=c['defined']
 assert {'libmorpho_easy_hdr.so','libmorpho_image_stab4.so'}<=set(c['needed'])
 assert 'libcam.camadapter.so' not in c['needed']
 classes=[]
 for cls in ['MorphoHdrShot','MorphoHhtShot']:
  prefix='_ZN7android6NSShot13'+cls;table='_ZTVN7android6NSShot13'+cls+'E'
  expected={n for n in stock['defined'] if n.startswith(prefix)}
  missing=sorted(expected-c['defined'])
  own_imports=sorted(n for n in c['undefined'] if cls in n)
  assert not missing and not own_imports,(abi,cls,missing,own_imports)
  assert c['vtables'][table]['bytes']==stock['vtables'][table]['bytes']
  classes.append({'class':cls,'stock_direct_methods':len(expected),'missing_stock_methods':missing,'undefined_own_methods':own_imports,'vtable_bytes':c['vtables'][table]['bytes']})
 q=collections.deque(c['needed']);seen=set();defs=set(c['defined']);missing=[]
 while q:
  name=q.popleft()
  if name in seen:continue
  seen.add(name)
  options=[root/'out-nikel-alps/target/product/nikel/system'/abi/name,root/'vendor/xiaomi/nikel/proprietary'/abi/name,root/'out-nikel-exif-candidate/target/product/nikel/system'/abi/name]
  dep=next((p for p in options if p.exists()),None)
  if not dep:missing.append(name);continue
  d=load(dep);defs|=d['defined'];q.extend(d['needed'])
 unresolved=sorted(c['undefined']-defs)
 assert 'libcam.camadapter.so' not in seen, 'Stock camadapter would mask unresolved class methods'
 rows.append({'abi':abi,'sha256':c['sha256'],'elfclass':bits,'soname':c['soname'],'needed':c['needed'],'classes':classes,'algorithm_imports':sorted(n for n in c['undefined'] if n.startswith('morpho_')),'missing_dependencies':missing,'unresolved_imports':unresolved,'linked':True,'runtime_tested':False,'candidate_factory_routing_enabled':True,'production_packages_changed':False})
 dest=out/'artifacts'/abi/p.name;dest.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(p,dest)
 print(abi,'missing dependencies',missing,'unresolved',unresolved,'all stock Morpho direct methods defined')
(out/'shot-abi-results.json').write_text(json.dumps(rows,indent=2)+'\n')
if any(a['missing_dependencies'] or a['unresolved_imports'] for a in rows):raise SystemExit(1)
