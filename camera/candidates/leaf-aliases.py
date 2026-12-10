"""Recognize only exact, side-effect-free ARM return sequences; no call masking."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
cache={}
def key(data,mode):
    if mode=='thumb':
        if data[:2]==bytes.fromhex('7047'):return ('return_input',)
        if len(data)>=4 and data[1]==0x20 and data[2:4]==bytes.fromhex('7047'):return ('return_constant',data[0])
    if mode=='arm' and data[:4]==bytes.fromhex('1eff2fe1'):return ('return_input',)
    if mode=='aarch64':
        if data[:4]==bytes.fromhex('c0035fd6'):return ('return_input',)
        if len(data)>=8 and data[4:8]==bytes.fromhex('c0035fd6'):
            ins=int.from_bytes(data[:4],'little')
            if ins & 0xffe0001f == 0x52800000:return ('return_constant',(ins>>5)&65535)
    return None

def leaf(path,label):
    path=Path(path)
    if path not in cache:
        funcs={};sections={}
        with path.open('rb') as f:
            e=ELFFile(f);machine=e['e_machine'];ds=e.get_section_by_name('.dynsym')
            for s in ds.iter_symbols():
                if s['st_info']['type']!='STT_FUNC' or not isinstance(s['st_shndx'],int):continue
                index=s['st_shndx']
                if index not in sections:
                    sec=e.get_section(index);sections[index]=(sec['sh_addr'],sec.data())
                addr,data=sections[index];offset=(s['st_value']&~1)-addr
                mode='aarch64' if machine=='EM_AARCH64' else 'thumb' if s['st_value']&1 else 'arm'
                value=key(data[offset:offset+min(s['st_size'],8)],mode)
                if value is not None:funcs[s.name]=value
        cache[path]=(machine,funcs)
    machine,funcs=cache[path]
    if label.startswith('INLINE:'):
        # The generic table reader does not retain ARM/Thumb mode for hidden
        # addresses. Only fixed-width AArch64 inline returns can be proven here.
        return key(bytes.fromhex(label[7:]),'aarch64') if machine=='EM_AARCH64' else None
    return funcs.get(label) if label.startswith('_Z') else None

def equivalent(a_path,a_label,b_path,b_label):
    a=leaf(a_path,a_label);b=leaf(b_path,b_label)
    return a is not None and a==b

if __name__=='__main__':
    assert key(bytes.fromhex('00207047'),'thumb')==('return_constant',0)
    assert key(bytes.fromhex('01207047'),'thumb')==('return_constant',1)
    assert key(bytes.fromhex('20008052c0035fd6'),'aarch64')==('return_constant',1)
    assert key(bytes.fromhex('00000094c0035fd6'),'aarch64') is None
    assert key(bytes.fromhex('70470000'),'aarch64') is None
    assert key(bytes.fromhex('c0035fd6fd7bbfa9'),'aarch64')==('return_input',)
    print('PASS: ISA-aware ARM leaf-return recognition; calls and ambiguous hidden Thumb mode excluded.')
