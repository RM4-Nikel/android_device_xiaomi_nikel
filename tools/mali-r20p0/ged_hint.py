"""Nikel lacks SHIFT's optional video-merge-md GED event, even with debugfs."""
import hashlib
from pathlib import Path
import re
import subprocess
import sys

# Only the post-redirect SHIFT6m SOS 1.9 G build. This helper returns a
# signed byte count. Report -EOPNOTSUPP instead of attempting the unsupported
# command. Leave the shared device-node writer and all other GED users intact.
variants = {
    "0e9b4e267f6b0c9e83f856d86cecdc49509effa6c4861e9714766f33d0ea51d5":
        (0x52101, 0x51100, "f0b599b00446", "5e20c0437047"),  # Thumb movs/mvns/bx
    "2797053fe6d80621273686e5c8d37073603b0bd06fef76918c6a63ed8591ea8e":
        (0x721d4, 0x6e1d4, "ff8302d1f53b00f9", "c00b8012c0035fd6"),  # movn/ret
}

def adapt(path):
    blob = bytearray(path.read_bytes())
    variant = variants.get(hashlib.sha256(blob).hexdigest())
    if not variant:
        raise ValueError("unexpected SHIFT composer revision or patch order")
    address, offset, before, after = variant
    symbols = subprocess.check_output(["readelf", "-W", "--dyn-syms", path], text=True)
    matches = re.findall(r"^\s*\d+:\s+([0-9a-f]+)\s+\d+ FUNC\s+GLOBAL\s+DEFAULT\s+\d+ _Z18setMergeMdInfo2Gedb$", symbols, re.M)
    if len(matches) != 1 or int(matches[0], 16) != address:
        raise ValueError("unexpected setMergeMdInfo2Ged address")
    patch = bytes.fromhex(after)
    if blob[offset:offset+len(patch)].hex() != before:
        raise ValueError("unexpected setMergeMdInfo2Ged prologue")
    blob[offset:offset+len(patch)] = patch
    path.write_bytes(blob)

if __name__ == "__main__":
    adapt(Path(sys.argv[1]))
