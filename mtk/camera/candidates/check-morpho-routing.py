#!/usr/bin/env python3
"""Verify compiled parent factory and stock HHT receiver ABI; read-only inputs."""
from pathlib import Path
import sys,json,subprocess
from elftools.elf.elffile import ELFFile
r=Path(sys.argv[1]);dev=r/'device/xiaomi/nikel';sys.path.insert(0,str(dev/'mtk/camera/candidates'));from elf_reader import load
w=Path(sys.argv[2]);w.mkdir(parents=True,exist_ok=True);rows=[]
for arch,abi,tool,offset in [('obj','lib64','aarch64/aarch64-linux-android-4.9/bin/aarch64-linux-android-objdump',208),('obj_arm','lib','arm/arm-linux-androideabi-4.9/bin/arm-linux-androideabi-objdump',104)]:
 base=r/'out-nikel-exif-candidate/target/product/nikel'/arch/'STATIC_LIBRARIES'
 factory=next((base/'nikel.remaining.archive.libcam.camadapter.scenario.shot_intermediates').rglob('ShotFactory.o'))
 with factory.open('rb') as f:
  e=ELFFile(f);imports={s.name for s in e.get_section_by_name('.symtab').iter_symbols() if s['st_shndx']=='SHN_UNDEF'}
  assert {'createInstance_MorphoHdrShot','createInstance_MorphoHhtShot'}<=imports
 cap=next((base/'nikel.remaining.archive.libcam.camadapter.default_intermediates').rglob('DefaultAdapter.Capture.o'))
 dis=subprocess.check_output([str(r/'prebuilts/gcc/linux-x86'/tool),'-dr',str(cap)],text=True)
 a=dis.index('<_Z18isMorphoHHTEnabledji>:');b=dis.find('\nDisassembly',a);section=dis[a:b if b>=0 else len(dis)]
 assert '#'+str(offset) in section
 (w/('compiled-hht-helper-'+abi+'.txt')).write_text(section)
 stock=load(r/'vendor/xiaomi/nikel/proprietary'/abi/'libcam.hal3a.v3.so');table=stock['vtables']['_ZTVN6NS3Av313Hal3AAdapter3E']
 assert table['slots'][26]=='_ZN6NS3Av313Hal3AAdapter318isMorphoHHTEnabledEi'
 rows.append({'abi':abi,'factory_references':['createInstance_MorphoHdrShot','createInstance_MorphoHhtShot'],'stock_3a_receiver':'NS3Av3::Hal3AAdapter3','hht_virtual_slot':26,'compiled_hht_vtable_offset':offset})
(w/'routing-link-check.json').write_text(json.dumps(rows,indent=2)+'\n');print(rows)
