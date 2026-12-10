#!/usr/bin/env python3
"""Stage only a copied source provider for the explicitly coupled ImageIO build."""
from pathlib import Path
import json,subprocess,hashlib,sys,shutil
root=Path(sys.argv[1]);out=root/'out-nikel-exif-candidate';rows=[]
for abi in ['lib','lib64']:
 src=out/'target/product/nikel/system'/abi/'libimageio_plat_drv.nikel_candidate.so'
 dst=out/'nikel-camera-link'/abi/'libimageio_plat_drv.so';dst.parent.mkdir(parents=True,exist_ok=True)
 shutil.copyfile(src,dst)
 subprocess.run(['patchelf','--set-soname','libimageio_plat_drv.so',str(dst)],check=True)
 rows.append({'abi':abi,'source':str(src),'sha256':hashlib.sha256(src.read_bytes()).hexdigest(),'staged':str(dst),'staged_sha256':hashlib.sha256(dst.read_bytes()).hexdigest(),'requires_source_provider_when_testing':'libimageio_plat_drv','stock_provider_compatible':False})
(out/'nikel-camera-link/imageio-pair.json').write_text(json.dumps(rows,indent=2)+'\n')
print('Staged copied source ImageIO providers; pipe candidate requires this provider pair, not stock driver.')
