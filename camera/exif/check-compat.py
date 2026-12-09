#!/usr/bin/env python3
"""Offline EXIF ABI check; no device access or library execution."""
import sys,json,hashlib,collections
from pathlib import Path
from elftools.elf.elffile import ELFFile
root=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
vendor=root/'vendor/xiaomi/nikel/proprietary';build=root/'out-nikel-exif-candidate/target/product/nikel/system';runtime=root/'out-nikel-alps/target/product/nikel/system'
candidate_name=sys.argv[3] if len(sys.argv)>3 else 'libcam.exif.nikel_candidate.so'
cache={}
def packed(data):
 assert data[:4]==b'APS2';pos=4
 def sleb():
  nonlocal pos
  n=shift=0
  while True:
   b=data[pos];pos+=1;n|=(b&127)<<shift;shift+=7
   if not b&128:return n-(1<<shift) if b&64 else n
 count=sleb();offset=sleb();add=0;result=[]
 while len(result)<count:
  size=sleb();flags=sleb();delta=sleb() if flags&2 else None;info=sleb() if flags&1 else None
  if flags&8 and flags&4:add+=sleb()
  elif not flags&8:add=0
  for _ in range(size):
   offset+=delta if flags&2 else sleb();inf=info if flags&1 else sleb()
   if flags&8 and not flags&4:add+=sleb()
   result.append((offset,inf,add if flags&8 else None))
 assert len(result)==count
 return result
def load(p):
 p=Path(p)
 if p in cache:return cache[p]
 with p.open('rb') as f:
  e=ELFFile(f);ds=e.get_section_by_name('.dynsym');sy=list(ds.iter_symbols()) if ds else [];dy=e.get_section_by_name('.dynamic');tags=list(dy.iter_tags()) if dy else [];word=e.elfclass//8
  defined={s.name for s in sy if s.name and s['st_shndx']!='SHN_UNDEF' and s['st_info']['bind'] in ('STB_GLOBAL','STB_WEAK')}
  undefined={s.name for s in sy if s.name and s['st_shndx']=='SHN_UNDEF' and s['st_info']['bind']!='STB_WEAK'}
  funcs={s['st_value']&~1:s.name for s in sy if s['st_info']['type']=='STT_FUNC' and s['st_shndx']!='SHN_UNDEF'};rels={}
  for sec in e.iter_sections():
   if sec.name in ('.rel.dyn','.rela.dyn','.android.rel.dyn','.android.rela.dyn') and sec.data().startswith(b'APS2'):
    for offset,info,add in packed(sec.data()):
     index=info>>(8 if word==4 else 32);sym=ds.get_symbol(index) if index else None
     rels[offset]=(sym.name if sym else None,add)
    continue
   if sec['sh_type'] not in ('SHT_REL','SHT_RELA'):continue
   st=e.get_section(sec['sh_link'])
   for r in sec.iter_relocations():
    sym=st.get_symbol(r['r_info_sym']) if r['r_info_sym'] else None
    rels[r['r_offset']]=(sym.name if sym else None,r.entry.get('r_addend'))
  vtables={}
  for s in sy:
   if not s.name.startswith('_ZTV') or not isinstance(s['st_shndx'],int):continue
   sec=e.get_section(s['st_shndx']);data=sec.data();offset=s['st_value']-sec['sh_addr'];slots=[]
   for i in range(2,s['st_size']//word):
    address=s['st_value']+i*word;raw=int.from_bytes(data[offset+i*word:offset+(i+1)*word],'little');sym,add=rels.get(address,(None,None));value=raw if add is None else add
    label=sym or funcs.get(value&~1)
    if not label and value:
     # Hidden inline getters have no dynsym entry. Compare their short load/return
     # instruction bytes rather than claiming an unresolved slot is compatible.
     address=value&~1 if word==4 else value
     for code in e.iter_sections():
      if code['sh_flags']&4 and code['sh_addr']<=address<code['sh_addr']+code['sh_size']:
       pos=address-code['sh_addr'];label='INLINE:'+code.data()[pos:pos+(4 if word==4 else 8)].hex();break
    slots.append(label or ('NULL' if not value else 'UNRESOLVED'))
   vtables[s.name]={'bytes':s['st_size'],'slots':slots}
  result={'sha256':hashlib.sha256(p.read_bytes()).hexdigest(),'elfclass':e.elfclass,'needed':[t.needed for t in tags if t.entry.d_tag=='DT_NEEDED'],'soname':next((t.soname for t in tags if t.entry.d_tag=='DT_SONAME'),None),'defined':defined,'undefined':undefined,'vtables':vtables}
 cache[p]=result;return result
rows=[]
for abi in ('lib','lib64'):
 stock=load(vendor/abi/'libcam.exif.so');candidate=load(build/abi/candidate_name);assert candidate['elfclass']==(32 if abi=='lib' else 64)
 required=set();consumers=[]
 for p in (vendor/abi).rglob('*.so'):
  try:x=load(p)
  except Exception:continue
  if 'libcam.exif.so' in x['needed']:
   used=x['undefined']&stock['defined'];required|=used;consumers.append({'path':str(p.relative_to(vendor)),'imports':sorted(used)})
 q=collections.deque(candidate['needed']);seen=set();defs=set(candidate['defined']);missing=[]
 while q:
  n=q.popleft()
  if n in seen:continue
  seen.add(n);p=next((p for p in [runtime/abi/n,vendor/abi/n,build/abi/n] if p.exists()),None)
  if not p:missing.append(n);continue
  x=load(p);defs|=x['defined'];q.extend(x['needed'])
 vt={}
 for n in ('_ZTV17IDbgInfoContainer','_ZTV16DbgInfoContainer','_ZTV12IBaseCamExif','_ZTV7CamExif','_ZTV9IBaseExif','_ZTV9ExifUtils'):
  a,b=stock['vtables'].get(n),candidate['vtables'].get(n);vt[n]={'stock':a,'candidate':b,'equal':a==b and a is not None and 'UNRESOLVED' not in a['slots']}
 row={'abi':abi,'stock_sha256':stock['sha256'],'candidate_sha256':candidate['sha256'],'soname':candidate['soname'],'needed':candidate['needed'],'consumers':consumers,'missing_consumer_imports':sorted(required-candidate['defined']),'missing_stock_exports':sorted(stock['defined']-candidate['defined']),'extra_candidate_exports':sorted(candidate['defined']-stock['defined']),'missing_dependencies':missing,'unresolved_imports':sorted(candidate['undefined']-defs),'vtables':vt};rows.append(row)
 print(abi,'missing API',row['missing_consumer_imports'],'missing exports',len(row['missing_stock_exports']),'unresolved imports',row['unresolved_imports'],'vtable differences',[n for n,v in vt.items() if not v['equal']])
(out/'compatibility.json').write_text(json.dumps(rows,indent=2)+'\n')
assert all(not r['missing_consumer_imports'] and not r['missing_dependencies'] and not r['unresolved_imports'] for r in rows),'Link compatibility failed; see report'
assert all(v['equal'] for r in rows for v in r['vtables'].values()),'Virtual ABI differs; see report'
print('PASS: static imports and six virtual tables in both ABIs; runtime/struct compatibility needs separate checks')
