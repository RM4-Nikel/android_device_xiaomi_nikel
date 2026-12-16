from pathlib import Path
from hashlib import sha256
import sys
known = {
    "75d845b3aaf7151023d62751319f3cc1309b962feef1ad220cbd4aa887246611",
    "53ba27cf43892867325641b97c9f553cb3f1eebfba0730e689d56d698130269e",
}
data = Path(sys.argv[1]).read_bytes()
old = b'libgpu_aux.so\0'
new = b'libgpu_nkl.so\0'
if sha256(data).hexdigest() not in known or data.count(old) != 1 or len(old)!=len(new):
    sys.exit("Unexpected source, not replacing DT_NEEDED")
Path(sys.argv[2]).write_bytes(data.replace(old,new))
