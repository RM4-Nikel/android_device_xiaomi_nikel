#!/usr/bin/env python3
"""Inventory all camera libraries; copy candidates and rollback files, never install."""
from pathlib import Path
import sys,json,hashlib,shutil,subprocess,collections,re
sys.dont_write_bytecode=True
from elf_reader import load
import importlib.util
_spec=importlib.util.spec_from_file_location("leaf_aliases",Path(__file__).with_name("leaf-aliases.py"));_leaf=importlib.util.module_from_spec(_spec);_spec.loader.exec_module(_leaf)
root=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True)
dev=root/'device/xiaomi/nikel';vendor=root/'vendor/xiaomi/nikel/proprietary';built=root/'out-nikel-exif-candidate/target/product/nikel/system';runtime=root/'out-nikel-alps/target/product/nikel/system'
status={x['module']:x for x in json.loads((dev/'mtk/camera/porting-status.json').read_text())['libraries']}
inventory=json.loads((dev/'mtk/camera/stock-blob-inventory.json').read_text())['files'];rows=[]
working={'libcam.utils.cpuctrl','libcam_mmp'}
allowed={'libcam.halsensor','libcam.exif'}
for recipe in [dev/'mtk/camera/candidates/Android.mk',dev/'mtk/camera/candidates/remaining/modules.mk']:
 allowed.update(re.findall(r'^LOCAL_MODULE := (lib[\w.]+)\.nikel_candidate$',recipe.read_text(),re.M))
consumers=collections.defaultdict(list)
for abi in ['lib','lib64']:
 for path in sorted((vendor/abi).rglob('*.so')):
  try:elf=load(path)
  except Exception as exc:raise RuntimeError(str(path)) from exc
  for needed in elf['needed']:consumers[(abi,needed)].append((path,elf))
for entry in inventory:
 name=entry['module'];abi=entry['abi'];stock_path=vendor/entry['path'];stock=load(stock_path)
 assert stock['sha256']==entry['sha256'],str(stock_path)
 rollback=out/'rollback'/entry['path'];rollback.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(stock_path,rollback)
 candidate=built/abi/(name+'.nikel_candidate.so')
 existing_working=False
 if not candidate.exists() and name in working:
  candidate=runtime/abi/(name+'.so');existing_working=True
 row={'module':name,'abi':abi,'stock_sha256':stock['sha256'],'rollback':str(rollback),'prior_status':status[name]['status'],'runtime_approved':False,'automatic_install':False}
 if not candidate.exists() or (name not in allowed and name not in working):
  row.update(state='preserve_stock',reason=status[name].get('note','No source artifact'),source_artifact=None);rows.append(row);print(name,abi,'PRESERVE STOCK',flush=True);continue
 c=load(candidate);assert c['elfclass']==stock['elfclass']
 raw=out/'candidates'/abi/candidate.name;raw.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(candidate,raw)
 canonical=out/'canonical'/abi/(name+'.so');canonical.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(candidate,canonical)
 subprocess.run(['patchelf','--set-soname',name+'.so',str(canonical)],check=True)
 canonical_elf=load(canonical)
 assert canonical_elf['soname']==name+'.so' and canonical_elf['defined']==c['defined'] and canonical_elf['undefined']==c['undefined'] and canonical_elf['needed']==c['needed'] and canonical_elf['vtables']==c['vtables'], (name,abi,'canonical copy changed ELF contracts')
 required=set()
 for _,consumer in consumers[(abi,name+'.so')]:required|=consumer['undefined']&stock['defined']
 defs=set(c['defined']);seen=set();missing=[];q=collections.deque(c['needed'])
 pair=name=='libimageio_plat_pipe'
 while q:
  n=q.popleft()
  if n in seen:continue
  seen.add(n)
  choices=[runtime/abi/n,vendor/abi/n,built/abi/n]
  if pair and n=='libimageio_plat_drv.so':choices.insert(0,root/'out-nikel-exif-candidate/nikel-camera-link'/abi/n)
  dependency=next((p for p in choices if p.exists()),None)
  if not dependency:missing.append(n);continue
  d=load(dependency);defs|=d['defined'];q.extend(d['needed'])
 absent=sorted(required-c['defined']);unresolved=sorted(c['undefined']-defs);tables=[];leaf_aliases=[]
 for symbol,t in stock['vtables'].items():
  if symbol.startswith('_ZTVN7android'):continue
  other=c['vtables'].get(symbol)
  if other is None:tables.append({'table':symbol,'missing':True});continue
  named=[]
  for i,(a,b) in enumerate(zip(t['slots'],other['slots'])):
   if a!=b and (a.startswith('_Z') or b.startswith('_Z')):
    finding={'table':symbol,'slot':i,'stock':a,'candidate':b}
    if _leaf.equivalent(stock_path,a,candidate,b):leaf_aliases.append(finding)
    else:named.append(finding)
  if t['bytes']!=other['bytes'] or named:tables.append({'table':symbol,'stock_bytes':t['bytes'],'candidate_bytes':other['bytes'],'named_differences':named})
 gate='pending_runtime_and_private_contract_review'
 if existing_working:gate='existing_working_source_baseline'
 elif absent or unresolved or missing:gate='hold_import_contract'
 elif tables:gate='hold_virtual_contract_review'
 if name=='libcam.hal3a.v3.dng':gate='hold_protected_nvram_layout_review'
 if pair:gate='hold_coupled_imageio_driver_review'
 row.update(state=gate,source_artifact=str(candidate),candidate=str(raw),candidate_sha256=c['sha256'],canonical=str(canonical),canonical_sha256=hashlib.sha256(canonical.read_bytes()).hexdigest(),needed=c['needed'],missing_consumer_imports=absent,unresolved_imports=unresolved,missing_dependencies=missing,verified_trivial_leaf_aliases=leaf_aliases,virtual_contract_findings=tables,missing_stock_exports=sorted(stock['defined']-c['defined']),requires_source_pair=['libimageio_plat_drv'] if pair else [],existing_working_source=existing_working)
 rows.append(row);print(name,abi,gate,'imports',len(absent),len(unresolved),'tables',len(tables),flush=True)
counts=collections.Counter(x['state'] for x in rows)
report={'scope':'All 59 camera inventory names; offline candidates and original-stock rollback only','libraries':len(set(x['module'] for x in rows)),'abi_files':len(rows),'states':dict(counts),'rows':rows,'install_authorized':False,'b6_tuning_metadata_otp_policy':'preserve stock; do not rebuild or install protected customization/3A/NVRAM boundaries','notes':['Canonical copies are not approval to install. No scripts contact a phone.','Stock rollback is the original blob baseline, not an asserted snapshot of the current phone. Take a phone-side backup before each future test.','Import/table checks do not validate private layouts, ioctl, memory lifetime or image quality.']}
baseline=json.loads((dev/'mtk/camera/stock-baseline.json').read_text())['files']
for entry in baseline:
 src=vendor/entry['path'];assert hashlib.sha256(src.read_bytes()).hexdigest()==entry['sha256']
 dst=out/'rollback'/entry['path'];dst.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(src,dst)
report['preserved_baseline']=baseline
pair_manifest=root/'out-nikel-exif-candidate/nikel-camera-link/imageio-pair.json'
report['imageio_pair_link_inputs']=json.loads(pair_manifest.read_text())
(out/'trial-manifest.json').write_text(json.dumps(report,indent=2)+'\n')
print(dict(counts),flush=True)
