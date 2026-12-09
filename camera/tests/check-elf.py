#!/usr/bin/env python3
"""Static candidate checks using the host pyelftools installation; no phone execution."""
import pathlib,json,hashlib,collections,shutil,re,sys
from elftools.elf.elffile import ELFFile
r=pathlib.Path(sys.argv[1]).resolve();out=pathlib.Path(sys.argv[2]).resolve();out.mkdir(parents=True,exist_ok=True);vendor=r/'vendor/xiaomi/nikel/proprietary';build=r/'out-nikel-halsensor-candidate/target/product/nikel/system';installed=r/'out-nikel-alps/target/product/nikel/system'
cache={}
def elf(p):
 p=pathlib.Path(p)
 if p in cache:return cache[p]
 with p.open('rb') as f:
  e=ELFFile(f);sy=e.get_section_by_name('.dynsym');symbols=list(sy.iter_symbols()) if sy else [];dyn=e.get_section_by_name('.dynamic');tags=list(dyn.iter_tags()) if dyn else []
  a={'path':str(p),'elfclass':e.elfclass,'sha256':hashlib.sha256(p.read_bytes()).hexdigest(),'soname':next((t.soname for t in tags if t.entry.d_tag=='DT_SONAME'),None),'needed':[t.needed for t in tags if t.entry.d_tag=='DT_NEEDED'],'symbolic':any(t.entry.d_tag=='DT_SYMBOLIC' for t in tags),'defined':{s.name for s in symbols if s['st_shndx']!='SHN_UNDEF' and s['st_info']['bind'] in ['STB_GLOBAL','STB_WEAK']},'undefined':{s.name for s in symbols if s.name and s['st_shndx']=='SHN_UNDEF' and s['st_info']['bind']!='STB_WEAK'},'sections':{s.name:hashlib.sha256(s.data()).hexdigest() for s in e.iter_sections() if s['sh_type']!='SHT_NOBITS' and s['sh_flags']&2}}
 cache[p]=a;return a
results=[]
for abi in ['lib','lib64']:
 c=elf(build/abi/'libcam.halsensor.nikel_candidate.so');stock=elf(vendor/abi/'libcam.halsensor.so');provider=elf(build/abi/'libcam.b6meta.so')
 assert c['elfclass']==(32 if abi=='lib' else 64)
 assert provider['soname']=='libcam.b6meta.so'
 assert stock['defined']==provider['defined']
 changed=[n for n,h in stock['sections'].items() if h!=provider['sections'].get(n)];assert set(changed)=={'.dynstr','.dynamic'},changed
 assert provider['symbolic']
 # Match installed ROM dependency closure; candidate system is fallback for base libs.
 q=collections.deque(c['needed']);seen=set();defs=set(c['defined']);deps=[];missing=[]
 while q:
  name=q.popleft()
  if name in seen:continue
  seen.add(name);p=next((p for p in [installed/abi/name,vendor/abi/name,build/abi/name] if p.is_file()),None)
  if not p:missing.append(name);continue
  dep=elf(p);defs|=dep['defined'];deps.append({'name':name,'sha256':dep['sha256'],'path':str(p)});q.extend(dep['needed'])
 unresolved=sorted(c['undefined']-defs)
 consumers=[];required=set()
 for p in (vendor/abi).rglob('*.so'):
  if p==vendor/abi/'libcam.halsensor.so':continue
  try:x=elf(p)
  except Exception:continue
  if 'libcam.halsensor.so' in x['needed']:
   used=x['undefined']&stock['defined'];required|=used;consumers.append({'path':str(p.relative_to(vendor)),'required_halsensor_symbols':sorted(used)})
 missing_api=sorted(required-c['defined'])
 # Only metadata factories go through the exact stock provider now.
 missing_exports=stock['defined']-c['defined'];metadata=sorted(x for x in missing_exports if x.startswith('constructCustStaticMetadata_'))
 row={'abi':abi,'candidate':{k:v for k,v in c.items() if k not in ['defined','undefined','sections']},'dependency_files':deps,'missing_dependencies':missing,'unresolved_candidate_imports':unresolved,'stock_consumers':consumers,'required_stock_api_symbols':len(required),'missing_consumer_api':missing_api,'stock_metadata_exports_retained_in_provider':len(metadata),'provider':{'sha256':provider['sha256'],'soname':provider['soname'],'exports_equal_stock':True,'symbolic_self_binding':provider['symbolic'],'changed_allocated_sections':changed},'other_missing_stock_exports':sorted(missing_exports-set(metadata))}
 results.append(row)
 print(abi,'needed',c['needed'],'unresolved',unresolved,'missing_api',missing_api,'metadata exports',len(metadata),'othermissing',row['other_missing_stock_exports'])
 for name in ['libcam.halsensor.nikel_candidate.so','libcam.b6meta.so']:
  dst=out/'artifacts'/abi/name;dst.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(build/abi/name,dst)
(out/'elf-validation.json').write_text(json.dumps(results,indent=2))
assert all(not x['missing_dependencies'] and not x['unresolved_candidate_imports'] and not x['missing_consumer_api'] for x in results)
print('Validated both ABI dependency closures, consumer imports and private provider bounds.')
