#!/usr/bin/env python3
"""Reject source 3A objects built without the selected compatibility headers."""
from pathlib import Path
import sys,json
root=Path(sys.argv[1]);product=root/'out-nikel-exif-candidate/target/product/nikel';rows=[]
checks={'af_mgr/af_mgr.P':['af_param.h','ae_param.h'],
        'ae_mgr/ae_mgr.P':['ae_param.h'],
        'Hal3AAdapter3.P':['Hal3/IHal3A.h','ae_param.h']}
prefix='device/xiaomi/nikel/camera/candidates/next/compat/'
for abi in ['obj_arm','obj']:
 base=product/abi/'SHARED_LIBRARIES/libcam.hal3a.v3.nikel_next_intermediates'
 for suffix,names in checks.items():
  files=[p for p in base.rglob('*.P') if str(p).endswith('/'+suffix)]
  assert len(files)==1,(abi,suffix,files)
  text=files[0].read_text()
  for name in names:assert prefix+name in text,(abi,suffix,'missing',name)
  rows.append({'abi':abi,'unit':suffix,'compatibility_dependencies':names,'status':'passed'})
print(json.dumps(rows,indent=2))
