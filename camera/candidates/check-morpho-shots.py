#!/usr/bin/env python3
"""Inspect compile-only archives, keeping missing methods explicit."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
import io,subprocess,json,sys,hashlib,shutil
sys.dont_write_bytecode=True
sys.path.insert(0,str(Path(__file__).resolve().parent))
from elf_reader import load
root=Path(sys.argv[1]);out=Path(sys.argv[2]);out.mkdir(parents=True,exist_ok=True);rows=[]
for arch,abi,tool in [('obj','lib64','aarch64/aarch64-linux-android-4.9/bin/aarch64-linux-android-ar'),('obj_arm','lib','arm/arm-linux-androideabi-4.9/bin/arm-linux-androideabi-ar')]:
    archive=root/'out-nikel-exif-candidate/target/product/nikel'/arch/'STATIC_LIBRARIES/nikel.morpho.shots.contract_intermediates/nikel.morpho.shots.contract.a'
    ar=str(root/'prebuilts/gcc/linux-x86'/tool);stock=load(root/'vendor/xiaomi/nikel/proprietary'/abi/'libcam.camadapter.so')
    for member in subprocess.check_output([ar,'t',str(archive)],text=True).splitlines():
        data=subprocess.check_output([ar,'p',str(archive),member]);elf=ELFFile(io.BytesIO(data));symbols=list(elf.get_section_by_name('.symtab').iter_symbols());defined={s.name for s in symbols if s['st_shndx']!='SHN_UNDEF'}
        cls=member[:-2];prefix='_ZN7android6NSShot13'+cls;table='_ZTVN7android6NSShot13'+cls+'E'
        vtable=next(s for s in symbols if s.name==table);assert vtable['st_size']==stock['vtables'][table]['bytes']
        constructor=prefix+('C1EPKcjii' if cls=='MorphoHdrShot' else 'C1EPKcjiiii')
        assert constructor in defined and 'createInstance_'+cls in defined
        missing=sorted(s.name for s in symbols if s['st_shndx']=='SHN_UNDEF' and cls in s.name)
        assert any('onCmd_capture' in name for name in missing), 'Recovery stage changed: review before treating archives as complete'
        pending=sorted(n for n in stock['defined']-defined if n.startswith(prefix))
        rows.append({'abi':abi,'member':member,'archive_sha256':hashlib.sha256(archive.read_bytes()).hexdigest(),'elfclass':elf.elfclass,'vtable_bytes':vtable['st_size'],'stock_vtable_bytes':stock['vtables'][table]['bytes'],'constructor':constructor,'factory':'createInstance_'+cls,'undefined_own_methods':missing,'unrecovered_stock_class_methods':pending,'runnable':False})
        print(abi,cls,'table bytes',vtable['st_size'],'pending class methods',len(pending),'runnable=False')
    dest=out/'artifacts'/abi/archive.name;dest.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(archive,dest)
(out/'archive-contracts.json').write_text(json.dumps(rows,indent=2)+'\n')
print('Static archives compiled; this is NOT a linked or runnable pipeline candidate.')
