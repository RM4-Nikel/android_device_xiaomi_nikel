import pathlib,re,struct,subprocess,sys
f=pathlib.Path(sys.argv[1])
b=bytearray(f.read_bytes())
def read(opt):return subprocess.check_output(['readelf','-W',opt,f],text=True)
idx,=re.findall(r'^\s*(\d+):.* UND ioctl@LIBC ',read('--dyn-syms'),re.M)
idx=int(idx)
def section(name):
    line,=[l for l in read('-S').splitlines() if '] '+name+' ' in l]
    return int(line.split(']')[1].split()[3],16)
off=section('.dynsym')+idx*(24 if b[4]==2 else 16)
pos=section('.dynstr')+struct.unpack_from('<I',b,off)[0]
assert b[pos:pos+6]==b'ioctl\0'
b[pos:pos+5]=b'nkctl'
struct.pack_into('<H',b,section('.gnu.version')+2*idx,1)
f.write_bytes(b)
